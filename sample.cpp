#include "window.h"   // window setup (never changes)
#include "Player.h"   // our player class
#include "utilities.h" // utility functions
#include "resourceManager.h" // texture loading and binding"

Player player;
bool playerInitialized = false;

// the scene: a floor (lines at y = -1) and three small cubes
static void DrawScene()
{
    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    // 1) the sky moves with us, so we can never reach its walls
    glPushMatrix();
        glTranslatef(player.getCamX(), 17.5f, player.getCamZ());
        DrawSkybox(40.0f);
    glPopMatrix();

    // 2) a wooden box on the grass
	bindTexture(Texture::CRATE);
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, -1.0f);
    DrawBox();
    //Draw_Cubic(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Runs every frame. Write your drawing here.
static void DrawGLScene()
{
    if (!playerInitialized)
    {
        player.InitMouse();
        playerInitialized = true;
    }
	player.Walk();  // move the camera and set the view matrix
    DrawScene();
    DrawCrosshair(keys['F']);
}

