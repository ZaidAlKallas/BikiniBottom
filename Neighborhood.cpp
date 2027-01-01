#include "Neighborhood.h"
#include "WorldLayout.h"
#include "SceneDraw.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    using namespace SceneDraw;

    const float FloorY = WorldLayout::VisibleFloorY;

    void DrawFlower(float x, float z, float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(x, FloorY, z);
        DrawCylinder(0.035f, 0.42f, 8, 0.18f, 0.62f, 0.22f);
        glTranslatef(0.0f, 0.46f, 0.0f);
        DrawEllipsoid(0.13f, 0.08f, 0.13f, 8, 10, red, green, blue);
        glPopMatrix();
    }

    void DrawStreetLamp(float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, FloorY, z);
        DrawCylinder(0.06f, 1.55f, 8, 0.28f, 0.30f, 0.34f);
        glTranslatef(0.0f, 1.55f, 0.0f);
        DrawEllipsoid(0.16f, 0.12f, 0.16f, 8, 10, 0.98f, 0.92f, 0.45f);
        glPopMatrix();
    }

    void DrawPath()
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.86f, 0.74f, 0.46f);
        glBegin(GL_QUADS);
        glVertex3f(WorldLayout::WorldLeft + 1.0f, FloorY + 0.012f,
            TownLayout::StreetZ - TownLayout::StreetHalfWidth);
        glVertex3f(-1.2f, FloorY + 0.012f,
            TownLayout::StreetZ - TownLayout::StreetHalfWidth);
        glVertex3f(-1.2f, FloorY + 0.012f,
            TownLayout::StreetZ + TownLayout::StreetHalfWidth);
        glVertex3f(WorldLayout::WorldLeft + 1.0f, FloorY + 0.012f,
            TownLayout::StreetZ + TownLayout::StreetHalfWidth);
        glEnd();

        glColor3f(0.78f, 0.66f, 0.40f);
        glBegin(GL_QUADS);
        glVertex3f(TownLayout::PineappleX - 0.55f, FloorY + 0.014f, TownLayout::StreetZ);
        glVertex3f(TownLayout::PineappleX + 0.55f, FloorY + 0.014f, TownLayout::StreetZ);
        glVertex3f(TownLayout::PineappleX + 0.55f, FloorY + 0.014f,
            TownLayout::PineappleZ + TownLayout::PineappleOuterR + 0.15f);
        glVertex3f(TownLayout::PineappleX - 0.55f, FloorY + 0.014f,
            TownLayout::PineappleZ + TownLayout::PineappleOuterR + 0.15f);
        glEnd();
        glEnable(GL_LIGHTING);
    }

    void DrawShipWheel(float radius)
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.95f, 0.82f, 0.18f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 24; ++i)
        {
            const float angle = 2.0f * Pi * i / 24.0f;
            glVertex3f(cosf(angle) * radius, sinf(angle) * radius, 0.0f);
        }
        glEnd();
        glBegin(GL_LINES);
        for (int i = 0; i < 8; ++i)
        {
            const float angle = 2.0f * Pi * i / 8.0f;
            glVertex3f(0.0f, 0.0f, 0.0f);
            glVertex3f(cosf(angle) * radius, sinf(angle) * radius, 0.0f);
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    void DrawPorthole(float x, float y, float z, float yawDegrees)
    {
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glDisable(GL_LIGHTING);
        DrawDisk(0.28f, 18, 0.18f, 0.42f, 0.78f);
        glTranslatef(0.0f, 0.02f, 0.0f);
        DrawDisk(0.20f, 18, 0.55f, 0.86f, 0.98f);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    void DrawPineappleDiamonds()
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.78f, 0.42f, 0.08f);
        glLineWidth(1.6f);
        for (int band = 0; band < 8; ++band)
        {
            const float t = (band + 0.5f) / 8.0f;
            const float lat = -Pi * 0.42f + t * Pi * 0.84f;
            const float y = sinf(lat) * TownLayout::PineappleRadiusY;
            const float ring = cosf(lat);
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < 20; ++i)
            {
                const float lon = 2.0f * Pi * i / 20.0f + band * 0.16f;
                glVertex3f(cosf(lon) * ring * TownLayout::PineappleRadiusXZ * 1.01f,
                    y,
                    sinf(lon) * ring * TownLayout::PineappleRadiusXZ * 1.01f);
            }
            glEnd();
        }
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    void DrawPineappleLeaves()
    {
        glPushMatrix();
        glTranslatef(0.0f, TownLayout::PineappleRadiusY - 0.15f, 0.0f);
        for (int i = 0; i < 10; ++i)
        {
            glPushMatrix();
            glRotatef(i * 36.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(18.0f + (i % 2) * 10.0f, 1.0f, 0.0f, 0.0f);
            glScalef(0.28f, 1.0f, 0.10f);
            DrawCone(0.55f, 1.85f + (i % 3) * 0.18f, 8, 0.18f, 0.62f, 0.16f);
            glPopMatrix();
        }
        DrawCone(0.22f, 1.35f, 8, 0.22f, 0.70f, 0.18f);
        glPopMatrix();
    }

    void DrawCouch()
    {
        DrawBlock(-0.48f, 0.00f, -0.42f, 0.48f, 0.28f, 0.42f, 0.18f, 0.55f, 0.28f);
        DrawBlock(-0.48f, 0.28f, -0.42f, 0.48f, 0.62f, -0.22f, 0.16f, 0.48f, 0.24f);
        DrawBlock(-0.52f, 0.18f, -0.42f, -0.40f, 0.50f, 0.42f, 0.14f, 0.42f, 0.22f);
        DrawBlock(0.40f, 0.18f, -0.42f, 0.52f, 0.50f, 0.42f, 0.14f, 0.42f, 0.22f);
    }

    void DrawTelevision()
    {
        DrawBlock(-0.28f, 0.00f, -0.18f, 0.28f, 0.12f, 0.18f, 0.22f, 0.22f, 0.24f);
        DrawBlock(-0.32f, 0.12f, -0.16f, 0.32f, 0.62f, 0.16f, 0.18f, 0.20f, 0.24f);
        glDisable(GL_LIGHTING);
        glColor3f(0.35f, 0.78f, 0.95f);
        glBegin(GL_QUADS);
        glVertex3f(-0.24f, 0.20f, 0.165f);
        glVertex3f(0.24f, 0.20f, 0.165f);
        glVertex3f(0.24f, 0.54f, 0.165f);
        glVertex3f(-0.24f, 0.54f, 0.165f);
        glEnd();
        glEnable(GL_LIGHTING);
    }

    void DrawSnailShell()
    {
        DrawEllipsoid(0.22f, 0.16f, 0.28f, 10, 12, 0.92f, 0.55f, 0.72f);
        glPushMatrix();
        glTranslatef(0.0f, 0.08f, 0.22f);
        DrawEllipsoid(0.10f, 0.08f, 0.12f, 8, 10, 0.95f, 0.78f, 0.82f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-0.04f, 0.16f, 0.30f);
        DrawCylinder(0.015f, 0.12f, 6, 0.95f, 0.78f, 0.82f);
        glTranslatef(0.08f, 0.0f, 0.0f);
        DrawCylinder(0.015f, 0.12f, 6, 0.95f, 0.78f, 0.82f);
        glPopMatrix();
    }

    void DrawPineappleInterior()
    {
        glPushMatrix();
        glTranslatef(0.0f, 0.02f, 0.0f);
        DrawDisk(TownLayout::PineappleInnerR - 0.04f, 28, 0.72f, 0.52f, 0.28f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, TownLayout::PineappleRadiusY, 0.0f);
        DrawEllipsoid(TownLayout::PineappleRadiusXZ * 0.86f,
            TownLayout::PineappleRadiusY * 0.86f,
            TownLayout::PineappleRadiusXZ * 0.86f,
            16, 22, 0.93f, 0.78f, 0.48f, true,
            TownLayout::PineappleDoorHalf,
            -TownLayout::PineappleRadiusY + 0.02f,
            -TownLayout::PineappleRadiusY + 1.85f, true);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.015f, 0.0f);
        DrawDisk(0.72f, 20, 0.78f, 0.22f, 0.18f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-1.05f, 0.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawCouch();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(1.15f, 0.0f, 0.0f);
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        DrawTelevision();
        glPopMatrix();

        DrawBlock(-0.38f, 0.0f, -0.38f, 0.38f, 0.28f, 0.38f, 0.55f, 0.32f, 0.16f);
        DrawCylinder(0.05f, 0.28f, 8, 0.42f, 0.24f, 0.12f);

        DrawBlock(-1.40f, 0.0f, -1.72f, 1.40f, 0.62f, -1.32f, 0.86f, 0.86f, 0.80f);
        DrawBlock(-1.40f, 0.62f, -1.72f, 1.40f, 0.70f, -1.32f, 0.55f, 0.58f, 0.62f);
        DrawBlock(0.90f, 0.0f, -1.28f, 1.42f, 1.15f, -0.78f, 0.78f, 0.82f, 0.88f);
        DrawBlock(-1.38f, 0.70f, -1.70f, -0.85f, 0.78f, -1.38f, 0.25f, 0.25f, 0.28f);
        DrawBlock(0.15f, 0.70f, -1.68f, 0.55f, 0.92f, -1.38f, 0.72f, 0.18f, 0.16f);

        glPushMatrix();
        glTranslatef(-0.15f, 0.0f, 1.15f);
        DrawSnailShell();
        glTranslatef(0.38f, 0.0f, 0.05f);
        DrawCylinder(0.12f, 0.06f, 12, 0.85f, 0.22f, 0.18f);
        glPopMatrix();

        DrawBlock(-1.55f, 0.0f, -0.85f, -1.28f, 1.05f, 0.15f, 0.42f, 0.26f, 0.14f);
        DrawBlock(-1.52f, 0.72f, -0.78f, -1.30f, 0.98f, -0.55f, 0.82f, 0.22f, 0.18f);
        DrawBlock(-1.52f, 0.72f, -0.48f, -1.30f, 0.98f, -0.22f, 0.22f, 0.42f, 0.78f);
        DrawBlock(-1.52f, 0.38f, -0.78f, -1.30f, 0.64f, -0.55f, 0.92f, 0.78f, 0.22f);

        glPushMatrix();
        glTranslatef(0.0f, 1.55f, 0.0f);
        DrawCylinder(0.04f, 0.35f, 8, 0.35f, 0.28f, 0.16f);
        glTranslatef(0.0f, -0.08f, 0.0f);
        DrawEllipsoid(0.22f, 0.10f, 0.22f, 8, 10, 0.98f, 0.90f, 0.45f);
        glPopMatrix();
    }

    void DrawPineappleHouse()
    {
        glPushMatrix();
        glTranslatef(TownLayout::PineappleX,
            FloorY + TownLayout::PineappleRadiusY, TownLayout::PineappleZ);

        DrawEllipsoid(TownLayout::PineappleRadiusXZ, TownLayout::PineappleRadiusY,
            TownLayout::PineappleRadiusXZ, 18, 24, 0.96f, 0.62f, 0.12f, true,
            TownLayout::PineappleDoorHalf,
            -TownLayout::PineappleRadiusY + 0.02f,
            -TownLayout::PineappleRadiusY + 1.85f);
        DrawPineappleDiamonds();
        DrawPineappleLeaves();

        glPushMatrix();
        glTranslatef(0.0f, -TownLayout::PineappleRadiusY, 0.0f);
        DrawPineappleInterior();
        glPopMatrix();

        const float doorZ = TownLayout::PineappleRadiusXZ * 0.78f;
        DrawBlock(-0.82f, -TownLayout::PineappleRadiusY, doorZ - 0.08f,
            -0.70f, -TownLayout::PineappleRadiusY + 1.78f, doorZ + 0.10f,
            0.18f, 0.38f, 0.72f);
        DrawBlock(0.70f, -TownLayout::PineappleRadiusY, doorZ - 0.08f,
            0.82f, -TownLayout::PineappleRadiusY + 1.78f, doorZ + 0.10f,
            0.18f, 0.38f, 0.72f);
        DrawBlock(-0.82f, -TownLayout::PineappleRadiusY + 1.66f, doorZ - 0.08f,
            0.82f, -TownLayout::PineappleRadiusY + 1.82f, doorZ + 0.10f,
            0.18f, 0.38f, 0.72f);

        glPushMatrix();
        glTranslatef(0.0f, -TownLayout::PineappleRadiusY + 0.95f, doorZ + 0.12f);
        DrawShipWheel(0.28f);
        glPopMatrix();

        DrawPorthole(-1.55f, -0.35f, 2.35f, -28.0f);
        DrawPorthole(1.55f, -0.35f, 2.35f, 28.0f);

        glPushMatrix();
        glTranslatef(1.55f, TownLayout::PineappleRadiusY * 0.15f, -1.15f);
        DrawCylinder(0.16f, 0.85f, 10, 0.55f, 0.28f, 0.16f);
        glPopMatrix();

        glPopMatrix();
    }

    void DrawRockHouse()
    {
        glPushMatrix();
        glTranslatef(TownLayout::RockX, FloorY, TownLayout::RockZ);
        glPushMatrix();
        glTranslatef(0.0f, 1.35f, 0.0f);
        glScalef(1.15f, 0.92f, 1.05f);
        DrawEllipsoid(1.85f, 1.55f, 1.70f, 14, 18, 0.62f, 0.38f, 0.42f);
        glPopMatrix();

        DrawBlock(-0.42f, 0.0f, 1.42f, 0.42f, 1.15f, 1.62f, 0.42f, 0.26f, 0.14f);
        DrawBlock(-0.08f, 0.52f, 1.60f, 0.08f, 0.64f, 1.68f, 0.85f, 0.72f, 0.18f);

        glDisable(GL_LIGHTING);
        glColor3f(0.18f, 0.16f, 0.16f);
        glBegin(GL_QUADS);
        glVertex3f(-0.55f, 1.55f, 1.52f);
        glVertex3f(-0.22f, 1.55f, 1.58f);
        glVertex3f(-0.22f, 1.82f, 1.50f);
        glVertex3f(-0.55f, 1.82f, 1.44f);
        glVertex3f(0.22f, 1.55f, 1.58f);
        glVertex3f(0.55f, 1.55f, 1.52f);
        glVertex3f(0.55f, 1.82f, 1.44f);
        glVertex3f(0.22f, 1.82f, 1.50f);
        glEnd();
        glEnable(GL_LIGHTING);

        glPushMatrix();
        glTranslatef(0.55f, 2.45f, -0.25f);
        DrawCylinder(0.10f, 0.55f, 8, 0.45f, 0.28f, 0.22f);
        glPopMatrix();

        DrawBlock(-1.35f, 0.0f, 1.55f, 1.35f, 0.08f, 2.35f, 0.78f, 0.68f, 0.42f);
        glPopMatrix();
    }

    void DrawSquidwardHouse()
    {
        glPushMatrix();
        glTranslatef(TownLayout::SquidX, FloorY, TownLayout::SquidZ);

        glPushMatrix();
        glTranslatef(0.0f, 2.15f, 0.0f);
        glScalef(0.92f, 1.35f, 0.88f);
        DrawEllipsoid(1.55f, 1.70f, 1.45f, 16, 18, 0.42f, 0.58f, 0.62f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 2.05f, 1.15f);
        glRotatef(18.0f, 1.0f, 0.0f, 0.0f);
        DrawCylinder(0.28f, 1.15f, 12, 0.38f, 0.54f, 0.58f);
        glTranslatef(0.0f, 1.15f, 0.0f);
        DrawEllipsoid(0.34f, 0.22f, 0.30f, 10, 12, 0.36f, 0.52f, 0.56f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-0.55f, 2.85f, 1.05f);
        DrawEllipsoid(0.32f, 0.38f, 0.12f, 10, 12, 0.18f, 0.22f, 0.28f);
        glTranslatef(0.0f, 0.0f, 0.04f);
        DrawEllipsoid(0.22f, 0.26f, 0.08f, 8, 10, 0.55f, 0.82f, 0.92f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.55f, 2.85f, 1.05f);
        DrawEllipsoid(0.32f, 0.38f, 0.12f, 10, 12, 0.18f, 0.22f, 0.28f);
        glTranslatef(0.0f, 0.0f, 0.04f);
        DrawEllipsoid(0.22f, 0.26f, 0.08f, 8, 10, 0.55f, 0.82f, 0.92f);
        glPopMatrix();

        DrawBlock(-0.38f, 0.0f, 1.18f, 0.38f, 1.05f, 1.42f, 0.28f, 0.18f, 0.12f);
        DrawBlock(-0.06f, 0.48f, 1.40f, 0.06f, 0.60f, 1.48f, 0.82f, 0.70f, 0.18f);

        glPushMatrix();
        glTranslatef(0.0f, 4.35f, 0.0f);
        DrawCylinder(0.18f, 0.42f, 8, 0.36f, 0.50f, 0.54f);
        glPopMatrix();

        DrawBlock(-0.85f, 0.0f, 1.35f, 0.85f, 0.07f, 2.15f, 0.70f, 0.62f, 0.48f);
        glPopMatrix();
    }
}

void Neighborhood::Draw(float timeSeconds) const
{
    (void)timeSeconds;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_LINE_BIT | GL_POLYGON_BIT);
    glDisable(GL_TEXTURE_2D);
    SetLighting(0.36f, 18.0f);

    DrawPath();
    DrawStreetLamp(-44.0f, TownLayout::StreetZ + 1.7f);
    DrawStreetLamp(-32.0f, TownLayout::StreetZ + 1.7f);
    DrawStreetLamp(-20.5f, TownLayout::StreetZ + 1.7f);

    DrawFlower(-46.5f, -7.4f, 0.95f, 0.35f, 0.55f);
    DrawFlower(-43.8f, -6.9f, 0.95f, 0.82f, 0.22f);
    DrawFlower(-33.4f, -7.2f, 0.45f, 0.55f, 0.95f);
    DrawFlower(-29.6f, -6.8f, 0.95f, 0.42f, 0.28f);
    DrawFlower(-35.2f, -7.6f, 0.85f, 0.28f, 0.72f);
    DrawFlower(-52.8f, -7.1f, 0.98f, 0.55f, 0.18f);

    DrawSquidwardHouse();
    DrawPineappleHouse();
    DrawRockHouse();

    glPopAttrib();
}
