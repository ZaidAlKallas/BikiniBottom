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
bool underwaterEffectsInitialized = false;
ULONGLONG previousFrameMilliseconds = 0;
float crateX = 0.0f;
float crateZ = -1.0f;

static void MoveCrate()
{
    const float movement = 0.08f;
    float nextX = crateX;
    float nextZ = crateZ;

    if (keys['J']) nextX -= movement;
    if (keys['L']) nextX += movement;
    if (keys['I']) nextZ -= movement;
    if (keys['K']) nextZ += movement;

    const bool outsideWorld =
        nextX < WorldLayout::WorldLeft + 0.5f ||
        nextX > WorldLayout::WorldRight - 0.5f ||
        nextZ < WorldLayout::BackZ + 0.5f ||
        nextZ > WorldLayout::FrontZ - 0.5f;
    const float platformHalf = 2.5f * WorldLayout::ObjectScale;
    const bool overlapsPlatform =
        nextX + 0.5f > RocketSite::CenterX - platformHalf &&
        nextX - 0.5f < RocketSite::CenterX + platformHalf &&
        nextZ + 0.5f > RocketSite::CenterZ - platformHalf &&
        nextZ - 0.5f < RocketSite::CenterZ + platformHalf;

    if (!outsideWorld && !overlapsPlatform)
    {
        crateX = nextX;
        crateZ = nextZ;
    }
}

static void DrawFloorQuad(float x0, float x1, float z0, float z1,
    float red, float green, float blue)
{
    glColor3f(red, green, blue);
    glBegin(GL_QUADS);
    glVertex3f(x0, WorldLayout::VisibleFloorY, z0);
    glVertex3f(x1, WorldLayout::VisibleFloorY, z0);
    glVertex3f(x1, WorldLayout::VisibleFloorY, z1);
    glVertex3f(x0, WorldLayout::VisibleFloorY, z1);
    glEnd();
}

static void DrawWorldFloor()
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);

    DrawFloorQuad(WorldLayout::WorldLeft, WorldLayout::MidX,
        WorldLayout::BackZ, WorldLayout::PlayableFrontZ, 0.90f, 0.78f, 0.48f);
    DrawFloorQuad(WorldLayout::MidX, WorldLayout::WorldRight,
        WorldLayout::BackZ, WorldLayout::FrontZ, 0.24f, 0.26f, 0.28f);
    DrawFloorQuad(WorldLayout::RocketRight, WorldLayout::WaterParkLeft,
        WorldLayout::BackZ, WorldLayout::FrontZ, 0.18f, 0.20f, 0.22f);
    DrawFloorQuad(WorldLayout::WaterParkRight, WorldLayout::SeaportLeft,
        WorldLayout::BackZ, WorldLayout::FrontZ, 0.18f, 0.20f, 0.22f);

    glColor3f(0.95f, 0.95f, 0.90f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex3f(WorldLayout::MidX, WorldLayout::VisibleFloorY + 0.02f, WorldLayout::BackZ);
    glVertex3f(WorldLayout::MidX, WorldLayout::VisibleFloorY + 0.02f, WorldLayout::FrontZ);
    glEnd();
    glLineWidth(1.0f);

    glPopAttrib();
}

// the scene: a floor (lines at y = -1) and three small cubes
void DrawScene(float timeSeconds)
{
    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    // 1) the sky moves with us, so we can never reach its walls
    glPushMatrix();
        glTranslatef(player.getCamX(), 17.5f, player.getCamZ());
        DrawSkybox(40.0f);
    glPopMatrix();

    DrawWorldFloor();

    // 2) a wooden box on the grass
	bindTexture(Texture::CRATE);
    glPushMatrix();
    glTranslatef(crateX, -0.5f, crateZ);
    DrawBox();
    //Draw_Cubic(1.0f, 1.0f, 1.0f);
    glPopMatrix();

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
    else if (x >= WorldLayout::WaterParkLeft && x <= WorldLayout::WaterParkRight)
        DrawText2D(18.0f, 448.0f, "Amusement Park", 0.35f, 0.90f, 0.92f);
    else if (x >= WorldLayout::SeaportLeft && x <= WorldLayout::SeaportRight)
        DrawText2D(18.0f, 448.0f, "Seaport", 0.95f, 0.72f, 0.32f);
    else if (x < WorldLayout::MidX)
        DrawText2D(18.0f, 448.0f, "Conch Street", 0.95f, 0.90f, 0.70f);

    if (Doors::NearInteractable(x, z))
    {
        if (Doors::NearestIsOpen(x, z))
            DrawText2D(18.0f, 424.0f, "Press O to close", 0.95f, 0.95f, 0.85f);
        else
            DrawText2D(18.0f, 424.0f, "Press O to open", 0.95f, 0.95f, 0.85f);
    }
}

static bool PlayerInsideBuilding()
{
    const float x = player.getCamX();
    const float z = player.getCamZ();
    const float pineDx = x - TownLayout::PineappleX;
    const float pineDz = z - TownLayout::PineappleZ;
    if (pineDx * pineDx + pineDz * pineDz <
        TownLayout::PineappleInnerR * TownLayout::PineappleInnerR)
        return true;

    const float rockDx = x - TownLayout::RockX;
    const float rockDz = z - TownLayout::RockZ;
    if (rockDx * rockDx + rockDz * rockDz <
        TownLayout::RockInnerR * TownLayout::RockInnerR)
        return true;

    const float squidDx = x - TownLayout::SquidX;
    const float squidDz = z - TownLayout::SquidZ;
    if (squidDx * squidDx + squidDz * squidDz <
        TownLayout::SquidInnerR * TownLayout::SquidInnerR)
        return true;

    return fabsf(x - TownLayout::KrabX) < TownLayout::KrabHalfW - 0.15f &&
        fabsf(z - TownLayout::KrabZ) < TownLayout::KrabHalfD - 0.15f;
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
    MoveCrate();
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
    if (!PlayerInsideBuilding())
        underwaterEffects.render(camera, deltaTime, frameMilliseconds);
    DrawLocationHint();
    DrawCrosshair(keys['F']);
}

