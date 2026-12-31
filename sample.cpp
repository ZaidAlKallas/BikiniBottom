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

Player player;
Rocket rocket;
RocketPlatform rocketPlatform;
WaterPark waterPark;
Seaport seaport;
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
        WorldLayout::BackZ, WorldLayout::FrontZ, 0.30f, 0.46f, 0.24f);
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
	player.Walk();  // move the camera and set the view matrix
    const ULONGLONG frameMilliseconds = GetTickCount64();
    const float timeSeconds = static_cast<float>(frameMilliseconds) / 1000.0f;
    float deltaTime = previousFrameMilliseconds == 0
        ? 1.0f / 60.0f
        : static_cast<float>(frameMilliseconds - previousFrameMilliseconds) / 1000.0f;
    if (deltaTime > 0.1f)
        deltaTime = 0.1f;
    previousFrameMilliseconds = frameMilliseconds;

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
    DrawCrosshair(keys['F']);
}

