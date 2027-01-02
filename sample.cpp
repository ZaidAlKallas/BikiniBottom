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

Player player;
Rocket rocket;
RocketPlatform rocketPlatform;
WaterPark waterPark;
Seaport seaport;
Neighborhood neighborhood;
KrustyKrab krustyKrab;
UnderwaterEffects underwaterEffects;
bool playerInitialized = false;
bool canIntract = false;
bool underwaterEffectsInitialized = false;
ULONGLONG previousFrameMilliseconds = 0;
float crateX = 0.0f;
float crateZ = -1.0f;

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
}

static void DrawLocationHint()
{
    const float x = player.getCamX();
    const float z = player.getCamZ();
    const float pineDx = x - TownLayout::PineappleX;
    const float pineDz = z - TownLayout::PineappleZ;
    const float pineDist = sqrtf(pineDx * pineDx + pineDz * pineDz);

    const float rockDx = x - TownLayout::RockX;
    const float rockDz = z - TownLayout::RockZ;
    const float rockDist = sqrtf(rockDx * rockDx + rockDz * rockDz);
    const float squidDx = x - TownLayout::SquidX;
    const float squidDz = z - TownLayout::SquidZ;
    const float squidDist = sqrtf(squidDx * squidDx + squidDz * squidDz);

    if (pineDist < TownLayout::PineappleInnerR)
        DrawText2D(18.0f, 448.0f, "Inside the Pineapple House", 1.0f, 0.92f, 0.35f);
    else if (pineDist < 5.0f)
        DrawText2D(18.0f, 448.0f, "Pineapple House", 1.0f, 0.92f, 0.35f);
    else if (rockDist < TownLayout::RockInnerR)
        DrawText2D(18.0f, 448.0f, "Inside the Rock House", 0.95f, 0.70f, 0.72f);
    else if (fabsf(x - TownLayout::RockX) < 4.0f && fabsf(z - TownLayout::RockZ) < 4.0f)
        DrawText2D(18.0f, 448.0f, "Rock House", 0.95f, 0.70f, 0.72f);
    else if (squidDist < TownLayout::SquidInnerR)
        DrawText2D(18.0f, 448.0f, "Inside Squidward House", 0.55f, 0.85f, 0.90f);
    else if (fabsf(x - TownLayout::SquidX) < 4.0f && fabsf(z - TownLayout::SquidZ) < 4.0f)
        DrawText2D(18.0f, 448.0f, "Squidward House", 0.55f, 0.85f, 0.90f);
    else if (fabsf(x - TownLayout::KrabX) < TownLayout::KrabHalfW &&
        fabsf(z - TownLayout::KrabZ) < TownLayout::KrabHalfD)
        DrawText2D(18.0f, 448.0f, "Inside the Krusty Krab", 1.0f, 0.82f, 0.28f);
    else if (fabsf(x - TownLayout::PlazaX) < 8.0f && fabsf(z - TownLayout::PlazaZ) < 5.0f)
        DrawText2D(18.0f, 448.0f, "Krusty Krab Plaza", 1.0f, 0.82f, 0.28f);
    else if (x < WorldLayout::MidX)
        DrawText2D(18.0f, 448.0f, "Conch Street", 0.95f, 0.90f, 0.70f);

    canIntract = false;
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
}

// Runs every frame. Write your drawing here.
void DrawGLScene()
{
    if (!playerInitialized)
    {
        player.InitMouse();
        playerInitialized = true;
    }
    if (keys[VK_SPACE])
        rocket.Launch();

    const ULONGLONG frameMilliseconds = GetTickCount64();
    const float timeSeconds = static_cast<float>(frameMilliseconds) / 1000.0f;
    float deltaTime = previousFrameMilliseconds == 0
        ? 1.0f / 60.0f
        : static_cast<float>(frameMilliseconds - previousFrameMilliseconds) / 1000.0f;
    if (deltaTime > 0.1f)
        deltaTime = 0.1f;
    previousFrameMilliseconds = frameMilliseconds;
    Doors::HandleInput(player.getCamX(), player.getCamZ());
    Doors::Update(deltaTime);
    player.Walk();  // move the camera and set the view matrix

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

    DrawLocationHint();
    DrawCrosshair(canIntract);
}

