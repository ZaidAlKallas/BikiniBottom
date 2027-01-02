#pragma once

#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>

namespace SceneDraw
{
    inline constexpr float Pi = 3.14159265f;

    inline void SetLighting(float ambient = 0.34f, float shininess = 22.0f)
    {
        const GLfloat lightPosition[] = { -0.35f, 0.92f, 0.42f, 0.0f };
        const GLfloat lightAmbient[] = { ambient, ambient, ambient + 0.03f, 1.0f };
        const GLfloat specular[] = { 0.22f, 0.22f, 0.24f, 1.0f };

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_COLOR_MATERIAL);
        glEnable(GL_NORMALIZE);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    }

    inline void DrawBlock(float x0, float y0, float z0, float x1, float y1, float z1,
        float red, float green, float blue)
    {
        glBegin(GL_QUADS);
        glColor3f(red, green, blue);

        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);

        glNormal3f(0.0f, -1.0f, 0.0f);
        glColor3f(red * 0.55f, green * 0.55f, blue * 0.55f);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);

        glColor3f(red * 0.82f, green * 0.82f, blue * 0.82f);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);

        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);

        glColor3f(red * 0.70f, green * 0.70f, blue * 0.70f);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1);
        glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);

        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0);
        glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
        glEnd();
    }

    inline void DrawDisk(float radius, int slices, float red, float green, float blue)
    {
        glColor3f(red, green, blue);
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

    inline void DrawCylinder(float radius, float height, int slices,
        float red, float green, float blue, bool caps = true)
    {
        glColor3f(red, green, blue);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= slices; ++i)
        {
            const float angle = 2.0f * Pi * i / slices;
            const float x = cosf(angle);
            const float z = sinf(angle);
            glNormal3f(x, 0.0f, z);
            glVertex3f(x * radius, 0.0f, z * radius);
            glVertex3f(x * radius, height, z * radius);
        }
        glEnd();

        if (!caps)
            return;

        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.0f, height, 0.0f);
        for (int i = 0; i <= slices; ++i)
        {
            const float angle = 2.0f * Pi * i / slices;
            glVertex3f(cosf(angle) * radius, height, sinf(angle) * radius);
        }
        glEnd();

        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        for (int i = slices; i >= 0; --i)
        {
            const float angle = 2.0f * Pi * i / slices;
            glVertex3f(cosf(angle) * radius, 0.0f, sinf(angle) * radius);
        }
        glEnd();
    }

    inline void DrawCone(float radius, float height, int slices,
        float red, float green, float blue)
    {
        glColor3f(red, green, blue);
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < slices; ++i)
        {
            const float a0 = 2.0f * Pi * i / slices;
            const float a1 = 2.0f * Pi * (i + 1) / slices;
            const float x0 = cosf(a0);
            const float z0 = sinf(a0);
            const float x1 = cosf(a1);
            const float z1 = sinf(a1);
            glNormal3f(x0, radius / height, z0);
            glVertex3f(0.0f, height, 0.0f);
            glVertex3f(x0 * radius, 0.0f, z0 * radius);
            glVertex3f(x1 * radius, 0.0f, z1 * radius);
        }
        glEnd();
    }

    inline bool InDoorOpening(float x, float y, float z,
        float doorHalf, float doorMinY, float doorMaxY)
    {
        return z > 0.15f && fabsf(x) <= doorHalf && y >= doorMinY && y <= doorMaxY;
    }

    inline void DrawEllipsoid(float radiusX, float radiusY, float radiusZ,
        int stacks, int slices, float red, float green, float blue,
        bool cutDoor = false, float doorHalf = 0.7f,
        float doorMinY = -1.0f, float doorMaxY = 0.8f, bool invert = false)
    {
        glColor3f(red, green, blue);
        for (int stack = 0; stack < stacks; ++stack)
        {
            const float lat0 = -Pi * 0.5f + Pi * stack / stacks;
            const float lat1 = -Pi * 0.5f + Pi * (stack + 1) / stacks;
            const float y0 = sinf(lat0) * radiusY;
            const float y1 = sinf(lat1) * radiusY;
            const float r0 = cosf(lat0);
            const float r1 = cosf(lat1);

            glBegin(GL_QUADS);
            for (int slice = 0; slice < slices; ++slice)
            {
                const float lon0 = 2.0f * Pi * slice / slices;
                const float lon1 = 2.0f * Pi * (slice + 1) / slices;
                const float x00 = r0 * cosf(lon0) * radiusX;
                const float z00 = r0 * sinf(lon0) * radiusZ;
                const float x01 = r0 * cosf(lon1) * radiusX;
                const float z01 = r0 * sinf(lon1) * radiusZ;
                const float x10 = r1 * cosf(lon0) * radiusX;
                const float z10 = r1 * sinf(lon0) * radiusZ;
                const float x11 = r1 * cosf(lon1) * radiusX;
                const float z11 = r1 * sinf(lon1) * radiusZ;

                if (cutDoor &&
                    InDoorOpening(x00, y0, z00, doorHalf, doorMinY, doorMaxY) &&
                    InDoorOpening(x01, y0, z01, doorHalf, doorMinY, doorMaxY) &&
                    InDoorOpening(x10, y1, z10, doorHalf, doorMinY, doorMaxY) &&
                    InDoorOpening(x11, y1, z11, doorHalf, doorMinY, doorMaxY))
                {
                    continue;
                }

                const float nx00 = r0 * cosf(lon0) / radiusX;
                const float ny00 = sinf(lat0) / radiusY;
                const float nz00 = r0 * sinf(lon0) / radiusZ;
                const float sign = invert ? -1.0f : 1.0f;
                glNormal3f(sign * nx00, sign * ny00, sign * nz00);
                if (!invert)
                {
                    glVertex3f(x00, y0, z00);
                    glVertex3f(x01, y0, z01);
                    glVertex3f(x11, y1, z11);
                    glVertex3f(x10, y1, z10);
                }
                else
                {
                    glVertex3f(x00, y0, z00);
                    glVertex3f(x10, y1, z10);
                    glVertex3f(x11, y1, z11);
                    glVertex3f(x01, y0, z01);
                }
            }
            glEnd();
        }
    }

    inline void DrawRing(float radius, float y, int slices,
        float red, float green, float blue)
    {
        glDisable(GL_LIGHTING);
        glColor3f(red, green, blue);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < slices; ++i)
        {
            const float angle = 2.0f * Pi * i / slices;
            glVertex3f(cosf(angle) * radius, y, sinf(angle) * radius);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    }

    inline void DrawFencePost(float x, float z, float baseY, float height, float half,
        float red, float green, float blue)
    {
        DrawBlock(x - half, baseY, z - half, x + half, baseY + height, z + half,
            red, green, blue);
        DrawBlock(x - half - 0.018f, baseY + height, z - half - 0.018f,
            x + half + 0.018f, baseY + height + 0.055f, z + half + 0.018f,
            red * 0.72f, green * 0.72f, blue * 0.72f);
    }

    inline bool InsideGate(float value, float gateCenter, float gateHalf)
    {
        return fabsf(value - gateCenter) < gateHalf;
    }

    inline void DrawFenceRailsX(float x0, float x1, float z, float y0, float y1,
        float gateCenter, float gateHalf, bool hasGate,
        float railRed, float railGreen, float railBlue)
    {
        const float railHalf = 0.028f;
        if (!hasGate)
        {
            DrawBlock(x0, y0, z - railHalf, x1, y1, z + railHalf,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
            return;
        }

        const float gateLeft = gateCenter - gateHalf;
        const float gateRight = gateCenter + gateHalf;
        if (gateLeft > x0)
            DrawBlock(x0, y0, z - railHalf, gateLeft, y1, z + railHalf,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
        if (gateRight < x1)
            DrawBlock(gateRight, y0, z - railHalf, x1, y1, z + railHalf,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
    }

    inline void DrawFenceRunX(float x0, float x1, float z, float baseY,
        float gateCenter, float gateHalf, bool hasGate,
        float postRed, float postGreen, float postBlue,
        float railRed, float railGreen, float railBlue)
    {
        if (x1 < x0)
        {
            const float swap = x0;
            x0 = x1;
            x1 = swap;
        }

        const float length = x1 - x0;
        int sections = static_cast<int>(length / 1.15f + 0.5f);
        if (sections < 1)
            sections = 1;
        const float step = length / static_cast<float>(sections);
        const float postHalf = 0.055f;
        const float picketHalf = 0.022f;
        const float postHeight = 1.08f;

        DrawBlock(x0, baseY, z - 0.07f, x1, baseY + 0.08f, z + 0.07f,
            0.46f, 0.44f, 0.40f);

        for (int i = 0; i <= sections; ++i)
        {
            const float x = x0 + step * static_cast<float>(i);
            if (hasGate && InsideGate(x, gateCenter, gateHalf - 0.04f))
                continue;
            DrawFencePost(x, z, baseY, postHeight, postHalf, postRed, postGreen, postBlue);
        }

        const int picketCount = static_cast<int>(length / 0.20f + 0.5f);
        for (int i = 1; i < picketCount; ++i)
        {
            const float x = x0 + length * static_cast<float>(i) / static_cast<float>(picketCount);
            if (hasGate && InsideGate(x, gateCenter, gateHalf))
                continue;
            DrawBlock(x - picketHalf, baseY + 0.08f, z - 0.018f,
                x + picketHalf, baseY + 0.96f, z + 0.018f,
                railRed, railGreen, railBlue);
        }

        DrawFenceRailsX(x0, x1, z, baseY + 0.34f, baseY + 0.42f,
            gateCenter, gateHalf, hasGate, railRed, railGreen, railBlue);
        DrawFenceRailsX(x0, x1, z, baseY + 0.78f, baseY + 0.86f,
            gateCenter, gateHalf, hasGate, railRed, railGreen, railBlue);
    }

    inline void DrawFenceRailsZ(float z0, float z1, float x, float y0, float y1,
        float gateCenter, float gateHalf, bool hasGate,
        float railRed, float railGreen, float railBlue)
    {
        const float railHalf = 0.028f;
        if (!hasGate)
        {
            DrawBlock(x - railHalf, y0, z0, x + railHalf, y1, z1,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
            return;
        }

        const float gateBack = gateCenter - gateHalf;
        const float gateFront = gateCenter + gateHalf;
        if (gateBack > z0)
            DrawBlock(x - railHalf, y0, z0, x + railHalf, y1, gateBack,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
        if (gateFront < z1)
            DrawBlock(x - railHalf, y0, gateFront, x + railHalf, y1, z1,
                railRed * 0.92f, railGreen * 0.92f, railBlue * 0.92f);
    }

    inline void DrawFenceRunZ(float z0, float z1, float x, float baseY,
        float gateCenter, float gateHalf, bool hasGate,
        float postRed, float postGreen, float postBlue,
        float railRed, float railGreen, float railBlue)
    {
        if (z1 < z0)
        {
            const float swap = z0;
            z0 = z1;
            z1 = swap;
        }

        const float length = z1 - z0;
        int sections = static_cast<int>(length / 1.15f + 0.5f);
        if (sections < 1)
            sections = 1;
        const float step = length / static_cast<float>(sections);
        const float postHalf = 0.055f;
        const float picketHalf = 0.022f;
        const float postHeight = 1.08f;

        DrawBlock(x - 0.07f, baseY, z0, x + 0.07f, baseY + 0.08f, z1,
            0.46f, 0.44f, 0.40f);

        for (int i = 1; i < sections; ++i)
        {
            const float z = z0 + step * static_cast<float>(i);
            if (hasGate && InsideGate(z, gateCenter, gateHalf - 0.04f))
                continue;
            DrawFencePost(x, z, baseY, postHeight, postHalf, postRed, postGreen, postBlue);
        }

        const int picketCount = static_cast<int>(length / 0.20f + 0.5f);
        for (int i = 1; i < picketCount; ++i)
        {
            const float z = z0 + length * static_cast<float>(i) / static_cast<float>(picketCount);
            if (hasGate && InsideGate(z, gateCenter, gateHalf))
                continue;
            DrawBlock(x - 0.018f, baseY + 0.08f, z - picketHalf,
                x + 0.018f, baseY + 0.96f, z + picketHalf,
                railRed, railGreen, railBlue);
        }

        DrawFenceRailsZ(z0, z1, x, baseY + 0.34f, baseY + 0.42f,
            gateCenter, gateHalf, hasGate, railRed, railGreen, railBlue);
        DrawFenceRailsZ(z0, z1, x, baseY + 0.78f, baseY + 0.86f,
            gateCenter, gateHalf, hasGate, railRed, railGreen, railBlue);
    }

    inline void DrawZoneFence(float left, float right, float back, float front,
        float gateCenter, float gateHalf, float baseY)
    {
        const float postRed = 0.40f;
        const float postGreen = 0.26f;
        const float postBlue = 0.14f;
        const float railRed = 0.55f;
        const float railGreen = 0.36f;
        const float railBlue = 0.18f;

        DrawFenceRunX(left, right, back, baseY, 0.0f, 0.0f, false,
            postRed, postGreen, postBlue, railRed, railGreen, railBlue);
        DrawFenceRunX(left, right, front, baseY, 0.0f, 0.0f, false,
            postRed, postGreen, postBlue, railRed, railGreen, railBlue);
        DrawFenceRunZ(back, front, left, baseY, gateCenter, gateHalf, true,
            postRed, postGreen, postBlue, railRed, railGreen, railBlue);
        DrawFenceRunZ(back, front, right, baseY, 0.0f, 0.0f, false,
            postRed, postGreen, postBlue, railRed, railGreen, railBlue);

        const float gateBack = gateCenter - gateHalf;
        const float gateFront = gateCenter + gateHalf;
        DrawFencePost(left, gateBack, baseY, 1.28f, 0.075f,
            postRed * 0.9f, postGreen * 0.9f, postBlue * 0.9f);
        DrawFencePost(left, gateFront, baseY, 1.28f, 0.075f,
            postRed * 0.9f, postGreen * 0.9f, postBlue * 0.9f);
        DrawBlock(left - 0.06f, baseY + 1.22f, gateBack - 0.08f,
            left + 0.06f, baseY + 1.34f, gateFront + 0.08f,
            railRed, railGreen, railBlue);
    }
}
