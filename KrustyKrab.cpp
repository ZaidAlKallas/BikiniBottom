#include "KrustyKrab.h"
#include "WorldLayout.h"
#include "SceneDraw.h"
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
        for (int i = 0; i < 5; ++i)
        {
            const float t = timeSeconds * 0.55f + i * 0.55f;
            const float rise = fmodf(t, 2.4f);
            const float sway = 0.12f * sinf(t * 2.2f);
            glPushMatrix();
            glTranslatef(sway, 3.55f + rise, 0.0f);
            glColor4f(0.78f, 0.78f, 0.80f, 0.28f - rise * 0.08f);
            DrawEllipsoid(0.16f + rise * 0.08f, 0.12f + rise * 0.05f,
                0.16f + rise * 0.08f, 8, 10, 0.78f, 0.78f, 0.80f);
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }

    void DrawAnchor()
    {
        DrawCylinder(0.05f, 0.85f, 8, 0.55f, 0.58f, 0.62f);
        DrawBlock(-0.28f, 0.08f, -0.05f, 0.28f, 0.16f, 0.05f, 0.55f, 0.58f, 0.62f);
        DrawBlock(-0.05f, 0.72f, -0.05f, 0.05f, 0.92f, 0.05f, 0.55f, 0.58f, 0.62f);
        glPushMatrix();
        glTranslatef(0.0f, 0.92f, 0.0f);
        DrawRing(0.12f, 0.0f, 16, 0.55f, 0.58f, 0.62f);
        glPopMatrix();
    }

    void DrawStool(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, 0.0f, z);
        DrawCylinder(0.05f, 0.38f, 8, 0.42f, 0.24f, 0.12f);
        glTranslatef(0.0f, 0.38f, 0.0f);
        DrawCylinder(0.16f, 0.05f, 12, 0.72f, 0.18f, 0.14f);
        glPopMatrix();
    }

    void DrawDiningTable(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, 0.0f, z);
        DrawCylinder(0.07f, 0.48f, 8, 0.40f, 0.22f, 0.10f);
        glTranslatef(0.0f, 0.48f, 0.0f);
        DrawCylinder(0.48f, 0.06f, 16, 0.62f, 0.38f, 0.18f);
        glTranslatef(0.0f, 0.07f, 0.0f);
        DrawCylinder(0.10f, 0.05f, 10, 0.92f, 0.78f, 0.22f);
        glPopMatrix();
        DrawStool(x - 0.62f, z);
        DrawStool(x + 0.62f, z);
        DrawStool(x, z - 0.62f);
        DrawStool(x, z + 0.62f);
    }

    void DrawCashier()
    {
        DrawBlock(-1.55f, 0.0f, 1.35f, 1.55f, 0.78f, 2.05f, 0.55f, 0.32f, 0.16f);
        DrawBlock(-1.55f, 0.78f, 1.35f, 1.55f, 0.88f, 2.05f, 0.72f, 0.48f, 0.22f);
        DrawBlock(-0.42f, 0.88f, 1.48f, 0.18f, 1.22f, 1.92f, 0.22f, 0.24f, 0.28f);
        DrawBlock(-0.38f, 1.05f, 1.90f, 0.14f, 1.18f, 1.94f, 0.35f, 0.85f, 0.42f);
        DrawBlock(0.55f, 0.88f, 1.55f, 1.15f, 1.05f, 1.95f, 0.85f, 0.18f, 0.16f);
        DrawBlock(-1.35f, 0.88f, 1.55f, -0.85f, 1.18f, 1.92f, 0.92f, 0.82f, 0.28f);
    }

    void DrawKitchen()
    {
        DrawBlock(-3.90f, 0.0f, -3.35f, 3.90f, 0.72f, -2.35f, 0.62f, 0.64f, 0.68f);
        DrawBlock(-3.90f, 0.72f, -3.35f, 3.90f, 0.80f, -2.35f, 0.78f, 0.80f, 0.84f);
        DrawBlock(-1.15f, 0.80f, -2.35f, 1.15f, 0.92f, -1.55f, 0.18f, 0.18f, 0.20f);
        DrawBlock(-1.05f, 0.92f, -2.22f, 1.05f, 0.96f, -1.68f, 0.85f, 0.35f, 0.12f);

        DrawBlock(-3.55f, 0.80f, -3.15f, -2.55f, 1.35f, -2.50f, 0.72f, 0.74f, 0.78f);
        DrawBlock(-2.25f, 0.80f, -3.10f, -1.45f, 1.05f, -2.55f, 0.55f, 0.58f, 0.62f);
        DrawBlock(1.55f, 0.80f, -3.15f, 2.45f, 1.42f, -2.48f, 0.70f, 0.72f, 0.76f);
        DrawBlock(2.70f, 0.0f, -3.20f, 3.70f, 1.55f, -2.45f, 0.82f, 0.84f, 0.88f);

        DrawBlock(-3.70f, 1.55f, -3.32f, 3.70f, 2.15f, -3.18f, 0.48f, 0.28f, 0.14f);
        DrawBlock(-3.40f, 1.68f, -3.17f, -1.40f, 2.02f, -3.12f, 0.92f, 0.78f, 0.22f);
        DrawBlock(-1.10f, 1.68f, -3.17f, 1.10f, 2.02f, -3.12f, 0.92f, 0.78f, 0.22f);
        DrawBlock(1.40f, 1.68f, -3.17f, 3.40f, 2.02f, -3.12f, 0.92f, 0.78f, 0.22f);

        glPushMatrix();
        glTranslatef(-0.55f, 0.96f, -1.95f);
        DrawCylinder(0.16f, 0.05f, 12, 0.92f, 0.72f, 0.22f);
        glTranslatef(0.55f, 0.0f, 0.08f);
        DrawCylinder(0.16f, 0.05f, 12, 0.92f, 0.72f, 0.22f);
        glTranslatef(0.55f, 0.0f, -0.06f);
        DrawCylinder(0.16f, 0.05f, 12, 0.92f, 0.72f, 0.22f);
        glPopMatrix();
    }

    void DrawBoatHull()
    {
        const float left = -TownLayout::KrabHalfW - 0.35f;
        const float right = TownLayout::KrabHalfW + 0.35f;
        const float back = -TownLayout::KrabHalfD - 0.55f;
        const float front = TownLayout::KrabHalfD + 0.25f;

        DrawBlock(left, 0.0f, back, right, 0.18f, front - 0.42f, 0.48f, 0.28f, 0.14f);
        DrawBlock(left, 0.0f, front - 0.42f, -TownLayout::KrabDoorHalf, 0.18f, front,
            0.48f, 0.28f, 0.14f);
        DrawBlock(TownLayout::KrabDoorHalf, 0.0f, front - 0.42f, right, 0.18f, front,
            0.48f, 0.28f, 0.14f);
        DrawBlock(left + 0.18f, 0.18f, back + 0.12f, left + 0.48f, 2.55f, front - 0.08f,
            0.62f, 0.38f, 0.18f);
        DrawBlock(right - 0.48f, 0.18f, back + 0.12f, right - 0.18f, 2.55f, front - 0.08f,
            0.62f, 0.38f, 0.18f);
        DrawBlock(left + 0.18f, 0.18f, back + 0.12f, right - 0.18f, 2.55f, back + 0.42f,
            0.62f, 0.38f, 0.18f);
        DrawBlock(left + 0.18f, 0.18f, front - 0.38f,
            -TownLayout::KrabDoorHalf, 2.55f, front - 0.08f, 0.62f, 0.38f, 0.18f);
        DrawBlock(TownLayout::KrabDoorHalf, 0.18f, front - 0.38f,
            right - 0.18f, 2.55f, front - 0.08f, 0.62f, 0.38f, 0.18f);
        DrawBlock(-TownLayout::KrabDoorHalf, 2.12f, front - 0.38f,
            TownLayout::KrabDoorHalf, 2.55f, front - 0.08f, 0.62f, 0.38f, 0.18f);

        glDisable(GL_LIGHTING);
        glColor3f(0.78f, 0.18f, 0.12f);
        glBegin(GL_TRIANGLES);
        glVertex3f(left + 0.15f, 0.55f, front - 0.05f);
        glVertex3f(-TownLayout::KrabDoorHalf - 0.15f, 0.55f, front - 0.05f);
        glVertex3f(left + 0.35f, 0.55f, front + 0.85f);
        glVertex3f(TownLayout::KrabDoorHalf + 0.15f, 0.55f, front - 0.05f);
        glVertex3f(right - 0.15f, 0.55f, front - 0.05f);
        glVertex3f(right - 0.35f, 0.55f, front + 0.85f);
        glEnd();
        glEnable(GL_LIGHTING);

        DrawBlock(left + 0.10f, 2.55f, back + 0.05f, right - 0.10f, 2.78f, front + 0.05f,
            0.38f, 0.22f, 0.12f);

        DrawBlock(-1.85f, 2.78f, -0.55f, 1.85f, 3.55f, 0.55f, 0.18f, 0.42f, 0.72f);
        DrawBlock(-1.55f, 2.95f, 0.56f, 1.55f, 3.38f, 0.64f, 0.95f, 0.82f, 0.18f);

        glPushMatrix();
        glTranslatef(2.55f, 2.78f, -1.55f);
        DrawCylinder(0.22f, 0.85f, 10, 0.42f, 0.24f, 0.14f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-3.55f, 0.55f, 2.55f);
        DrawAnchor();
        glPopMatrix();

        DrawBlock(-0.95f, 0.55f, front - 0.12f, -0.82f, 2.15f, front + 0.08f,
            0.28f, 0.16f, 0.08f);
        DrawBlock(0.82f, 0.55f, front - 0.12f, 0.95f, 2.15f, front + 0.08f,
            0.28f, 0.16f, 0.08f);
        DrawBlock(-0.95f, 2.02f, front - 0.12f, 0.95f, 2.18f, front + 0.08f,
            0.28f, 0.16f, 0.08f);

        glDisable(GL_LIGHTING);
        glColor3f(0.55f, 0.82f, 0.95f);
        glBegin(GL_QUADS);
        glVertex3f(-3.35f, 1.35f, front - 0.08f);
        glVertex3f(-2.15f, 1.35f, front - 0.08f);
        glVertex3f(-2.15f, 2.15f, front - 0.08f);
        glVertex3f(-3.35f, 2.15f, front - 0.08f);
        glVertex3f(2.15f, 1.35f, front - 0.08f);
        glVertex3f(3.35f, 1.35f, front - 0.08f);
        glVertex3f(3.35f, 2.15f, front - 0.08f);
        glVertex3f(2.15f, 2.15f, front - 0.08f);
        glEnd();
        glEnable(GL_LIGHTING);
    }

    void DrawRestaurantInterior()
    {
        DrawBlock(-TownLayout::KrabHalfW + 0.22f, 0.02f, -TownLayout::KrabHalfD + 0.22f,
            TownLayout::KrabHalfW - 0.22f, 0.06f, TownLayout::KrabHalfD - 0.22f,
            0.72f, 0.55f, 0.28f);

        DrawBlock(-TownLayout::KrabHalfW + 0.22f, 0.06f, -TownLayout::KrabHalfD + 0.22f,
            -TownLayout::KrabHalfW + 0.28f, 2.45f, TownLayout::KrabHalfD - 0.22f,
            0.78f, 0.62f, 0.38f);
        DrawBlock(TownLayout::KrabHalfW - 0.28f, 0.06f, -TownLayout::KrabHalfD + 0.22f,
            TownLayout::KrabHalfW - 0.22f, 2.45f, TownLayout::KrabHalfD - 0.22f,
            0.78f, 0.62f, 0.38f);
        DrawBlock(-TownLayout::KrabHalfW + 0.22f, 0.06f, -TownLayout::KrabHalfD + 0.22f,
            TownLayout::KrabHalfW - 0.22f, 2.45f, -TownLayout::KrabHalfD + 0.28f,
            0.74f, 0.58f, 0.34f);

        DrawCashier();
        DrawKitchen();
        DrawDiningTable(-2.95f, 0.00f);
        DrawDiningTable(2.95f, 0.00f);
        DrawDiningTable(-2.95f, -1.35f);
        DrawDiningTable(2.95f, -1.35f);

        DrawBlock(-0.55f, 2.15f, 0.85f, 0.55f, 2.28f, 1.15f, 0.95f, 0.82f, 0.22f);
        DrawCylinder(0.04f, 0.35f, 8, 0.35f, 0.28f, 0.16f);
    }

    void DrawChumBucket()
    {
        glPushMatrix();
        glTranslatef(TownLayout::ChumX, FloorY, TownLayout::ChumZ);
        DrawCylinder(1.55f, 2.35f, 18, 0.55f, 0.18f, 0.16f);
        glTranslatef(0.0f, 2.35f, 0.0f);
        DrawCylinder(1.72f, 0.18f, 18, 0.42f, 0.14f, 0.12f);
        glTranslatef(0.0f, 0.18f, 0.0f);
        DrawCylinder(0.18f, 0.55f, 10, 0.35f, 0.35f, 0.38f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(TownLayout::ChumX, FloorY, TownLayout::ChumZ + 1.52f);
        DrawBlock(-0.38f, 0.0f, 0.0f, 0.38f, 1.15f, 0.16f, 0.22f, 0.12f, 0.10f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(TownLayout::ChumX, FloorY + 2.85f, TownLayout::ChumZ);
        DrawBlock(-0.85f, 0.0f, -0.12f, 0.85f, 0.42f, 0.12f, 0.18f, 0.18f, 0.20f);
        glPopMatrix();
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

        glColor3f(0.82f, 0.70f, 0.42f);
        glBegin(GL_QUADS);
        glVertex3f(TownLayout::KrabX - 0.7f, FloorY + 0.016f, TownLayout::KrabZ + TownLayout::KrabHalfD);
        glVertex3f(TownLayout::KrabX + 0.7f, FloorY + 0.016f, TownLayout::KrabZ + TownLayout::KrabHalfD);
        glVertex3f(TownLayout::KrabX + 0.7f, FloorY + 0.016f, TownLayout::PlazaZ);
        glVertex3f(TownLayout::KrabX - 0.7f, FloorY + 0.016f, TownLayout::PlazaZ);
        glEnd();
        glEnable(GL_LIGHTING);

        glPushMatrix();
        glTranslatef(TownLayout::PlazaX, FloorY, TownLayout::PlazaZ);
        DrawCylinder(0.55f, 0.18f, 16, 0.55f, 0.55f, 0.58f);
        glTranslatef(0.0f, 0.18f, 0.0f);
        DrawCylinder(0.18f, 0.85f, 10, 0.62f, 0.62f, 0.66f);
        glTranslatef(0.0f, 0.85f, 0.0f);
        DrawEllipsoid(0.42f, 0.12f, 0.42f, 8, 12, 0.35f, 0.62f, 0.78f);
        glPopMatrix();

        DrawBlock(TownLayout::PlazaX - 5.6f, FloorY, TownLayout::PlazaZ + 1.6f,
            TownLayout::PlazaX - 4.2f, FloorY + 0.32f, TownLayout::PlazaZ + 2.05f,
            0.48f, 0.28f, 0.14f);
        DrawBlock(TownLayout::PlazaX + 4.2f, FloorY, TownLayout::PlazaZ + 1.6f,
            TownLayout::PlazaX + 5.6f, FloorY + 0.32f, TownLayout::PlazaZ + 2.05f,
            0.48f, 0.28f, 0.14f);
    }
}

void KrustyKrab::Draw(float timeSeconds) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    SetLighting(0.35f, 20.0f);

    DrawPlaza();
    DrawChumBucket();

    glPushMatrix();
    glTranslatef(TownLayout::KrabX, FloorY, TownLayout::KrabZ);
    DrawBoatHull();
    DrawRestaurantInterior();
    glTranslatef(2.55f, 0.0f, -1.55f);
    DrawSmoke(timeSeconds);
    glPopMatrix();

    glPopAttrib();
}
