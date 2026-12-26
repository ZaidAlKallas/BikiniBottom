#include "WaterPark.h"
#include "WorldLayout.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    constexpr float Pi = 3.14159265f;
    constexpr float WaterLeft = OldLayout::WaterParkLeft + 0.35f;
    constexpr float WaterRight = OldLayout::WaterParkRight - 0.35f;
    constexpr float WaterNear = WorldLayout::FrontZ - 1.65f;
    constexpr float WaterFar = WorldLayout::BackZ + 0.35f;
    constexpr float WaterY = -0.72f;
    constexpr int WaterStepsX = 48;
    constexpr int WaterStepsZ = 28;

    struct Point3
    {
        float x;
        float y;
        float z;
    };

    GLuint waterTexture = 0;

    void EnsureWaterTexture()
    {
        if (waterTexture != 0)
            return;

        unsigned char pixels[16 * 16 * 3];
        for (int y = 0; y < 16; y++)
        {
            for (int x = 0; x < 16; x++)
            {
                const int index = (y * 16 + x) * 3;
                const bool ripple = ((x + y * 2) % 9) < 2;
                pixels[index] = ripple ? 75 : 20;
                pixels[index + 1] = ripple ? 190 : 105;
                pixels[index + 2] = ripple ? 225 : 175;
            }
        }

        glGenTextures(1, &waterTexture);
        glBindTexture(GL_TEXTURE_2D, waterTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 16, 16, 0, GL_RGB,
            GL_UNSIGNED_BYTE, pixels);
    }

    void DrawBlock(float x0, float y0, float z0, float x1, float y1, float z1,
        float red, float green, float blue)
    {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glColor3f(red, green, blue);
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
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

    void DrawSphere(float x, float y, float z, float sx, float sy, float sz,
        float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        glColor3f(red, green, blue);

        for (int stack = 0; stack < 10; stack++)
        {
            const float lat0 = -Pi * 0.5f + Pi * stack / 10.0f;
            const float lat1 = -Pi * 0.5f + Pi * (stack + 1) / 10.0f;
            glBegin(GL_QUAD_STRIP);
            for (int slice = 0; slice <= 16; slice++)
            {
                const float lon = 2.0f * Pi * slice / 16.0f;
                const float nx = cosf(lat0) * cosf(lon);
                const float nz = cosf(lat0) * sinf(lon);
                glNormal3f(nx, sinf(lat0), nz);
                glVertex3f(nx, sinf(lat0), nz);

                const float nx1 = cosf(lat1) * cosf(lon);
                const float nz1 = cosf(lat1) * sinf(lon);
                glNormal3f(nx1, sinf(lat1), nz1);
                glVertex3f(nx1, sinf(lat1), nz1);
            }
            glEnd();
        }
        glPopMatrix();
    }

    void DrawCoralStem(float height, float bottomRadius, float topRadius,
        float red, float green, float blue)
    {
        glColor3f(red, green, blue);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 12; i++)
        {
            const float angle = 2.0f * Pi * i / 12.0f;
            const float x = cosf(angle);
            const float z = sinf(angle);
            glNormal3f(x, 0.15f, z);
            glVertex3f(x * bottomRadius, 0.0f, z * bottomRadius);
            glVertex3f(x * topRadius, height, z * topRadius);
        }
        glEnd();
    }

    void DrawCoralCluster(float x, float z, float scale,
        float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(x, -1.88f, z);
        glScalef(scale, scale, scale);

        DrawSphere(0.0f, 0.0f, 0.0f, 0.72f, 0.24f, 0.58f,
            0.34f, 0.31f, 0.25f);
        DrawCoralStem(0.85f, 0.18f, 0.11f, red, green, blue);

        glPushMatrix();
        glTranslatef(0.0f, 0.38f, 0.0f);
        glRotatef(-38.0f, 0.0f, 0.0f, 1.0f);
        DrawCoralStem(0.60f, 0.13f, 0.07f, red, green, blue);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.52f, 0.0f);
        glRotatef(42.0f, 0.0f, 0.0f, 1.0f);
        DrawCoralStem(0.54f, 0.12f, 0.06f, red, green, blue);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.68f, 0.0f);
        glRotatef(32.0f, 0.0f, 1.0f, 0.0f);
        DrawCoralStem(0.42f, 0.10f, 0.04f,
            green, red * 0.7f, blue);
        glPopMatrix();
        glPopMatrix();
    }

    float WaveHeight(float x, float z, float timeSeconds)
    {
        return WaterY
            + 0.035f * sinf(x * 0.55f + timeSeconds * 1.7f)
            + 0.025f * cosf(z * 0.7f - timeSeconds * 1.25f);
    }

    void DrawWater(float timeSeconds)
    {
        EnsureWaterTexture();
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, waterTexture);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        const float stepX = (WaterRight - WaterLeft) / WaterStepsX;
        const float stepZ = (WaterNear - WaterFar) / WaterStepsZ;
        for (int ix = 0; ix < WaterStepsX; ix++)
        {
            const float x0 = WaterLeft + ix * stepX;
            const float x1 = x0 + stepX;
            glBegin(GL_QUAD_STRIP);
            for (int iz = 0; iz <= WaterStepsZ; iz++)
            {
                const float z = WaterFar + iz * stepZ;
                const float u0 = x0 * 0.34f + timeSeconds * 0.025f;
                const float u1 = x1 * 0.34f + timeSeconds * 0.025f;
                const float v = z * 0.34f;
                glColor4f(0.82f, 0.96f, 1.0f, 0.68f);
                glTexCoord2f(u0, v);
                glVertex3f(x0, WaveHeight(x0, z, timeSeconds), z);
                glTexCoord2f(u1, v);
                glVertex3f(x1, WaveHeight(x1, z, timeSeconds), z);
            }
            glEnd();
        }

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glDisable(GL_TEXTURE_2D);
    }

    Point3 SlidePoint(float t)
    {
        return {
            14.0f + 5.0f * t,
            3.6f - 3.85f * t + 0.2f * sinf(t * 2.0f * Pi),
            0.0f - 5.2f * t + 1.15f * sinf(t * 2.0f * Pi)
        };
    }

    Point3 Normalize(Point3 value)
    {
        const float length = sqrtf(value.x * value.x +
            value.y * value.y + value.z * value.z);
        if (length < 0.0001f)
            return { 0.0f, 1.0f, 0.0f };
        return { value.x / length, value.y / length, value.z / length };
    }

    void DrawSlide()
    {
        constexpr int pathSteps = 36;
        constexpr int ringSteps = 12;
        constexpr float radius = 0.32f;

        glDisable(GL_TEXTURE_2D);
        glColor3f(0.92f, 0.16f, 0.12f);
        for (int path = 0; path < pathSteps; path++)
        {
            const float t0 = static_cast<float>(path) / pathSteps;
            const float t1 = static_cast<float>(path + 1) / pathSteps;
            const Point3 p0 = SlidePoint(t0);
            const Point3 p1 = SlidePoint(t1);
            const Point3 tangent = Normalize({
                p1.x - p0.x, p1.y - p0.y, p1.z - p0.z
            });
            const Point3 side = Normalize({ -tangent.z, 0.0f, tangent.x });
            const Point3 up = Normalize({
                side.y * tangent.z - side.z * tangent.y,
                side.z * tangent.x - side.x * tangent.z,
                side.x * tangent.y - side.y * tangent.x
            });

            glBegin(GL_QUAD_STRIP);
            for (int ring = 0; ring <= ringSteps; ring++)
            {
                const float angle = 2.0f * Pi * ring / ringSteps;
                const float cs = cosf(angle);
                const float sn = sinf(angle);
                const Point3 normal = Normalize({
                    side.x * cs + up.x * sn,
                    side.y * cs + up.y * sn,
                    side.z * cs + up.z * sn
                });
                for (int end = 0; end < 2; end++)
                {
                    const Point3 p = end == 0 ? p0 : p1;
                    glNormal3f(normal.x, normal.y, normal.z);
                    glVertex3f(p.x + normal.x * radius,
                        p.y + normal.y * radius, p.z + normal.z * radius);
                }
            }
            glEnd();
        }

        const float supportPositions[] = { 0.16f, 0.38f, 0.62f, 0.84f };
        for (float t : supportPositions)
        {
            const Point3 p = SlidePoint(t);
            DrawBlock(p.x - 0.08f, -0.68f, p.z - 0.08f,
                p.x + 0.08f, p.y, p.z + 0.08f,
                0.76f, 0.78f, 0.80f);
        }
    }

    void DrawWaterWheel(float timeSeconds)
    {
        const float centerY = 1.25f;
        DrawBlock(25.65f, -0.65f, -1.15f, 25.88f, centerY, -0.92f,
            0.55f, 0.35f, 0.16f);
        DrawBlock(27.12f, -0.65f, -1.15f, 27.35f, centerY, -0.92f,
            0.55f, 0.35f, 0.16f);

        glPushMatrix();
        glTranslatef(26.5f, centerY, -0.98f);
        glRotatef(timeSeconds * 38.0f, 0.0f, 0.0f, 1.0f);
        glDisable(GL_LIGHTING);
        glColor3f(0.98f, 0.66f, 0.12f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 32; i++)
        {
            const float a = 2.0f * Pi * i / 32.0f;
            glVertex3f(cosf(a), sinf(a), 0.0f);
        }
        glEnd();

        glBegin(GL_LINES);
        for (int i = 0; i < 8; i++)
        {
            const float a = 2.0f * Pi * i / 8.0f;
            glVertex3f(0.0f, 0.0f, 0.0f);
            glVertex3f(cosf(a), sinf(a), 0.0f);
        }
        glEnd();
        glPopMatrix();
    }

    void DrawFloatingPlatform(float x, float z, float timeSeconds, float phase)
    {
        const float bob = 0.05f * sinf(timeSeconds * 2.0f + phase);
        glPushMatrix();
        glTranslatef(x, WaterY + bob, z);
        glRotatef(5.0f * sinf(timeSeconds + phase), 0.0f, 1.0f, 0.0f);
        DrawBlock(-0.7f, 0.0f, -0.7f, 0.7f, 0.14f, 0.7f,
            0.96f, 0.56f, 0.14f);
        DrawBlock(-0.58f, 0.14f, -0.58f, -0.42f, 0.22f, 0.58f,
            0.96f, 0.92f, 0.78f);
        DrawBlock(0.42f, 0.14f, -0.58f, 0.58f, 0.22f, 0.58f,
            0.96f, 0.92f, 0.78f);
        glPopMatrix();
    }

    void DrawPromenade()
    {
        DrawBlock(OldLayout::WaterParkLeft, -0.72f, -8.45f, 14.0f, -0.52f, -7.55f,
            0.48f, 0.31f, 0.16f);
        DrawBlock(13.5f, -0.72f, -8.5f, 14.4f, -0.52f, 1.25f,
            0.48f, 0.31f, 0.16f);
        DrawBlock(OldLayout::WaterParkLeft, -0.72f, 0.7f,
            OldLayout::WaterParkRight, -0.52f, 1.8f,
            0.48f, 0.31f, 0.16f);
        for (int i = 0; i <= 20; i += 2)
        {
            const float x = OldLayout::WaterParkLeft + static_cast<float>(i);
            DrawBlock(x, -0.35f, 0.72f, x + 0.12f, 0.12f, 0.84f,
                0.68f, 0.48f, 0.25f);
            DrawBlock(x, -0.35f, 1.66f, x + 0.12f, 0.12f, 1.78f,
                0.68f, 0.48f, 0.25f);
        }
    }
}

void WaterPark::Draw(float timeSeconds) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT | GL_LINE_BIT);
    glPushMatrix();
    glTranslatef(WorldLayout::WaterParkCenterX, WorldLayout::FloorY, WorldLayout::CenterZ);
    glScalef(WorldLayout::ObjectScale, WorldLayout::ObjectScale, WorldLayout::ObjectScale);
    glTranslatef(-OldLayout::WaterParkCenterX, -WorldLayout::FloorY, -WorldLayout::CenterZ);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    const GLfloat lightPosition[] = { -0.4f, 0.9f, 0.5f, 0.0f };
    const GLfloat lightAmbient[] = { 0.35f, 0.35f, 0.38f, 1.0f };
    const GLfloat materialSpecular[] = { 0.24f, 0.30f, 0.34f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, materialSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 28.0f);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.15f, 0.72f, 0.78f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(OldLayout::WaterParkLeft + 0.12f, -0.99f, WorldLayout::BackZ + 0.12f);
    glVertex3f(OldLayout::WaterParkRight - 0.12f, -0.99f, WorldLayout::BackZ + 0.12f);
    glVertex3f(OldLayout::WaterParkRight - 0.12f, -0.99f, WorldLayout::FrontZ - 0.12f);
    glVertex3f(OldLayout::WaterParkLeft + 0.12f, -0.99f, WorldLayout::FrontZ - 0.12f);
    glEnd();
    glLineWidth(1.0f);

    glEnable(GL_LIGHTING);
    DrawPromenade();
    DrawBlock(OldLayout::WaterParkLeft, -2.25f, WorldLayout::BackZ,
        OldLayout::WaterParkRight, -2.0f, WorldLayout::FrontZ,
        0.12f, 0.25f, 0.22f);

    DrawCoralCluster(15.0f, -5.0f, 0.85f, 0.92f, 0.24f, 0.38f);
    DrawCoralCluster(18.5f, -13.0f, 1.0f, 0.95f, 0.48f, 0.12f);
    DrawCoralCluster(22.0f, -7.0f, 0.9f, 0.45f, 0.30f, 0.94f);
    DrawCoralCluster(26.0f, -14.0f, 1.0f, 0.18f, 0.78f, 0.52f);
    DrawCoralCluster(30.0f, -9.0f, 0.82f, 0.94f, 0.32f, 0.62f);

    DrawSlide();
    DrawWaterWheel(timeSeconds);
    DrawFloatingPlatform(18.5f, -5.5f, timeSeconds, 0.0f);
    DrawFloatingPlatform(25.0f, -12.0f, timeSeconds, 1.7f);
    DrawWater(timeSeconds);

    glPopMatrix();
    glPopAttrib();
}
