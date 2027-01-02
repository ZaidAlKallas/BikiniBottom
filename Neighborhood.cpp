#include "Neighborhood.h"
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

    void DrawSeaweed(float x, float z, float height, float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(x, FloorY + 0.02f, z);
        for (int i = 0; i < 5; ++i)
        {
            glPushMatrix();
            glRotatef(i * 62.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(-8.0f + (i % 3) * 8.0f, 1.0f, 0.0f, 0.0f);
            DrawCone(0.055f, height * (0.72f + (i % 3) * 0.12f),
                7, red, green, blue);
            glPopMatrix();
        }
        glPopMatrix();
    }

    void DrawCoralCluster(float x, float z, float scale,
        float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(x, FloorY + 0.02f, z);
        glScalef(scale, scale, scale);
        DrawCylinder(0.18f, 0.42f, 9, red * 0.72f, green * 0.72f, blue * 0.72f);
        for (int i = 0; i < 5; ++i)
        {
            glPushMatrix();
            glRotatef(i * 72.0f, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.12f, 0.18f, 0.0f);
            glRotatef(-18.0f + (i % 2) * 36.0f, 0.0f, 0.0f, 1.0f);
            DrawCylinder(0.055f, 0.48f + (i % 3) * 0.10f, 7, red, green, blue);
            glPopMatrix();
        }
        glPopMatrix();
    }

    void DrawShell(float x, float z, float yawDegrees, float scale)
    {
        glPushMatrix();
        glTranslatef(x, FloorY + 0.045f, z);
        glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
        glScalef(scale, scale, scale);
        DrawEllipsoid(0.20f, 0.10f, 0.14f, 8, 12, 0.92f, 0.72f, 0.62f);
        glDisable(GL_LIGHTING);
        glColor3f(0.58f, 0.38f, 0.32f);
        glBegin(GL_LINES);
        for (int i = -2; i <= 2; ++i)
        {
            glVertex3f(i * 0.055f, 0.10f, -0.13f);
            glVertex3f(i * 0.035f, 0.10f, 0.13f);
        }
        glEnd();
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    void DrawPebblePatch(float cx, float cz, float radius)
    {
        for (int i = 0; i < 12; ++i)
        {
            const float angle = i * 2.399963f;
            const float distance = radius * (0.18f + (i % 5) * 0.17f);
            const float x = cx + cosf(angle) * distance;
            const float z = cz + sinf(angle) * distance * 0.72f;
            glPushMatrix();
            glTranslatef(x, FloorY + 0.025f, z);
            glRotatef(i * 31.0f, 0.0f, 1.0f, 0.0f);
            glScalef(1.0f, 0.55f + (i % 3) * 0.12f, 0.72f);
            DrawEllipsoid(0.10f + (i % 4) * 0.018f, 0.08f,
                0.09f, 6, 8, 0.42f + (i % 3) * 0.08f,
                0.38f + (i % 2) * 0.08f, 0.32f);
            glPopMatrix();
        }
    }

    void DrawSandWaves()
    {
        glDisable(GL_LIGHTING);
        glBegin(GL_TRIANGLES);
        for (int row = 0; row < 4; ++row)
        {
            const float z = -17.5f + row * 4.1f;
            for (int i = 0; i < 18; ++i)
            {
                const float x0 = WorldLayout::WorldLeft + i * 3.15f;
                const float x1 = x0 + 1.7f;
                const float h = 0.055f + ((i + row) % 3) * 0.035f;
                // Skip sand waves overlapping the Pineapple House floor
                const float dx = (x0 + 1.45f) - TownLayout::PineappleX;
                const float dz = (z + 0.58f) - TownLayout::PineappleZ;
                const float clearRadius = TownLayout::PineappleInnerR + 1.60f;
                if (dx * dx + dz * dz < clearRadius * clearRadius)
                    continue;
                glColor3f(0.92f - row * 0.018f, 0.80f - row * 0.014f,
                    0.50f - row * 0.012f);
                glNormal3f(0.0f, 1.0f, 0.15f);
                glVertex3f(x0, FloorY + 0.018f, z);
                glVertex3f(x1, FloorY + h, z + 0.60f);
                glVertex3f(x0 + 2.8f, FloorY + 0.018f, z + 1.15f);
            }
        }
        glEnd();
        glEnable(GL_LIGHTING);
    }

    void DrawNeighborhoodBubbles(float timeSeconds)
    {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (int i = 0; i < 18; ++i)
        {
            const float x = -54.0f + (i * 7.31f);
            const float z = -16.5f + (i % 7) * 2.15f;
            const float rise = fmodf(timeSeconds * (0.18f + (i % 4) * 0.025f) + i * 0.37f, 4.0f);
            glPushMatrix();
            glTranslatef(x, FloorY + 0.35f + rise, z);
            DrawEllipsoid(0.035f + (i % 3) * 0.012f,
                0.035f + (i % 3) * 0.012f,
                0.035f + (i % 3) * 0.012f, 6, 8,
                0.62f, 0.86f, 0.98f);
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glPopAttrib();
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

        glLineWidth(1.2f);
        glColor3f(0.62f, 0.52f, 0.32f);
        glBegin(GL_LINES);
        for (float x = WorldLayout::WorldLeft + 2.0f; x < -2.0f; x += 2.25f)
        {
            glVertex3f(x, FloorY + 0.016f, TownLayout::StreetZ - 1.12f);
            glVertex3f(x + 0.55f, FloorY + 0.016f, TownLayout::StreetZ + 1.12f);
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    void DrawSteppingStone(float x, float z, float yawDegrees, float scale)
    {
        glPushMatrix();
        glTranslatef(x, FloorY + 0.03f, z);
        glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
        glScalef(scale, 1.0f, scale * 0.62f);
        DrawCylinder(0.28f, 0.05f, 12, 0.62f, 0.58f, 0.50f);
        glTranslatef(0.0f, 0.052f, 0.0f);
        DrawDisk(0.07f, 8, 0.42f, 0.62f, 0.28f);
        glPopMatrix();
    }

    void DrawShipWheel(float radius)
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.78f, 0.80f, 0.84f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 28; ++i)
        {
            const float angle = 2.0f * Pi * i / 28.0f;
            glVertex3f(cosf(angle) * radius, sinf(angle) * radius, 0.0f);
        }
        glEnd();
        glBegin(GL_LINES);
        for (int i = 0; i < 8; ++i)
        {
            const float angle = 2.0f * Pi * i / 8.0f;
            glVertex3f(cosf(angle) * radius * 0.22f, sinf(angle) * radius * 0.22f, 0.0f);
            glVertex3f(cosf(angle) * radius, sinf(angle) * radius, 0.0f);
        }
        glEnd();
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 16; ++i)
        {
            const float angle = 2.0f * Pi * i / 16.0f;
            glVertex3f(cosf(angle) * radius * 0.22f, sinf(angle) * radius * 0.22f, 0.0f);
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }




    void SetEmission(float red, float green, float blue)
    {
        const GLfloat glow[] = { red, green, blue, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glow);
    }

    void ResetEmission()
    {
        const GLfloat none[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
    }

    void DrawTranslucentDisk(float radius, int slices,
        float red, float green, float blue, float alpha)
    {
        glColor4f(red, green, blue, alpha);
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        for (int i = 0; i <= slices; ++i)
        {
            const float angle = 2.0f * Pi * i / slices;
            glVertex3f(cosf(angle) * radius, 0.0f, sinf(angle) * radius);
        }
        glEnd();
    }

    void DrawPorthole(float x, float y, float z, float yawDegrees, bool glowing = false)
    {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        DrawCylinder(0.32f, 0.06f, 18, 0.62f, 0.66f, 0.70f);
        glTranslatef(0.0f, 0.065f, 0.0f);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        if (glowing)
            SetEmission(0.45f, 0.78f, 0.95f);
        DrawTranslucentDisk(0.24f, 18, 0.55f, 0.82f, 0.96f, glowing ? 0.82f : 0.55f);
        if (glowing)
            ResetEmission();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        glPopMatrix();
        glPopAttrib();
    }

    bool InPineappleOuterDoorCut(float x, float y, float z)
    {
        return z > 0.5f && fabsf(x) <= 0.88f && y <= 2.02f;
    }

    bool InPineappleInnerDoorCut(float x, float y, float z)
    {
        return z > 0.5f && fabsf(x) <= 0.82f && y <= 1.96f;
    }

    void PineappleShellPoint(float lat, float lon, float scaleOut,
        float& x, float& y, float& z)
    {
        const float ring = cosf(lat);
        x = ring * cosf(lon) * TownLayout::PineappleRadiusXZ * scaleOut;
        y = TownLayout::PineappleCenterY + sinf(lat) * TownLayout::PineappleRadiusY;
        z = ring * sinf(lon) * TownLayout::PineappleRadiusXZ * scaleOut;
    }

    void DrawPineappleShell()
    {
        const float minLat = asinf(-TownLayout::PineappleCenterY / TownLayout::PineappleRadiusY);
        const float maxLat = Pi * 0.5f;
        const int stacks = 28;
        const int slices = 56;

        glColor3f(0.98f, 0.55f, 0.10f);
        for (int stack = 0; stack < stacks; ++stack)
        {
            const float lat0 = minLat + (maxLat - minLat) * stack / stacks;
            const float lat1 = minLat + (maxLat - minLat) * (stack + 1) / stacks;

            glBegin(GL_QUADS);
            for (int slice = 0; slice < slices; ++slice)
            {
                const float lon0 = 2.0f * Pi * slice / slices;
                const float lon1 = 2.0f * Pi * (slice + 1) / slices;

                float x00, y00, z00, x01, y01, z01;
                float x10, y10, z10, x11, y11, z11;
                PineappleShellPoint(lat0, lon0, 1.0f, x00, y00, z00);
                PineappleShellPoint(lat0, lon1, 1.0f, x01, y01, z01);
                PineappleShellPoint(lat1, lon0, 1.0f, x10, y10, z10);
                PineappleShellPoint(lat1, lon1, 1.0f, x11, y11, z11);

                const float mx = (x00 + x01 + x10 + x11) * 0.25f;
                const float my = (y00 + y01 + y10 + y11) * 0.25f;
                const float mz = (z00 + z01 + z10 + z11) * 0.25f;
                if (InPineappleOuterDoorCut(mx, my, mz))
                    continue;

                const float midLat = (lat0 + lat1) * 0.5f;
                const float midLon = (lon0 + lon1) * 0.5f;
                glNormal3f(
                    cosf(midLat) * cosf(midLon) / TownLayout::PineappleRadiusXZ,
                    sinf(midLat) / TownLayout::PineappleRadiusY,
                    cosf(midLat) * sinf(midLon) / TownLayout::PineappleRadiusXZ
                );
                glVertex3f(x00, y00, z00);
                glVertex3f(x10, y10, z10);
                glVertex3f(x11, y11, z11);
                glVertex3f(x01, y01, z01);
            }
            glEnd();
        }
    }

    void DrawPineappleInnerWall()
    {
        const float radius = TownLayout::PineappleInnerR;
        const float height = TownLayout::PineappleWallHeight;
        const int slices = 48;
        const int stacks = 14;

        glColor3f(0.98f, 0.91f, 0.66f);
        for (int stack = 0; stack < stacks; ++stack)
        {
            const float y0 = height * stack / stacks;
            const float y1 = height * (stack + 1) / stacks;
            glBegin(GL_QUADS);
            for (int slice = 0; slice < slices; ++slice)
            {
                const float a0 = 2.0f * Pi * slice / slices;
                const float a1 = 2.0f * Pi * (slice + 1) / slices;
                const float x0 = cosf(a0) * radius;
                const float z0 = sinf(a0) * radius;
                const float x1 = cosf(a1) * radius;
                const float z1 = sinf(a1) * radius;

                if (InPineappleInnerDoorCut((x0 + x1) * 0.5f, (y0 + y1) * 0.5f, (z0 + z1) * 0.5f))
                    continue;

                const float midA = (a0 + a1) * 0.5f;
                glNormal3f(-cosf(midA), 0.0f, -sinf(midA));
                glVertex3f(x0, y0, z0);
                glVertex3f(x0, y1, z0);
                glVertex3f(x1, y1, z1);
                glVertex3f(x1, y0, z1);
            }
            glEnd();
        }
    }

    void DrawPineappleCeiling()
    {
        const float radius = TownLayout::PineappleInnerR;
        const float domeHeight = 0.55f;
        const float baseY = TownLayout::PineappleWallHeight;
        const int stacks = 10;
        const int slices = 36;

        glColor3f(0.99f, 0.94f, 0.74f);
        for (int stack = 0; stack < stacks; ++stack)
        {
            const float lat0 = (Pi * 0.5f) * stack / stacks;
            const float lat1 = (Pi * 0.5f) * (stack + 1) / stacks;
            const float y0 = baseY + sinf(lat0) * domeHeight;
            const float y1 = baseY + sinf(lat1) * domeHeight;
            const float r0 = cosf(lat0) * radius;
            const float r1 = cosf(lat1) * radius;

            glBegin(GL_QUADS);
            for (int slice = 0; slice < slices; ++slice)
            {
                const float lon0 = 2.0f * Pi * slice / slices;
                const float lon1 = 2.0f * Pi * (slice + 1) / slices;
                const float midLat = (lat0 + lat1) * 0.5f;
                const float midLon = (lon0 + lon1) * 0.5f;
                glNormal3f(
                    -cosf(midLat) * cosf(midLon) / radius,
                    -sinf(midLat) / domeHeight,
                    -cosf(midLat) * sinf(midLon) / radius
                );
                glVertex3f(cosf(lon0) * r0, y0, sinf(lon0) * r0);
                glVertex3f(cosf(lon1) * r0, y0, sinf(lon1) * r0);
                glVertex3f(cosf(lon1) * r1, y1, sinf(lon1) * r1);
                glVertex3f(cosf(lon0) * r1, y1, sinf(lon0) * r1);
            }
            glEnd();
        }
    }

    void DrawPineappleDiamonds()
    {
        glDisable(GL_LIGHTING);
        glColor3f(0.72f, 0.28f, 0.06f);
        glLineWidth(2.2f);

        const int around = 14;
        const int steps = 20;
        const float minLat = asinf(-TownLayout::PineappleCenterY / TownLayout::PineappleRadiusY);
        const float maxLat = 1.25f;

        glBegin(GL_LINES);
        for (int family = 0; family < 2; ++family)
        {
            const float dir = family == 0 ? 1.0f : -1.0f;
            for (int i = 0; i < around; ++i)
            {
                for (int step = 0; step < steps; ++step)
                {
                    const float t0 = static_cast<float>(step) / steps;
                    const float t1 = static_cast<float>(step + 1) / steps;
                    const float lat0 = minLat + t0 * (maxLat - minLat);
                    const float lat1 = minLat + t1 * (maxLat - minLat);
                    const float lon0 = i * 2.0f * Pi / around + dir * t0 * Pi;
                    const float lon1 = i * 2.0f * Pi / around + dir * t1 * Pi;

                    float x0, y0, z0, x1, y1, z1;
                    PineappleShellPoint(lat0, lon0, 1.015f, x0, y0, z0);
                    PineappleShellPoint(lat1, lon1, 1.015f, x1, y1, z1);

                    // Keep doorway frame clean from diagonal lines
                    const bool skip0 = (z0 > 0.5f && fabsf(x0) <= 1.06f && y0 <= 2.18f);
                    const bool skip1 = (z1 > 0.5f && fabsf(x1) <= 1.06f && y1 <= 2.18f);
                    if (skip0 || skip1)
                        continue;

                    glVertex3f(x0, y0, z0);
                    glVertex3f(x1, y1, z1);
                }
            }
        }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    void DrawDoorTunnel()
    {
        // Solid metal frame connecting inner wall (z=1.96) to outer shell (z=3.26)
        DrawBlock(-1.06f, 0.0f, 1.96f, -0.74f, 2.02f, 3.26f, 0.45f, 0.52f, 0.60f);
        DrawBlock(0.74f, 0.0f, 1.96f, 1.06f, 2.02f, 3.26f, 0.45f, 0.52f, 0.60f);
        DrawBlock(-1.06f, 1.86f, 1.96f, 1.06f, 2.16f, 3.26f, 0.45f, 0.52f, 0.60f);
        // Doorway threshold floor plate
        DrawBlock(-0.74f, 0.0f, 1.96f, 0.74f, 0.04f, 3.30f, 0.72f, 0.56f, 0.34f);
    }

    void DrawArchedDoor(float halfWidth, float height, float depth,
        float red, float green, float blue)
    {
        DrawBlock(-halfWidth, 0.0f, 0.0f, halfWidth, height * 0.72f, depth, red, green, blue);
        glPushMatrix();
        glTranslatef(0.0f, height * 0.72f, depth * 0.5f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glScalef(1.0f, 1.0f, 0.55f);
        DrawCylinder(halfWidth, depth, 16, red, green, blue);
        glPopMatrix();
    }

    void DrawPineappleLeaves()
    {
        glPushMatrix();
        glTranslatef(0.0f, TownLayout::PineappleCenterY + TownLayout::PineappleRadiusY - 0.35f, 0.0f);
        for (int ring = 0; ring < 2; ++ring)
        {
            const int count = ring == 0 ? 12 : 8;
            for (int i = 0; i < count; ++i)
            {
                glPushMatrix();
                glRotatef(i * (360.0f / count) + ring * 14.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(28.0f + ring * 16.0f, 1.0f, 0.0f, 0.0f);
                glScalef(0.22f, 1.0f, 0.08f);
                DrawCone(0.70f, 1.85f + (i % 3) * 0.28f - ring * 0.25f, 7,
                    0.18f, 0.62f + (i % 2) * 0.08f, 0.12f);
                glPopMatrix();
            }
        }
        DrawCone(0.16f, 1.55f, 8, 0.22f, 0.70f, 0.14f);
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
        SetEmission(0.28f, 0.72f, 0.90f);
        glColor3f(0.45f, 0.86f, 0.98f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-0.24f, 0.20f, 0.165f);
        glVertex3f(0.24f, 0.20f, 0.165f);
        glVertex3f(0.24f, 0.54f, 0.165f);
        glVertex3f(-0.24f, 0.54f, 0.165f);
        glEnd();
        ResetEmission();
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
        // Wooden floor and raised red center rug
        glPushMatrix();
        glTranslatef(0.0f, 0.03f, 0.0f);
        DrawDisk(TownLayout::PineappleInnerR - 0.01f, 36, 0.86f, 0.70f, 0.40f);
        DrawCylinder(0.76f, 0.025f, 24, 0.82f, 0.28f, 0.20f);
        glPopMatrix();

        DrawPineappleInnerWall();
        DrawPineappleCeiling();

        // Living room couch (left wall, facing TV)
        glPushMatrix();
        glTranslatef(-1.52f, 0.03f, 0.10f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawCouch();
        glPopMatrix();

        // Television (right wall, facing couch)
        glPushMatrix();
        glTranslatef(1.62f, 0.03f, 0.10f);
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        DrawTelevision();
        glPopMatrix();

        // Coffee table between couch and room center
        glPushMatrix();
        glTranslatef(-0.60f, 0.03f, 0.10f);
        DrawBlock(-0.26f, 0.24f, -0.30f, 0.26f, 0.30f, 0.30f, 0.55f, 0.32f, 0.16f);
        DrawCylinder(0.05f, 0.24f, 8, 0.42f, 0.24f, 0.12f);
        glPopMatrix();

        // Bookshelf (back-left wall)
        DrawBlock(-1.68f, 0.03f, -1.34f, -1.26f, 1.15f, -0.68f, 0.42f, 0.26f, 0.14f);
        DrawBlock(-1.26f, 0.76f, -1.24f, -1.22f, 1.02f, -0.98f, 0.82f, 0.22f, 0.18f);
        DrawBlock(-1.26f, 0.76f, -0.94f, -1.22f, 1.02f, -0.74f, 0.22f, 0.42f, 0.78f);
        DrawBlock(-1.26f, 0.40f, -1.24f, -1.22f, 0.66f, -0.92f, 0.92f, 0.78f, 0.22f);

        // Kitchen counter, stove, toaster, and fridge (back wall)
        DrawBlock(-1.22f, 0.03f, -1.78f, 1.22f, 0.65f, -1.34f, 0.92f, 0.92f, 0.86f);
        DrawBlock(-1.22f, 0.65f, -1.78f, 1.22f, 0.73f, -1.34f, 0.64f, 0.66f, 0.70f);
        DrawBlock(-1.18f, 0.73f, -1.74f, -0.68f, 0.80f, -1.38f, 0.25f, 0.25f, 0.28f);
        DrawBlock(0.05f, 0.73f, -1.72f, 0.45f, 0.96f, -1.40f, 0.76f, 0.20f, 0.18f);
        DrawBlock(0.82f, 0.03f, -1.34f, 1.32f, 1.24f, -0.86f, 0.82f, 0.88f, 0.92f);
        DrawBlock(0.88f, 0.62f, -0.86f, 0.92f, 0.96f, -0.82f, 0.55f, 0.58f, 0.62f);

        // Gary the snail and food bowl (front-right, clear of doorway)
        glPushMatrix();
        glTranslatef(1.18f, 0.03f, 1.12f);
        DrawSnailShell();
        glTranslatef(0.28f, 0.0f, 0.06f);
        DrawCylinder(0.12f, 0.06f, 12, 0.85f, 0.22f, 0.18f);
        glPopMatrix();

        // Glowing interior portholes matching the exterior windows
        DrawPorthole(-1.90f, 1.28f, 1.18f, 122.0f, true);
        DrawPorthole(1.90f, 1.28f, 1.18f, -122.0f, true);

        // Overhead glowing ceiling lamp
        glPushMatrix();
        glTranslatef(0.0f, 2.68f, 0.0f);
        DrawCylinder(0.035f, 0.67f, 8, 0.35f, 0.28f, 0.16f);
        DrawCylinder(0.26f, 0.05f, 14, 0.88f, 0.72f, 0.22f);
        glTranslatef(0.0f, -0.06f, 0.0f);
        SetEmission(1.0f, 0.92f, 0.52f);
        DrawEllipsoid(0.20f, 0.13f, 0.20f, 8, 12, 1.0f, 0.96f, 0.65f);
        ResetEmission();
        glPopMatrix();
    }

    void DrawPineappleHouse()
    {
        glPushMatrix();
        glTranslatef(TownLayout::PineappleX, FloorY, TownLayout::PineappleZ);

        DrawPineappleShell();
        DrawPineappleDiamonds();
        DrawPineappleLeaves();
        DrawDoorTunnel();
        DrawPineappleInterior();

        // Swinging metallic front door hinged at the left edge of the tunnel
        const float pineappleOpen = Doors::Pineapple();
        glPushMatrix();
        glTranslatef(-0.74f, 0.03f, 3.16f);
        glRotatef(-pineappleOpen * 98.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.74f, 0.0f, 0.0f);
        DrawArchedDoor(0.74f, 2.02f, 0.10f, 0.55f, 0.62f, 0.70f);
        glTranslatef(0.0f, 0.90f, 0.14f);
        DrawShipWheel(0.28f);
        for (int i = 0; i < 10; ++i)
        {
            const float angle = 2.0f * Pi * i / 10.0f;
            glPushMatrix();
            glTranslatef(cosf(angle) * 0.58f, 0.14f + sinf(angle) * 0.60f, -0.02f);
            DrawEllipsoid(0.035f, 0.035f, 0.025f, 6, 8, 0.78f, 0.80f, 0.84f);
            glPopMatrix();
        }
        glPopMatrix();

        // Exterior portholes (two matching ground-floor windows + one upper bedroom window)
        DrawPorthole(-2.66f, 1.28f, 1.66f, -58.0f);
        DrawPorthole(2.66f, 1.28f, 1.66f, 58.0f);
        DrawPorthole(-1.64f, 3.25f, 2.63f, -32.0f);

        // Chimney pipe on the upper right slope
        glPushMatrix();
        glTranslatef(2.85f, 3.45f, -0.35f);
        glRotatef(-35.0f, 0.0f, 0.0f, 1.0f);
        DrawCylinder(0.14f, 0.65f, 10, 0.42f, 0.55f, 0.72f);
        glTranslatef(0.0f, 0.65f, 0.0f);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        DrawCylinder(0.14f, 0.38f, 10, 0.42f, 0.55f, 0.72f);
        glPopMatrix();

        // Front yard stepping stones and flowers
        for (int i = 0; i < 7; ++i)
            DrawSteppingStone(0.0f, 3.45f + i * 0.40f, 8.0f * ((i % 3) - 1), 1.0f);
        DrawFlower(-1.65f, 3.35f, 0.55f, 0.35f, 0.85f);
        DrawFlower(1.65f, 3.30f, 0.95f, 0.82f, 0.22f);
        DrawFlower(-1.25f, 3.60f, 0.35f, 0.72f, 0.42f);

        glPopMatrix();
    }

    void DrawRockHouse()
    {
        const float open = Doors::Rock();
        glPushMatrix();
        glTranslatef(TownLayout::RockX, FloorY, TownLayout::RockZ);

        glPushMatrix();
        glTranslatef(0.0f, 0.02f, 0.0f);
        glScalef(1.15f, 0.18f, 1.05f);
        DrawEllipsoid(2.15f, 0.55f, 2.05f, 8, 18, 0.86f, 0.78f, 0.58f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.08f, 0.0f);
        glScalef(1.0f, 0.42f, 0.96f);
        DrawEllipsoid(2.05f, 0.72f, 1.95f, 10, 20, 0.58f, 0.26f, 0.20f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.10f, 0.0f);
        DrawDisk(1.62f, 22, 0.78f, 0.62f, 0.42f);
        glPopMatrix();

        DrawBlock(-0.82f, 0.10f, -1.12f, 0.12f, 0.38f, -0.38f, 0.42f, 0.28f, 0.55f);
        DrawBlock(-0.78f, 0.38f, -1.08f, 0.08f, 0.50f, -0.42f, 0.86f, 0.82f, 0.70f);
        glPushMatrix();
        glTranslatef(0.72f, 0.10f, -0.55f);
        DrawCylinder(0.16f, 0.42f, 10, 0.55f, 0.34f, 0.18f);
        glTranslatef(0.0f, 0.48f, 0.0f);
        DrawEllipsoid(0.16f, 0.10f, 0.16f, 8, 10, 0.98f, 0.88f, 0.42f);
        glPopMatrix();

        const float lift = open * 1.15f;
        const float hinge = open * 78.0f;
        glPushMatrix();
        glTranslatef(0.0f, lift, 0.0f);
        glTranslatef(0.0f, 0.42f, -1.55f);
        glRotatef(-hinge, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.42f, 1.55f);
        glTranslatef(0.0f, 1.15f, 0.0f);
        glScalef(1.05f, 0.92f, 1.00f);
        DrawEllipsoid(2.20f, 1.55f, 2.10f, 18, 24, 0.62f, 0.28f, 0.22f);
        glPushMatrix();
        glScalef(0.92f, 0.78f, 0.92f);
        DrawEllipsoid(2.20f, 1.55f, 2.10f, 12, 18, 0.48f, 0.22f, 0.18f, false,
            0.7f, -1.0f, 0.8f, true);
        glPopMatrix();
        glPopMatrix();

        glPopMatrix();
    }

    bool InSquidDoorCut(float x, float y, float z, float radius)
    {
        return z > radius * 0.52f && fabsf(x) <= 0.54f && y <= 1.42f;
    }

    bool InSquidWindowCut(float x, float y, float z)
    {
        if (z < 1.10f)
            return false;
        const float left = (x + 0.62f) * (x + 0.62f) + (y - 2.35f) * (y - 2.35f);
        const float right = (x - 0.62f) * (x - 0.62f) + (y - 2.35f) * (y - 2.35f);
        return left < 0.30f * 0.30f || right < 0.30f * 0.30f;
    }

    void DrawSquidWall(float radius, float height, int slices, int stacks,
        float red, float green, float blue, bool invert, bool cutOpenings)
    {
        const float sign = invert ? -1.0f : 1.0f;
        glColor3f(red, green, blue);
        for (int stack = 0; stack < stacks; ++stack)
        {
            const float y0 = height * stack / stacks;
            const float y1 = height * (stack + 1) / stacks;
            glBegin(GL_QUADS);
            for (int slice = 0; slice < slices; ++slice)
            {
                const float a0 = 2.0f * Pi * slice / slices;
                const float a1 = 2.0f * Pi * (slice + 1) / slices;
                const float x0 = cosf(a0) * radius;
                const float z0 = sinf(a0) * radius;
                const float x1 = cosf(a1) * radius;
                const float z1 = sinf(a1) * radius;
                const float mx = (x0 + x1) * 0.5f;
                const float mz = (z0 + z1) * 0.5f;
                const float my = (y0 + y1) * 0.5f;
                if (cutOpenings &&
                    (InSquidDoorCut(mx, my, mz, radius) || InSquidWindowCut(mx, my, mz)))
                    continue;

                glNormal3f(sign * cosf((a0 + a1) * 0.5f), 0.0f,
                    sign * sinf((a0 + a1) * 0.5f));
                if (!invert)
                {
                    glVertex3f(x0, y0, z0);
                    glVertex3f(x1, y0, z1);
                    glVertex3f(x1, y1, z1);
                    glVertex3f(x0, y1, z0);
                }
                else
                {
                    glVertex3f(x0, y0, z0);
                    glVertex3f(x0, y1, z0);
                    glVertex3f(x1, y1, z1);
                    glVertex3f(x1, y0, z1);
                }
            }
            glEnd();
        }
    }

    void DrawSquidEye(float x)
    {
        glPushMatrix();
        glTranslatef(x, 2.35f, 1.62f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        DrawCylinder(0.38f, 0.08f, 18, 0.78f, 0.88f, 0.92f);
        glTranslatef(0.0f, 0.085f, 0.0f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.45f, 0.72f, 0.88f, 0.28f);
        DrawDisk(0.26f, 16, 0.45f, 0.72f, 0.88f);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glPopMatrix();
    }

    void DrawSquidStairs()
    {
        const int steps = 16;
        for (int i = 0; i < steps; ++i)
        {
            const float t = static_cast<float>(i) / (steps - 1);
            const float angle = 0.95f + t * (2.0f * Pi - 1.90f);
            const float y = t * TownLayout::SquidUpperCamY;
            glPushMatrix();
            glTranslatef(sinf(angle) * 0.92f, y, cosf(angle) * 0.92f);
            glRotatef(angle * 180.0f / Pi, 0.0f, 1.0f, 0.0f);
            DrawBlock(-0.28f, 0.0f, -0.16f, 0.28f, 0.08f, 0.16f, 0.46f, 0.32f, 0.18f);
            glPopMatrix();
        }

        DrawBlock(-1.18f, TownLayout::SquidUpperCamY, -0.08f,
            1.18f, TownLayout::SquidUpperCamY + 0.08f, 1.28f,
            0.50f, 0.36f, 0.20f);
    }

    void DrawSquidwardHouse()
    {
        const float open = Doors::Squid();
        glPushMatrix();
        glTranslatef(TownLayout::SquidX, FloorY, TownLayout::SquidZ);

        DrawSquidWall(1.72f, 4.15f, 32, 18, 0.16f, 0.40f, 0.44f, false, true);
        DrawSquidWall(1.56f, 4.12f, 28, 16, 0.22f, 0.48f, 0.50f, true, true);

        glPushMatrix();
        glTranslatef(0.0f, 0.02f, 0.0f);
        DrawDisk(1.52f, 24, 0.42f, 0.34f, 0.24f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 4.15f, 0.0f);
        glScalef(1.0f, 0.42f, 1.0f);
        DrawEllipsoid(1.72f, 1.72f, 1.72f, 10, 24, 0.14f, 0.36f, 0.40f);
        glPopMatrix();

        for (int i = 0; i < 28; ++i)
        {
            const float angle = i * 0.9f;
            const float y = 0.45f + (i % 9) * 0.40f;
            const float x = cosf(angle) * 1.70f;
            const float z = sinf(angle) * 1.70f;
            if (InSquidDoorCut(x, y, z, 1.70f) || InSquidWindowCut(x, y, z))
                continue;
            glPushMatrix();
            glTranslatef(x, y, z);
            DrawEllipsoid(0.10f, 0.08f, 0.06f, 5, 6,
                0.10f + (i % 3) * 0.03f, 0.28f, 0.32f);
            glPopMatrix();
        }

        DrawBlock(-1.55f, 2.55f, 1.35f, 1.55f, 2.95f, 1.85f, 0.18f, 0.46f, 0.50f);
        DrawBlock(-2.15f, 1.85f, -0.28f, -1.62f, 3.15f, 0.28f, 0.15f, 0.38f, 0.42f);
        DrawBlock(1.62f, 1.85f, -0.28f, 2.15f, 3.15f, 0.28f, 0.15f, 0.38f, 0.42f);

        DrawSquidEye(-0.62f);
        DrawSquidEye(0.62f);

        glPushMatrix();
        glTranslatef(0.0f, 2.55f, 1.55f);
        glRotatef(12.0f, 1.0f, 0.0f, 0.0f);
        DrawBlock(-0.22f, -1.15f, 0.0f, 0.22f, 0.15f, 0.55f, 0.20f, 0.48f, 0.52f);
        glPopMatrix();

        DrawSquidStairs();

        glPushMatrix();
        glTranslatef(-0.48f, 0.0f, 1.58f);
        glRotatef(-open * 96.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.48f, 0.0f, 0.0f);
        DrawArchedDoor(0.48f, 1.35f, 0.12f, 0.55f, 0.36f, 0.16f);
        glTranslatef(0.22f, 0.55f, 0.14f);
        DrawEllipsoid(0.045f, 0.045f, 0.03f, 6, 8, 0.82f, 0.70f, 0.22f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 2.55f, 0.0f);
        DrawCylinder(0.035f, 0.42f, 8, 0.28f, 0.24f, 0.16f);
        glTranslatef(0.0f, -0.06f, 0.0f);
        DrawEllipsoid(0.18f, 0.08f, 0.18f, 8, 10, 0.98f, 0.90f, 0.48f);
        glPopMatrix();

        glPopMatrix();

        glPushMatrix();
        glTranslatef(TownLayout::SquidX, FloorY, TownLayout::SquidZ);
        for (int i = 0; i < 6; ++i)
            DrawSteppingStone(-1.55f + i * 0.08f, 2.15f + i * 0.48f, 78.0f, 1.15f);
        glPopMatrix();
    }
}

void Neighborhood::Draw(float timeSeconds) const
{
    (void)timeSeconds;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_LINE_BIT | GL_POLYGON_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    SetLighting(0.36f, 18.0f);

    const GLfloat pineLight[] = {
         TownLayout::PineappleX, FloorY + 2.55f, TownLayout::PineappleZ, 1.0f
    };
    const GLfloat pineDiffuse[] = { 1.0f, 0.92f, 0.72f, 1.0f };

    const GLfloat pineAmbient[] = { 0.42f, 0.36f, 0.25f, 1.0f };

    const GLfloat squidLight[] = {
        TownLayout::SquidX, FloorY + 2.55f, TownLayout::SquidZ, 1.0f
    };
    const GLfloat rockLight[] = {
        TownLayout::RockX, FloorY + 1.15f, TownLayout::RockZ, 1.0f
    };
    const GLfloat warmDiffuse[] = { 0.92f, 0.84f, 0.58f, 1.0f };
    const GLfloat warmAmbient[] = { 0.34f, 0.30f, 0.22f, 1.0f };
   
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_POSITION, pineLight);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, pineDiffuse);
    glLightfv(GL_LIGHT1, GL_AMBIENT, pineAmbient);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.03f);

    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_POSITION, squidLight);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, warmDiffuse);
    glLightfv(GL_LIGHT2, GL_AMBIENT, warmAmbient);
    if (Doors::Rock() > 0.35f)
    {
        glEnable(GL_LIGHT3);
        glLightfv(GL_LIGHT3, GL_POSITION, rockLight);
        glLightfv(GL_LIGHT3, GL_DIFFUSE, warmDiffuse);
        glLightfv(GL_LIGHT3, GL_AMBIENT, warmAmbient);
    }

    DrawSandWaves();
    DrawNeighborhoodBubbles(timeSeconds);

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

    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHT2);
    glDisable(GL_LIGHT3);
    glPopAttrib();
}
