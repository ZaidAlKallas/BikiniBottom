#include "Seaport.h"
#include "WorldLayout.h"
#include "SceneDraw.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    constexpr float Pi = 3.14159265f;
    constexpr float HarborLeft = OldLayout::SeaportLeft + 0.35f;
    constexpr float HarborRight = OldLayout::SeaportRight - 0.35f;
    constexpr float HarborFront = WorldLayout::FrontZ - 1.65f;
    constexpr float HarborBack = WorldLayout::BackZ + 0.35f;
    GLuint harborTexture = 0;

    void EnsureHarborTexture()
    {
        if (harborTexture != 0)
            return;

        unsigned char pixels[16 * 16 * 3];
        for (int y = 0; y < 16; y++)
        {
            for (int x = 0; x < 16; x++)
            {
                const int index = (y * 16 + x) * 3;
                const bool ripple = ((x * 2 + y) % 11) < 2;
                pixels[index] = ripple ? 65 : 12;
                pixels[index + 1] = ripple ? 165 : 77;
                pixels[index + 2] = ripple ? 205 : 140;
            }
        }

        glGenTextures(1, &harborTexture);
        glBindTexture(GL_TEXTURE_2D, harborTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 16, 16, 0, GL_RGB,
            GL_UNSIGNED_BYTE, pixels);
    }

    float Clamp(float value, float minimum, float maximum)
    {
        if (value < minimum) return minimum;
        if (value > maximum) return maximum;
        return value;
    }

    void DrawBlock(float x0, float y0, float z0, float x1, float y1, float z1,
        float red, float green, float blue)
    {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glColor3f(red, green, blue);
        glTexCoord2f(0, 0); glVertex3f(x0, y1, z0);
        glTexCoord2f(1, 0); glVertex3f(x1, y1, z0);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z1);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1);
        glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0);
        glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
        glEnd();
    }

    void DrawDockSection(float x0, float x1, float z0, float z1)
    {
        DrawBlock(x0, -0.42f, z0, x1, -0.18f, z1, 1.0f, 1.0f, 1.0f);
        for (float z = z0 + 0.25f; z < z1; z += 0.75f)
            DrawBlock(x0, -0.17f, z, x1, -0.12f, z + 0.08f,
                0.55f, 0.35f, 0.18f);
    }

    void DrawDocks(GLuint dockTexture)
    {
        glBindTexture(GL_TEXTURE_2D, dockTexture);
        glEnable(GL_TEXTURE_2D);
        DrawDockSection(36.0f, 39.0f, -14.0f, 1.1f);
        DrawDockSection(46.0f, 49.0f, -14.0f, 1.1f);
        DrawDockSection(36.0f, 49.0f, -4.1f, -3.0f);
        DrawDockSection(32.78f, 36.5f, 0.7f, 1.52f);

        glDisable(GL_TEXTURE_2D);
        const float postColumns[] = { 36.12f, 38.72f, 46.12f, 48.72f };
        for (float z = -13.7f; z <= 0.85f; z += 2.05f)
        {
            for (float x : postColumns)
            {
                DrawBlock(x, -0.65f, z, x + 0.16f, 0.42f, z + 0.16f,
                    0.48f, 0.30f, 0.15f);
            }
        }
        DrawBlock(36.12f, 0.34f, -13.7f, 36.28f, 0.46f, 1.02f,
            0.57f, 0.39f, 0.21f);
        DrawBlock(38.72f, 0.34f, -13.7f, 38.88f, 0.46f, 1.02f,
            0.57f, 0.39f, 0.21f);
        DrawBlock(46.12f, 0.34f, -13.7f, 46.28f, 0.46f, 1.02f,
            0.57f, 0.39f, 0.21f);
        DrawBlock(48.72f, 0.34f, -13.7f, 48.88f, 0.46f, 1.02f,
            0.57f, 0.39f, 0.21f);

        glEnable(GL_TEXTURE_2D);
        DrawDockSection(AccessLayout::PortDockOldX0, AccessLayout::PortDockOldX1,
            AccessLayout::PortDockOldZ0, AccessLayout::PortDockOldZ1);
        glDisable(GL_TEXTURE_2D);
    }

    void DrawGateAccess()
    {
        const float postXs[] = {
            AccessLayout::PortDockOldX0 + 0.08f,
            AccessLayout::PortDockOldX1 - 0.24f
        };
        const float postZs[] = {
            AccessLayout::PortDockOldZ0 + 0.08f,
            AccessLayout::PortDockOldZ1 - 0.24f
        };
        for (float x : postXs)
        {
            for (float z : postZs)
            {
                DrawBlock(x, -2.00f, z, x + 0.16f, -0.42f, z + 0.16f,
                    0.48f, 0.30f, 0.15f);
            }
        }

        const float rise = (AccessLayout::DockTop - AccessLayout::FloorTop) /
            static_cast<float>(AccessLayout::PortStepCount);
        for (int i = 0; i < AccessLayout::PortStepCount; ++i)
        {
            const float x0 = AccessLayout::PortStairOuterOldX +
                AccessLayout::PortStepRun * static_cast<float>(i);
            const float x1 = x0 + AccessLayout::PortStepRun;
            const float yTop = AccessLayout::FloorTop + rise * static_cast<float>(i + 1);
            DrawBlock(x0, AccessLayout::FloorTop, AccessLayout::StairZ0,
                x1, yTop, AccessLayout::StairZ1,
                0.62f, 0.42f, 0.22f);
            DrawBlock(x0, yTop, AccessLayout::StairZ0 - 0.08f,
                x1, yTop + 0.42f, AccessLayout::StairZ0,
                0.57f, 0.39f, 0.21f);
            DrawBlock(x0, yTop, AccessLayout::StairZ1,
                x1, yTop + 0.42f, AccessLayout::StairZ1 + 0.08f,
                0.57f, 0.39f, 0.21f);
        }
    }

    void DrawHarborWater(float timeSeconds)
    {
        EnsureHarborTexture();
        glDisable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, harborTexture);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        constexpr int stepsX = 24;
        constexpr int stepsZ = 20;
        const float stepX = (HarborRight - HarborLeft) / stepsX;
        const float stepZ = (HarborFront - HarborBack) / stepsZ;
        for (int ix = 0; ix < stepsX; ix++)
        {
            const float x0 = HarborLeft + ix * stepX;
            const float x1 = x0 + stepX;
            glBegin(GL_QUAD_STRIP);
            for (int iz = 0; iz <= stepsZ; iz++)
            {
                const float z = HarborBack + iz * stepZ;
                const float wave0 = -0.72f
                    + 0.025f * sinf(x0 * 0.45f + timeSeconds * 1.4f)
                    + 0.018f * cosf(z * 0.6f - timeSeconds);
                const float wave1 = -0.72f
                    + 0.025f * sinf(x1 * 0.45f + timeSeconds * 1.4f)
                    + 0.018f * cosf(z * 0.6f - timeSeconds);
                const float v = z * 0.32f;
                glColor4f(0.9f, 0.97f, 1.0f, 0.68f);
                glTexCoord2f(x0 * 0.32f + timeSeconds * 0.02f, v);
                glVertex3f(x0, wave0, z);
                glTexCoord2f(x1 * 0.32f + timeSeconds * 0.02f, v);
                glVertex3f(x1, wave1, z);
            }
            glEnd();
        }

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glDisable(GL_TEXTURE_2D);
    }

    void DrawHull()
    {
        glDisable(GL_TEXTURE_2D);
        glBegin(GL_QUADS);

        glColor3f(0.08f, 0.20f, 0.34f);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-0.42f, -0.30f, -0.8f);
        glVertex3f(0.42f, -0.30f, -0.8f);
        glVertex3f(0.32f, -0.30f, 0.55f);
        glVertex3f(-0.32f, -0.30f, 0.55f);

        glColor3f(0.92f, 0.94f, 0.96f);
        glNormal3f(0.0f, 0.5f, -0.8f);
        glVertex3f(-0.72f, 0.0f, -1.15f);
        glVertex3f(0.72f, 0.0f, -1.15f);
        glVertex3f(0.42f, -0.30f, -0.8f);
        glVertex3f(-0.42f, -0.30f, -0.8f);

        glColor3f(0.78f, 0.10f, 0.12f);
        glNormal3f(1.0f, 0.3f, 0.0f);
        glVertex3f(0.72f, 0.0f, -1.15f);
        glVertex3f(0.62f, 0.0f, 0.50f);
        glVertex3f(0.32f, -0.30f, 0.55f);
        glVertex3f(0.42f, -0.30f, -0.8f);

        glColor3f(0.78f, 0.10f, 0.12f);
        glNormal3f(-1.0f, 0.3f, 0.0f);
        glVertex3f(-0.62f, 0.0f, 0.50f);
        glVertex3f(-0.72f, 0.0f, -1.15f);
        glVertex3f(-0.42f, -0.30f, -0.8f);
        glVertex3f(-0.32f, -0.30f, 0.55f);

        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.88f, 0.12f, 0.13f);
        glNormal3f(0.0f, 0.4f, 1.0f);
        glVertex3f(-0.62f, 0.0f, 0.50f);
        glVertex3f(0.62f, 0.0f, 0.50f);
        glVertex3f(0.0f, 0.0f, 1.5f);
        glEnd();
    }

    void DrawBoatCabin(int type)
    {
        if (type == 2)
        {
            DrawBlock(-0.30f, 0.12f, -0.15f, 0.30f, 0.52f, 0.35f,
                0.96f, 0.57f, 0.08f);
            return;
        }

        const float height = type == 0 ? 0.78f : 0.48f;
        DrawBlock(-0.43f, 0.02f, -0.42f, 0.43f, height, 0.44f,
            type == 0 ? 0.93f : 0.12f,
            type == 0 ? 0.93f : 0.56f,
            type == 0 ? 0.88f : 0.72f);

        glDisable(GL_LIGHTING);
        glColor3f(0.10f, 0.70f, 0.88f);
        glBegin(GL_QUADS);
        glVertex3f(-0.34f, 0.22f, 0.452f);
        glVertex3f(0.34f, 0.22f, 0.452f);
        glVertex3f(0.30f, height - 0.10f, 0.452f);
        glVertex3f(-0.30f, height - 0.10f, 0.452f);
        glEnd();
    }

    void DrawPropeller(float timeSeconds)
    {
        glPushMatrix();
        glTranslatef(0.0f, -0.18f, -0.84f);
        glRotatef(timeSeconds * 500.0f, 0.0f, 0.0f, 1.0f);
        glColor3f(0.72f, 0.76f, 0.80f);
        glBegin(GL_TRIANGLES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.35f, 0.07f, 0.0f);
        glVertex3f(0.28f, -0.07f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(-0.35f, -0.07f, 0.0f);
        glVertex3f(-0.28f, 0.07f, 0.0f);
        glEnd();
        glPopMatrix();
    }

    void DrawCraft(float x, float z, float yaw, float bob,
        float timeSeconds, int type)
    {
        glPushMatrix();
        glTranslatef(x, -0.62f + bob, z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        if (type == 2)
            glScalef(0.68f, 0.72f, 0.68f);

        DrawHull();
        DrawBoatCabin(type);
        DrawPropeller(timeSeconds);
        glPopMatrix();
    }

    void DrawAnimatedCrafts(float timeSeconds)
    {
        const float phases[] = { 0.0f, 2.1f, 4.0f };
        const float speeds[] = { 0.18f, 0.14f, 0.32f };
        const float radiiX[] = { 2.0f, 2.4f, 1.7f };
        const float radiiZ[] = { 3.0f, 3.3f, 2.0f };
        const float centersX[] = { 42.5f, 42.5f, 42.5f };
        const float centersZ[] = { -10.0f, -10.0f, -9.0f };

        for (int i = 0; i < 3; i++)
        {
            const float phase = timeSeconds * speeds[i] + phases[i];
            const float x = Clamp(centersX[i] + radiiX[i] * sinf(phase),
                40.0f, 45.0f);
            const float z = Clamp(centersZ[i] + radiiZ[i] * cosf(phase),
                -13.5f, -6.6f);
            const float dx = radiiX[i] * speeds[i] * cosf(phase);
            const float dz = -radiiZ[i] * speeds[i] * sinf(phase);
            const float yaw = atan2f(dx, dz) * 180.0f / Pi;
            const float bob = 0.045f * sinf(timeSeconds * 2.8f + phases[i]);

            glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT);
            glDisable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);
            glEnable(GL_LIGHT0);
            glEnable(GL_NORMALIZE);
            DrawCraft(x, z, yaw, bob, timeSeconds, i);
            glPopAttrib();
        }
    }
}

void Seaport::Draw(float timeSeconds, unsigned int dockTexture) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(WorldLayout::SeaportCenterX, WorldLayout::FloorY, WorldLayout::CenterZ);
    glScalef(WorldLayout::ObjectScale, WorldLayout::ObjectScale, WorldLayout::ObjectScale);
    glTranslatef(-OldLayout::SeaportCenterX, -WorldLayout::FloorY, -WorldLayout::CenterZ);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    const GLfloat lightAmbient[] = { 0.32f, 0.32f, 0.35f, 1.0f };
    const GLfloat materialSpecular[] = { 0.68f, 0.70f, 0.72f, 1.0f };
    const GLfloat lightPosition[] = { -0.4f, 0.9f, 0.5f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, materialSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 36.0f);

    glEnable(GL_LIGHTING);
    DrawBlock(OldLayout::SeaportLeft, -2.25f, WorldLayout::BackZ,
        OldLayout::SeaportRight, -2.0f, WorldLayout::FrontZ,
        0.12f, 0.22f, 0.19f);
    DrawHarborWater(timeSeconds);
    DrawDocks(dockTexture);
    DrawGateAccess();
    DrawAnimatedCrafts(timeSeconds);

    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
    SceneDraw::SetLighting(0.32f, 16.0f);
    SceneDraw::DrawZoneFence(
        WorldLayout::SeaportLeft + WorldLayout::FenceInset,
        WorldLayout::SeaportRight - WorldLayout::FenceInset,
        WorldLayout::BackZ + WorldLayout::FenceInset,
        WorldLayout::FrontZ - WorldLayout::FenceInset,
        WorldLayout::CenterZ,
        WorldLayout::FenceGateHalf,
        WorldLayout::VisibleFloorY);
    glPopAttrib();
}
