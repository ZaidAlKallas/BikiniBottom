#include "Rocket.h"
#include "RocketPlatform.h"
#include "WorldLayout.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    constexpr int SegmentCount = 32;
    constexpr float RocketRadius = 0.24f;
    constexpr float BodyBottom = 0.05f;
    constexpr float BodyTop = 1.35f;

    void SetRocketLighting()
    {
        const GLfloat ambient[] = { 0.30f, 0.31f, 0.34f, 1.0f };
        const GLfloat specular[] = { 0.95f, 0.95f, 0.95f, 1.0f };
        const GLfloat lightPosition[] = { -0.4f, 0.9f, 0.5f, 0.0f };
        const GLfloat lightAmbient[] = { 0.32f, 0.32f, 0.36f, 1.0f };

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 72.0f);
    }

    void DrawFin(float angle)
    {
        const float radialX = cosf(angle);
        const float radialZ = sinf(angle);
        const float tangentX = -radialZ * 0.06f;
        const float tangentZ = radialX * 0.06f;

        const float rootX = radialX * 0.20f;
        const float rootZ = radialZ * 0.20f;
        const float tipX = radialX * 0.58f;
        const float tipZ = radialZ * 0.58f;

        glBegin(GL_TRIANGLES);
        glColor3f(0.78f, 0.12f, 0.10f);
        glNormal3f(radialX, 0.0f, radialZ);
        glVertex3f(rootX - tangentX, 0.50f, rootZ - tangentZ);
        glVertex3f(rootX + tangentX, 0.50f, rootZ + tangentZ);
        glVertex3f(rootX + tangentX, 0.05f, rootZ + tangentZ);

        glVertex3f(rootX - tangentX, 0.50f, rootZ - tangentZ);
        glVertex3f(rootX + tangentX, 0.05f, rootZ + tangentZ);
        glVertex3f(tipX, 0.05f, tipZ);

        glVertex3f(rootX - tangentX, 0.50f, rootZ - tangentZ);
        glVertex3f(tipX, 0.05f, tipZ);
        glVertex3f(rootX - tangentX, 0.05f, rootZ - tangentZ);
        glEnd();
    }

    void DrawFlame(float height, float radius, float red, float green, float blue)
    {
        glColor3f(red, green, blue);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, -height, 0.0f);
        for (int i = 0; i <= SegmentCount; i++)
        {
            float angle = 2.0f * 3.14159265f * i / SegmentCount;
            glVertex3f(cosf(angle) * radius, 0.02f, sinf(angle) * radius);
        }
        glEnd();
    }

    void DrawRocketBody(bool launched, float elapsed)
    {
        if (launched)
        {
            float pulse = 0.5f + 0.5f * sinf(elapsed * 24.0f);
            glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
            glDisable(GL_LIGHTING);
            DrawFlame(0.45f + pulse * 0.25f, 0.18f, 1.0f, 0.22f, 0.02f);
            DrawFlame(0.28f + pulse * 0.14f, 0.10f, 1.0f, 0.78f, 0.10f);
            glPopAttrib();
        }

        glBegin(GL_QUAD_STRIP);
        glColor3f(0.82f, 0.86f, 0.90f);
        for (int i = 0; i <= SegmentCount; i++)
        {
            float angle = 2.0f * 3.14159265f * i / SegmentCount;
            float x = cosf(angle) * RocketRadius;
            float z = sinf(angle) * RocketRadius;
            glNormal3f(cosf(angle), 0.0f, sinf(angle));
            glVertex3f(x, BodyBottom, z);
            glVertex3f(x, BodyTop, z);
        }
        glEnd();

        glColor3f(0.78f, 0.12f, 0.10f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 2.05f, 0.0f);
        for (int i = 0; i <= SegmentCount; i++)
        {
            float angle = 2.0f * 3.14159265f * i / SegmentCount;
            glNormal3f(cosf(angle) * 0.86f, 0.5f, sinf(angle) * 0.86f);
            glVertex3f(cosf(angle) * RocketRadius, BodyTop,
                sinf(angle) * RocketRadius);
        }
        glEnd();

        glColor3f(0.95f, 0.72f, 0.08f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= SegmentCount; i++)
        {
            float angle = 2.0f * 3.14159265f * i / SegmentCount;
            float x = cosf(angle) * (RocketRadius + 0.01f);
            float z = sinf(angle) * (RocketRadius + 0.01f);
            glNormal3f(cosf(angle), 0.0f, sinf(angle));
            glVertex3f(x, 1.15f, z);
            glVertex3f(x, 1.23f, z);
        }
        glEnd();

        for (int i = 0; i < 3; i++)
            DrawFin(i * 2.0f * 3.14159265f / 3.0f);

        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.10f, 0.78f, 0.95f, 0.48f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.88f, RocketRadius + 0.012f);
        for (int i = 0; i <= SegmentCount; i++)
        {
            float angle = 2.0f * 3.14159265f * i / SegmentCount;
            glVertex3f(cosf(angle) * 0.085f, 0.88f + sinf(angle) * 0.085f,
                RocketRadius + 0.012f);
        }
        glEnd();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glPopAttrib();
    }
}

bool Rocket::Launch()
{
    if (launched_)
        return false;

    launchStartMs_ = GetTickCount64();
    launched_ = true;
    return true;
}

float Rocket::ElapsedSeconds() const
{
    if (!launched_)
        return 0.0f;

    return static_cast<float>(GetTickCount64() - launchStartMs_) / 1000.0f;
}

void Rocket::Draw() const
{
    const float elapsed = ElapsedSeconds();
    const float horizontalSway = launched_ ? 0.8f * sinf(elapsed * 2.2f) : 0.0f;
    const float altitude = launched_ ? elapsed * 1.2f : 0.0f;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_POLYGON_BIT);
    glDisable(GL_TEXTURE_2D);
    SetRocketLighting();
    glEnable(GL_NORMALIZE);
    glPushMatrix();
    glTranslatef(RocketSite::CenterX, WorldLayout::FloorY, RocketSite::CenterZ);
    glScalef(WorldLayout::ObjectScale, WorldLayout::ObjectScale, WorldLayout::ObjectScale);
    glTranslatef(horizontalSway, RocketSite::DeckY + 0.04f + altitude - WorldLayout::FloorY, 0.0f);
    DrawRocketBody(launched_, elapsed);
    glPopMatrix();
    glPopAttrib();
}
