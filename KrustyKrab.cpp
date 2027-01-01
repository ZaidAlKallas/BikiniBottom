#include "KrustyKrab.h"
#include "WorldLayout.h"
#include "SceneDraw.h"
#include "Doors.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    using namespace SceneDraw;

    const float FloorY = WorldLayout::VisibleFloorY;

    void DrawSmoke(float timeSeconds)
    {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (int i = 0; i < 7; ++i)
        {
            const float cycle = fmodf(timeSeconds * 0.38f + i * 0.30f, 1.0f);
            const float rise = cycle * 2.4f;
            const float sway = 0.16f * sinf(timeSeconds * 1.15f + i * 0.82f);
            glPushMatrix();
            glTranslatef(sway, 4.55f + rise, 0.0f);
            DrawEllipsoid(0.16f + rise * 0.08f, 0.12f + rise * 0.05f,
                0.16f + rise * 0.08f, 8, 10, 0.78f, 0.78f, 0.80f);
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }

    void DrawBarrel(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, 0.0f, z);
        DrawCylinder(0.22f, 0.48f, 12, 0.55f, 0.34f, 0.16f);
        glTranslatef(0.0f, 0.08f, 0.0f);
        DrawCylinder(0.235f, 0.05f, 12, 0.42f, 0.42f, 0.45f);
        glTranslatef(0.0f, 0.28f, 0.0f);
        DrawCylinder(0.235f, 0.05f, 12, 0.42f, 0.42f, 0.45f);
        glPopMatrix();
    }

    void DrawDiningTable(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, 0.0f, z);
        DrawCylinder(0.08f, 0.52f, 10, 0.28f, 0.42f, 0.62f);
        glTranslatef(0.0f, 0.52f, 0.0f);
        DrawCylinder(0.55f, 0.07f, 18, 0.78f, 0.16f, 0.12f);
        glTranslatef(0.0f, 0.075f, 0.0f);
        DrawCylinder(0.18f, 0.02f, 12, 0.92f, 0.88f, 0.70f);
        glPopMatrix();
        DrawBarrel(x - 0.78f, z);
        DrawBarrel(x + 0.78f, z);
        DrawBarrel(x, z - 0.78f);
        DrawBarrel(x, z + 0.78f);
    }

    void DrawLifeRing(float x, float y, float z)
    {
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        DrawCylinder(0.22f, 0.05f, 16, 0.15f, 0.62f, 0.72f);
        glTranslatef(0.0f, 0.01f, 0.0f);
        DrawCylinder(0.12f, 0.06f, 16, 0.72f, 0.55f, 0.28f);
        glPopMatrix();
    }

    void DrawWindowPane(float x0, float x1, float y0, float y1, float z)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
        glColor4f(0.55f, 0.78f, 0.92f, 0.42f);
        glBegin(GL_QUADS);
        glVertex3f(x0, y0, z);
        glVertex3f(x1, y0, z);
        glVertex3f(x1, y1, z);
        glVertex3f(x0, y1, z);
        glEnd();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }

    void DrawPlankWall(float x0, float x1, float y0, float y1, float z, float red, float green, float blue)
    {
        DrawBlock(x0, y0, z - 0.06f, x1, y1, z + 0.06f, red, green, blue);
        glDisable(GL_LIGHTING);
        glColor3f(red * 0.62f, green * 0.62f, blue * 0.62f);
        glLineWidth(1.4f);
        glBegin(GL_LINES);
        for (float y = y0 + 0.28f; y < y1; y += 0.28f)
        {
            glVertex3f(x0, y, z + 0.07f);
            glVertex3f(x1, y, z + 0.07f);
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    void DrawSignPole()
    {
        glPushMatrix();
        glTranslatef(-6.3f, 0.0f, 4.6f);
        DrawCylinder(0.10f, 5.4f, 10, 0.62f, 0.42f, 0.22f);
        glTranslatef(0.0f, 5.15f, 0.0f);
        DrawEllipsoid(1.35f, 0.85f, 0.12f, 10, 14, 0.92f, 0.93f, 0.95f);
        glDisable(GL_LIGHTING);
        glColor3f(0.78f, 0.12f, 0.12f);
        glLineWidth(4.0f);
        glBegin(GL_LINES);
        glVertex3f(-0.85f, 0.28f, 0.14f); glVertex3f(-0.55f, 0.28f, 0.14f);
        glVertex3f(-0.70f, 0.28f, 0.14f); glVertex3f(-0.70f, -0.05f, 0.14f);
        glVertex3f(-0.40f, -0.05f, 0.14f); glVertex3f(-0.40f, 0.28f, 0.14f);
        glVertex3f(-0.15f, -0.05f, 0.14f); glVertex3f(-0.15f, 0.28f, 0.14f);
        glVertex3f(0.10f, -0.05f, 0.14f); glVertex3f(0.35f, 0.28f, 0.14f);
        glVertex3f(0.35f, -0.05f, 0.14f); glVertex3f(0.10f, 0.28f, 0.14f);
        glVertex3f(-0.55f, -0.42f, 0.14f); glVertex3f(-0.25f, -0.42f, 0.14f);
        glVertex3f(-0.40f, -0.42f, 0.14f); glVertex3f(-0.40f, -0.18f, 0.14f);
        glVertex3f(0.05f, -0.42f, 0.14f); glVertex3f(0.35f, -0.18f, 0.14f);
        glVertex3f(0.35f, -0.42f, 0.14f); glVertex3f(0.05f, -0.18f, 0.14f);
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    void DrawFlags()
    {
        const float colors[][3] = {
            { 0.85f, 0.18f, 0.16f }, { 0.92f, 0.78f, 0.18f }, { 0.20f, 0.42f, 0.78f },
            { 0.18f, 0.62f, 0.32f }, { 0.85f, 0.18f, 0.16f }, { 0.92f, 0.92f, 0.92f }
        };
        glDisable(GL_LIGHTING);
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < 6; ++i)
        {
            const float x = -2.4f + i * 0.85f;
            glColor3f(colors[i][0], colors[i][1], colors[i][2]);
            glVertex3f(x, 2.55f, 3.95f);
            glVertex3f(x + 0.55f, 2.55f, 3.95f);
            glVertex3f(x + 0.27f, 2.15f, 3.95f);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    }

    void DrawLatticeArch(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, 0.35f, z);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawBlock(-1.15f, 0.0f, -0.08f, 1.15f, 2.35f, 0.08f, 0.42f, 0.28f, 0.14f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
        glColor4f(0.45f, 0.62f, 0.82f, 0.40f);
        glBegin(GL_QUADS);
        glVertex3f(-0.95f, 0.15f, 0.09f);
        glVertex3f(0.95f, 0.15f, 0.09f);
        glVertex3f(0.95f, 2.15f, 0.09f);
        glVertex3f(-0.95f, 2.15f, 0.09f);
        glEnd();
        glColor3f(0.78f, 0.80f, 0.84f);
        glLineWidth(1.6f);
        glBegin(GL_LINES);
        for (int i = -3; i <= 3; ++i)
        {
            glVertex3f(i * 0.28f, 0.15f, 0.10f);
            glVertex3f(i * 0.28f + 0.7f, 2.15f, 0.10f);
            glVertex3f(i * 0.28f, 0.15f, 0.10f);
            glVertex3f(i * 0.28f - 0.7f, 2.15f, 0.10f);
        }
        glEnd();
        glLineWidth(1.0f);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    void DrawCurvedRoof()
    {
        glColor3f(0.46f, 0.30f, 0.16f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 20; ++i)
        {
            const float t = Pi * i / 20.0f;
            const float x = cosf(t) * 4.7f;
            const float y = 2.55f + sinf(t) * 1.55f;
            glNormal3f(cosf(t), sinf(t), 0.0f);
            glVertex3f(x, y, -3.7f);
            glVertex3f(x, y, 3.7f);
        }
        glEnd();
    }

    void DrawRestaurantExterior()
    {
        DrawBlock(-4.8f, 0.0f, -3.8f, 4.8f, 0.28f, 4.3f, 0.50f, 0.34f, 0.16f);
        DrawPlankWall(-4.7f, -1.05f, 0.28f, 2.55f, 3.72f, 0.58f, 0.38f, 0.18f);
        DrawPlankWall(1.05f, 4.7f, 0.28f, 2.55f, 3.72f, 0.58f, 0.38f, 0.18f);
        DrawBlock(-4.7f, 0.28f, -3.72f, 4.7f, 2.55f, -3.52f, 0.54f, 0.35f, 0.16f);
        DrawBlock(-4.7f, 0.28f, -3.72f, -4.50f, 2.55f, 3.72f, 0.54f, 0.35f, 0.16f);
        DrawBlock(4.50f, 0.28f, -3.72f, 4.7f, 2.55f, 3.72f, 0.54f, 0.35f, 0.16f);

        DrawCurvedRoof();

        const float krabOpen = Doors::Krab();
        glPushMatrix();
        glTranslatef(-0.95f, 0.28f, 3.77f);
        glRotatef(-krabOpen * 88.0f, 0.0f, 1.0f, 0.0f);
        DrawBlock(0.0f, 0.0f, -0.07f, 0.87f, 1.87f, 0.07f, 0.55f, 0.72f, 0.86f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.95f, 0.28f, 3.77f);
        glRotatef(krabOpen * 88.0f, 0.0f, 1.0f, 0.0f);
        DrawBlock(-0.87f, 0.0f, -0.07f, 0.0f, 1.87f, 0.07f, 0.55f, 0.72f, 0.86f);
        glPopMatrix();
        DrawBlock(-0.95f, 2.15f, 3.70f, 0.95f, 2.32f, 3.84f, 0.42f, 0.28f, 0.14f);

        DrawWindowPane(-3.9f, -1.4f, 0.85f, 2.05f, 3.80f);
        DrawWindowPane(1.4f, 3.9f, 0.85f, 2.05f, 3.80f);
        DrawBlock(-3.95f, 0.78f, 3.74f, -1.35f, 0.88f, 3.86f, 0.40f, 0.26f, 0.12f);
        DrawBlock(1.35f, 0.78f, 3.74f, 3.95f, 0.88f, 3.86f, 0.40f, 0.26f, 0.12f);

        DrawLatticeArch(4.78f, 0.2f);
        DrawFlags();
        DrawSignPole();

        glPushMatrix();
        glTranslatef(1.6f, 3.85f, -1.2f);
        DrawCylinder(0.18f, 0.7f, 10, 0.40f, 0.40f, 0.42f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-0.4f, 4.05f, 0.4f);
        DrawCylinder(0.04f, 0.85f, 8, 0.25f, 0.25f, 0.28f);
        glTranslatef(0.0f, 0.85f, 0.0f);
        DrawCylinder(0.16f, 0.04f, 8, 0.25f, 0.25f, 0.28f);
        glPopMatrix();

        DrawBlock(-1.3f, 0.0f, 4.3f, 1.3f, 0.16f, 5.1f, 0.48f, 0.32f, 0.16f);
    }

    void DrawKitchenAndCashier()
    {
        DrawBlock(-4.2f, 0.0f, -3.4f, -1.3f, 0.78f, -2.35f, 0.62f, 0.42f, 0.22f);
        DrawBlock(-4.2f, 0.78f, -3.4f, -1.3f, 0.88f, -2.35f, 0.72f, 0.72f, 0.74f);
        DrawBlock(-3.9f, 0.88f, -3.2f, -2.7f, 1.05f, -2.55f, 0.18f, 0.18f, 0.20f);
        DrawBlock(-2.4f, 0.0f, -3.35f, -1.45f, 1.55f, -2.45f, 0.78f, 0.80f, 0.84f);
        DrawBlock(2.6f, 0.0f, 1.7f, 4.2f, 0.82f, 2.7f, 0.55f, 0.34f, 0.16f);
        DrawBlock(2.85f, 0.82f, 1.9f, 3.45f, 1.18f, 2.5f, 0.22f, 0.24f, 0.28f);
        DrawBlock(3.55f, 0.82f, 1.95f, 4.05f, 1.05f, 2.45f, 0.85f, 0.18f, 0.16f);

        DrawBlock(-4.3f, 1.45f, -3.45f, -1.4f, 2.05f, -3.28f, 0.48f, 0.30f, 0.14f);
    }

    void DrawRestaurantInterior()
    {
        DrawBlock(-4.45f, 0.02f, -3.45f, 4.45f, 0.07f, 3.45f, 0.22f, 0.52f, 0.24f);
        glDisable(GL_LIGHTING);
        glColor3f(0.14f, 0.36f, 0.16f);
        glBegin(GL_LINES);
        for (float x = -4.2f; x < 4.3f; x += 0.28f)
        {
            glVertex3f(x, 0.075f, -3.4f);
            glVertex3f(x, 0.075f, 3.4f);
        }
        glEnd();
        glEnable(GL_LIGHTING);

        DrawBlock(-4.45f, 0.07f, -3.45f, -4.32f, 2.45f, 3.45f, 0.50f, 0.34f, 0.16f);
        DrawBlock(4.32f, 0.07f, -3.45f, 4.45f, 2.45f, 3.45f, 0.50f, 0.34f, 0.16f);
        DrawBlock(-4.45f, 0.07f, -3.45f, 4.45f, 2.45f, -3.32f, 0.48f, 0.32f, 0.15f);
        DrawBlock(-4.45f, 2.35f, -3.45f, 4.45f, 2.50f, 3.45f, 0.42f, 0.28f, 0.14f);

        glPushMatrix();
        glTranslatef(-4.28f, 0.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawWindowPane(-2.6f, 2.6f, 0.75f, 2.05f, 0.0f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(4.28f, 0.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawWindowPane(-2.6f, 2.6f, 0.75f, 2.05f, 0.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-2.3f, 0.0f, 0.2f);
        DrawCylinder(0.12f, 2.4f, 10, 0.28f, 0.28f, 0.30f);
        glTranslatef(0.0f, 0.7f, 0.0f);
        DrawCylinder(0.15f, 0.12f, 10, 0.25f, 0.45f, 0.72f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(2.3f, 0.0f, 0.2f);
        DrawCylinder(0.12f, 2.4f, 10, 0.28f, 0.28f, 0.30f);
        glTranslatef(0.0f, 0.7f, 0.0f);
        DrawCylinder(0.15f, 0.12f, 10, 0.25f, 0.45f, 0.72f);
        glPopMatrix();

        DrawDiningTable(-2.9f, 1.3f);
        DrawDiningTable(2.9f, 1.3f);
        DrawDiningTable(-2.9f, -1.2f);
        DrawDiningTable(2.9f, -1.2f);
        DrawKitchenAndCashier();

        DrawLifeRing(-4.15f, 1.7f, 1.6f);
        DrawLifeRing(4.15f, 1.7f, -1.4f);
        DrawLifeRing(0.0f, 2.05f, -3.2f);

        glDisable(GL_LIGHTING);
        glColor3f(0.75f, 0.78f, 0.72f);
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        for (int i = 0; i < 6; ++i)
        {
            glVertex3f(-4.2f, 2.2f, -2.4f + i * 0.35f);
            glVertex3f(-3.3f, 1.3f, -2.4f + i * 0.35f);
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);

        DrawBlock(-0.7f, 0.07f, -3.30f, -0.08f, 1.85f, -3.18f, 0.55f, 0.72f, 0.86f);
        DrawBlock(0.08f, 0.07f, -3.30f, 0.70f, 1.85f, -3.18f, 0.55f, 0.72f, 0.86f);
    }

    void DrawPlaza()
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.90f, 0.78f, 0.50f);
        glBegin(GL_QUADS);
        glVertex3f(TownLayout::PlazaX - 7.4f, FloorY + 0.013f, TownLayout::PlazaZ - 3.4f);
        glVertex3f(TownLayout::PlazaX + 7.4f, FloorY + 0.013f, TownLayout::PlazaZ - 3.4f);
        glVertex3f(TownLayout::PlazaX + 7.4f, FloorY + 0.013f, TownLayout::PlazaZ + 3.6f);
        glVertex3f(TownLayout::PlazaX - 7.4f, FloorY + 0.013f, TownLayout::PlazaZ + 3.6f);
        glEnd();
        glEnable(GL_LIGHTING);
    }
}

void KrustyKrab::Draw(float timeSeconds) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    SetLighting(0.35f, 20.0f);

    DrawPlaza();

    glPushMatrix();
    glTranslatef(TownLayout::KrabX, FloorY, TownLayout::KrabZ);
    DrawRestaurantExterior();
    DrawRestaurantInterior();
    glTranslatef(1.6f, 0.0f, -1.2f);
    DrawSmoke(timeSeconds);
    glPopMatrix();

    glPopAttrib();
}
