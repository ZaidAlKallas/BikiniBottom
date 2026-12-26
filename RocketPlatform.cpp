#include "RocketPlatform.h"
#include "WorldLayout.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    GLuint platformTexture = 0;

    void EnsurePlatformTexture()
    {
        if (platformTexture != 0)
            return;

        unsigned char pixels[8 * 8 * 3];
        for (int y = 0; y < 8; y++)
        {
            for (int x = 0; x < 8; x++)
            {
                int index = (y * 8 + x) * 3;
                const unsigned char shade = ((x + y) % 4 == 0) ? 105 : 155;
                pixels[index] = static_cast<unsigned char>(shade * 0.82f);
                pixels[index + 1] = static_cast<unsigned char>(shade * 0.92f);
                pixels[index + 2] = shade;
            }
        }

        glGenTextures(1, &platformTexture);
        glBindTexture(GL_TEXTURE_2D, platformTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 8, 8, 0, GL_RGB,
            GL_UNSIGNED_BYTE, pixels);
    }

    void SetMetalMaterial()
    {
        const GLfloat ambient[] = { 0.35f, 0.38f, 0.42f, 1.0f };
        const GLfloat diffuse[] = { 0.78f, 0.82f, 0.88f, 1.0f };
        const GLfloat specular[] = { 0.75f, 0.78f, 0.82f, 1.0f };
        const GLfloat lightPosition[] = { -0.4f, 0.9f, 0.5f, 0.0f };
        const GLfloat lightAmbient[] = { 0.30f, 0.30f, 0.34f, 1.0f };

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 48.0f);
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
        glColor3f(red * 0.45f, green * 0.45f, blue * 0.45f);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y0, z0);
        glTexCoord2f(0, 1); glVertex3f(x0, y0, z0);

        glNormal3f(0.0f, 0.0f, 1.0f);
        glColor3f(red * 0.7f, green * 0.7f, blue * 0.7f);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z1);

        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z0);

        glNormal3f(-1.0f, 0.0f, 0.0f);
        glColor3f(red * 0.58f, green * 0.58f, blue * 0.58f);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z0);

        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z1);

        glEnd();
    }

    void DrawRing(float centerX, float y, float centerZ, float radius,
        float red, float green, float blue)
    {
        glColor3f(red, green, blue);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 48; i++)
        {
            float angle = 2.0f * 3.14159265f * i / 48.0f;
            glVertex3f(centerX + cosf(angle) * radius, y, centerZ + sinf(angle) * radius);
        }
        glEnd();
    }
}

void RocketPlatform::Draw(float launchElapsed) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_POLYGON_BIT);
    SetMetalMaterial();
    EnsurePlatformTexture();
    glBindTexture(GL_TEXTURE_2D, platformTexture);
    glEnable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(RocketSite::CenterX, 0.0f, RocketSite::CenterZ);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glColor3f(0.22f, 0.25f, 0.28f);
    glBegin(GL_QUADS);
    glVertex3f(-WorldLayout::RightSectionHalfX, WorldLayout::VisibleFloorY, -WorldLayout::SectionHalfZ);
    glVertex3f(WorldLayout::RightSectionHalfX, WorldLayout::VisibleFloorY, -WorldLayout::SectionHalfZ);
    glVertex3f(WorldLayout::RightSectionHalfX, WorldLayout::VisibleFloorY, WorldLayout::SectionHalfZ);
    glVertex3f(-WorldLayout::RightSectionHalfX, WorldLayout::VisibleFloorY, WorldLayout::SectionHalfZ);
    glEnd();
    glColor3f(0.95f, 0.72f, 0.12f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-WorldLayout::RightSectionHalfX, -0.99f, -WorldLayout::SectionHalfZ);
    glVertex3f(WorldLayout::RightSectionHalfX, -0.99f, -WorldLayout::SectionHalfZ);
    glVertex3f(WorldLayout::RightSectionHalfX, -0.99f, WorldLayout::SectionHalfZ);
    glVertex3f(-WorldLayout::RightSectionHalfX, -0.99f, WorldLayout::SectionHalfZ);
    glEnd();
    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_NORMALIZE);

    glPushMatrix();
    glTranslatef(0.0f, WorldLayout::FloorY, 0.0f);
    glScalef(WorldLayout::ObjectScale, WorldLayout::ObjectScale, WorldLayout::ObjectScale);
    glTranslatef(0.0f, -WorldLayout::FloorY, 0.0f);

    const float left = -2.5f;
    const float right = 2.5f;
    const float nearZ = 2.5f;
    const float farZ = -2.5f;

    DrawBlock(left, -0.92f, farZ, right, RocketSite::DeckY, nearZ,
        0.36f, 0.43f, 0.52f);

    // Four support legs hold the deck above the ground.
    DrawBlock(-2.25f, -1.85f, -2.25f, -1.95f, -0.90f, -1.95f, 0.30f, 0.34f, 0.40f);
    DrawBlock(1.95f, -1.85f, -2.25f, 2.25f, -0.90f, -1.95f, 0.30f, 0.34f, 0.40f);
    DrawBlock(-2.25f, -1.85f, 1.95f, -1.95f, -0.90f, 2.25f, 0.30f, 0.34f, 0.40f);
    DrawBlock(1.95f, -1.85f, 1.95f, 2.25f, -0.90f, 2.25f, 0.30f, 0.34f, 0.40f);

    // A tall gantry and crossbeams frame the vertical launch rail.
    DrawBlock(-1.45f, RocketSite::DeckY, -2.15f, -1.15f, 3.4f, -1.85f, 0.28f, 0.37f, 0.46f);
    DrawBlock(1.15f, RocketSite::DeckY, -2.15f, 1.45f, 3.4f, -1.85f, 0.28f, 0.37f, 0.46f);
    const float crossbeamHeights[] = { 0.0f, 1.0f, 2.0f, 3.0f };
    for (float y : crossbeamHeights)
    {
        DrawBlock(-1.45f, y, -2.17f, 1.45f, y + 0.16f, -1.83f,
            0.72f, 0.78f, 0.82f);
    }

    const float clampOpening = launchElapsed > 0.0f
        ? fminf(1.0f, launchElapsed * 2.0f)
        : 0.0f;
    const float clampOffset = 0.48f + clampOpening * 0.42f;
    DrawBlock(-clampOffset - 0.10f, RocketSite::DeckY, -0.18f,
        -clampOffset + 0.10f, RocketSite::DeckY + 0.50f, 0.18f,
        0.95f, 0.58f, 0.08f);
    DrawBlock(clampOffset - 0.10f, RocketSite::DeckY, -0.18f,
        clampOffset + 0.10f, RocketSite::DeckY + 0.50f, 0.18f,
        0.95f, 0.58f, 0.08f);

    // Yellow-and-black warning markings along the front edge.
    for (int i = 0; i < 10; i++)
    {
        float x0 = left + i * 0.5f;
        float color = (i % 2 == 0) ? 0.95f : 0.08f;
        DrawBlock(x0, RocketSite::DeckY, nearZ - 0.22f, x0 + 0.5f,
            RocketSite::DeckY + 0.035f, nearZ - 0.04f, color, color * 0.82f, 0.05f);
    }

    // The circular pad and its hand-drawn guidance markings.
    glColor3f(0.12f, 0.22f, 0.30f);
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, RocketSite::DeckY + 0.012f, 0.0f);
    for (int i = 0; i <= 48; i++)
    {
        float angle = 2.0f * 3.14159265f * i / 48.0f;
        glVertex3f(cosf(angle) * 1.75f,
            RocketSite::DeckY + 0.012f, sinf(angle) * 1.75f);
    }
    glEnd();

    glDisable(GL_LIGHTING);
    glLineWidth(3.0f);
    DrawRing(0.0f, RocketSite::DeckY + 0.025f,
        0.0f, 1.78f, 1.0f, 0.72f, 0.08f);
    DrawRing(0.0f, RocketSite::DeckY + 0.025f,
        0.0f, 1.30f, 0.10f, 0.85f, 0.95f);
    DrawRing(0.0f, RocketSite::DeckY + 0.025f,
        0.0f, 0.55f, 1.0f, 0.72f, 0.08f);
    glLineWidth(1.0f);
    glPopMatrix();
    glPopMatrix();
    glPopAttrib();
}
