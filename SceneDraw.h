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
}
