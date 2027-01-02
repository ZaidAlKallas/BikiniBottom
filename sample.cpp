#include "window.h"   // window setup (never changes)
#include "Player.h"   // our player class
#include "utilities.h" // utility functions
#include "resourceManager.h" // texture loading and binding"
#include "Rocket.h"
#include "RocketPlatform.h"
#include "WaterPark.h"
#include "Seaport.h"
#include "WorldLayout.h"
#include "UnderwaterEffects.h"
#include "Neighborhood.h"
#include "KrustyKrab.h"
#include "Doors.h"
#include <cmath>
#include "sound.h"
#include "Characters.h"

Player player;
Rocket rocket;
RocketPlatform rocketPlatform;
WaterPark waterPark;
Seaport seaport;
Neighborhood neighborhood;
KrustyKrab krustyKrab;
UnderwaterEffects underwaterEffects;
CharacterManager characters;
bool playerInitialized = false;
bool canIntract = false;
bool underwaterEffectsInitialized = false;
ULONGLONG previousFrameMilliseconds = 0;
static void DrawWorldFloor()
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);

    // Color: Sand, Location: Neighborhood and Krusty Krab Plaza
    DrawFloorQuad(WorldLayout::WorldLeft, WorldLayout::WorldRight,
        WorldLayout::BackZ, WorldLayout::PlayableFrontZ, Color::SAND);

    glEnable(GL_POLYGON_OFFSET_FILL); // Avoid z-fighting with the lines
    glPolygonOffset(-1.0f, -1.0f);
    // WaterPark 
    DrawFloorQuad(WorldLayout::MidX, WorldLayout::WorldRight,
        WorldLayout::BackZ, WorldLayout::FrontZ, Color::DARK_GRAY);

    setColor(Color::WHITE);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex3f(WorldLayout::MidX, WorldLayout::VisibleFloorY + 0.02f, WorldLayout::BackZ);
    glVertex3f(WorldLayout::MidX, WorldLayout::VisibleFloorY + 0.02f, WorldLayout::FrontZ);
    glEnd();
    glLineWidth(1.0f);

    glPopAttrib();
}

// the scene: a floor (lines at y = -1) and three small cubes
static void DrawScene(float timeSeconds)
{
    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    // 1) the sky moves with us, so we can never reach its walls
    glPushMatrix();
    glTranslatef(player.getCamX(), 17.5f, player.getCamZ());
    DrawSkybox(100.0f);
    glPopMatrix();

    DrawWorldFloor();

    rocketPlatform.Draw(rocket.ElapsedSeconds());
    rocket.Draw();
    waterPark.Draw(timeSeconds);
    seaport.Draw(timeSeconds, static_cast<unsigned int>(LoadTexture("crate.bmp")));
    neighborhood.Draw(timeSeconds);
    krustyKrab.Draw(timeSeconds);
    characters.Draw();
}

enum class WorldZone
{
    PineappleInside,
    PineappleOutside,
    RockInside,
    RockOutside,
    SquidInside,
    SquidOutside,
    KrustyInside,
    KrustyPlaza,
    ConchStreet,
    RocketZone,
    WaterParkZone,
    SeaportZone,
    OpenSea
};

static WorldZone DetectZone(float x, float z)
{
    const float pineDx = x - TownLayout::PineappleX;
    const float pineDz = z - TownLayout::PineappleZ;
    const float pineDist = sqrtf(pineDx * pineDx + pineDz * pineDz);

    const float rockDx = x - TownLayout::RockX;
    const float rockDz = z - TownLayout::RockZ;
    const float rockDist = sqrtf(rockDx * rockDx + rockDz * rockDz);

    const float squidDx = x - TownLayout::SquidX;
    const float squidDz = z - TownLayout::SquidZ;
    const float squidDist = sqrtf(squidDx * squidDx + squidDz * squidDz);

    if (pineDist < TownLayout::PineappleInnerR) return WorldZone::PineappleInside;
    if (pineDist < 5.0f) return WorldZone::PineappleOutside;
    if (rockDist < TownLayout::RockInnerR) return WorldZone::RockInside;
    if (fabsf(x - TownLayout::RockX) < 4.0f && fabsf(z - TownLayout::RockZ) < 4.0f)
        return WorldZone::RockOutside;
    if (squidDist < TownLayout::SquidInnerR) return WorldZone::SquidInside;
    if (fabsf(x - TownLayout::SquidX) < 4.0f && fabsf(z - TownLayout::SquidZ) < 4.0f)
        return WorldZone::SquidOutside;
    if (fabsf(x - TownLayout::KrabX) < TownLayout::KrabHalfW &&
        fabsf(z - TownLayout::KrabZ) < TownLayout::KrabHalfD)
        return WorldZone::KrustyInside;
    if (fabsf(x - TownLayout::PlazaX) < 8.0f && fabsf(z - TownLayout::PlazaZ) < 5.0f)
        return WorldZone::KrustyPlaza;
    if (x < WorldLayout::MidX) return WorldZone::ConchStreet;
    if (x >= WorldLayout::RocketLeft && x <= WorldLayout::RocketRight)
        return WorldZone::RocketZone;
    if (x >= WorldLayout::WaterParkLeft && x <= WorldLayout::WaterParkRight)
        return WorldZone::WaterParkZone;
    if (x >= WorldLayout::SeaportLeft && x <= WorldLayout::SeaportRight)
        return WorldZone::SeaportZone;
    return WorldZone::OpenSea;
}

static Audio::AmbientZone ToAmbientZone(WorldZone zone)
{
    switch (zone)
    {
    case WorldZone::PineappleInside:
    case WorldZone::RockInside:
    case WorldZone::SquidInside:
        return Audio::AmbientZone::HOUSE;
    case WorldZone::KrustyInside:
        return Audio::AmbientZone::KRUSTY_KRAB;
    case WorldZone::SeaportZone:
        return Audio::AmbientZone::SEAPORT;
    default:
        return Audio::AmbientZone::UNDERWATER;
    }
}

static void DrawLocationHint(WorldZone zone)
{
    canIntract = false;
    switch (zone)
    {
    case WorldZone::PineappleInside:  DrawText2D(18.0f, 448.0f, "Inside the Pineapple House", 1.0f, 0.92f, 0.35f); break;
    case WorldZone::PineappleOutside: DrawText2D(18.0f, 448.0f, "Pineapple House", 1.0f, 0.92f, 0.35f); break;
    case WorldZone::RockInside:       DrawText2D(18.0f, 448.0f, "Inside the Rock House", 0.95f, 0.70f, 0.72f); break;
    case WorldZone::RockOutside:      DrawText2D(18.0f, 448.0f, "Rock House", 0.95f, 0.70f, 0.72f); break;
    case WorldZone::SquidInside:      DrawText2D(18.0f, 448.0f, "Inside Squidward House", 0.55f, 0.85f, 0.90f); break;
    case WorldZone::SquidOutside:     DrawText2D(18.0f, 448.0f, "Squidward House", 0.55f, 0.85f, 0.90f); break;
    case WorldZone::KrustyInside:     DrawText2D(18.0f, 448.0f, "Inside the Krusty Krab", 1.0f, 0.82f, 0.28f); break;
    case WorldZone::KrustyPlaza:      DrawText2D(18.0f, 448.0f, "Krusty Krab Plaza", 1.0f, 0.82f, 0.28f); break;
    case WorldZone::ConchStreet:      DrawText2D(18.0f, 448.0f, "Conch Street", 0.95f, 0.90f, 0.70f); break;
    case WorldZone::RocketZone:       DrawText2D(18.0f, 448.0f, "Rocket Launch Pad", 0.95f, 0.75f, 0.22f); break;
    case WorldZone::WaterParkZone:    DrawText2D(18.0f, 448.0f, "Water Park & Coral Reef", 0.35f, 0.88f, 0.95f); break;
    case WorldZone::SeaportZone:      DrawText2D(18.0f, 448.0f, "Bikini Bottom Seaport", 0.92f, 0.58f, 0.25f); break;
    default: break;
    }

    const float x = player.getCamX();
    const float z = player.getCamZ();
    if (Doors::NearInteractable(x, z))
    {
        if (Doors::NearestIsOpen(x, z)) {
            DrawText2D(18.0f, 424.0f, "Click to close", 0.95f, 0.95f, 0.85f);
            canIntract = true;
        }
        else {
            DrawText2D(18.0f, 424.0f, "Click to open", 0.95f, 0.95f, 0.85f);
            canIntract = true;
        }
    }

    if (Audio::IsMuted())
        DrawText2D(450.0f, 448.0f, "Sound: OFF (M)", 0.95f, 0.45f, 0.45f);
    else
        DrawText2D(450.0f, 448.0f, "Sound: ON (M)", 0.55f, 0.95f, 0.65f);
}

// Runs every frame. Write your drawing here.
void DrawGLScene()
{
    Audio::HandleMuteInput(keys['M']);
    if (!playerInitialized)
    {
        player.InitMouse();
        playerInitialized = true;
    }
    if (keys[VK_SPACE] && rocket.Launch())
        Audio::PlaySfx(Audio::Sfx::ROCKET);

    const ULONGLONG frameMilliseconds = GetTickCount64();
    const float timeSeconds = static_cast<float>(frameMilliseconds) / 1000.0f;
    float deltaTime = previousFrameMilliseconds == 0
        ? 1.0f / 60.0f
        : static_cast<float>(frameMilliseconds - previousFrameMilliseconds) / 1000.0f;
    if (deltaTime > 0.1f)
        deltaTime = 0.1f;
    previousFrameMilliseconds = frameMilliseconds;
    if (Doors::HandleInput(player.getCamX(), player.getCamZ()))
        Audio::PlaySfx(Audio::Sfx::DOOR);
    Doors::Update(deltaTime);
    characters.Update(deltaTime);
    player.Walk(&characters);

    const WorldZone currentZone = DetectZone(player.getCamX(), player.getCamZ());
    Audio::UpdateAmbient(ToAmbientZone(currentZone));

    if (!underwaterEffectsInitialized)
    {
        underwaterEffectsInitialized = true;
        if (!underwaterEffects.initialize())
        {
            MessageBoxA(hWnd, underwaterEffects.lastError().c_str(),
                "Underwater effects initialization", MB_OK | MB_ICONERROR);
        }
    }

    DrawScene(timeSeconds);
    const UnderwaterEffects::Camera camera{
        player.getCamX(), player.getCamY(), player.getCamZ()
    };

    underwaterEffects.render(camera, deltaTime, frameMilliseconds);

    DrawLocationHint(currentZone);
    DrawCrosshair(canIntract);
}

