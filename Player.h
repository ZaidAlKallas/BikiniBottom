#pragma once
#include "utilities.h"
#include "sound.h"
#include <iostream>
#include "math3d.h"
#include "Collision.h"
#include "WorldLayout.h"
#include <cmath>
#include <string>
#include "Characters.h"
#include "WorldLayout.h"

using enum Color;

class Player {
    float camX = -38.0f;
    float camY = 0.0f;
    float camZ = -2.4f;

    float dir = 0.0f;
    float pitch = 0.0f;
    float step = 0.0f;

    const float movementSpeed = 0.1f;
    const float cameraSensitivity = 0.002f;
    const float sprinting = 3.8f;

    bool initialized = false;
    bool previousCaptureState = false;
    bool overviewMode = true;
    bool previousOverviewKey = false;
    bool sliding = false;
    bool slideReady = true;
    float slideT = 0.0f;

    POINT center;

    void UpdateMouseMode()
    {
        if (mouseCaptured == previousCaptureState)
            return;

        previousCaptureState = mouseCaptured;

        if (mouseCaptured)
        {
            ShowCursor(FALSE);
            // Reposition cursor at center
            UpdateCenter();
        }
        else
        {
            ShowCursor(TRUE);
            // Release cursor
            ClipCursor(nullptr);
        }
    }

    void UpdateCenter()
    {
        RECT rect;
        GetClientRect(hWnd, &rect);

        center.x = (rect.right - rect.left) / 2;
        center.y = (rect.bottom - rect.top) / 2;

        POINT p = center;
        ClientToScreen(hWnd, &p);

        SetCursorPos(p.x, p.y);
    }

public:

    float getCamX() const { return camX; }
    float getCamY() const { return camY; }
    float getCamZ() const { return camZ; }

    void InitMouse()
    {
        initialized = true;
        previousCaptureState = !mouseCaptured;

        UpdateMouseMode();
    }

    void Walk(const CharacterManager* characters = nullptr)
    {
        if (!initialized)
            InitMouse();

        const bool overviewKeyPressed = keys['H'] || keys['Q'];
        if (overviewKeyPressed && !previousOverviewKey)
        {
            overviewMode = !overviewMode;
            if (!overviewMode)
            {
                camX = -38.0f;
                camY = 0.0f;
                camZ = -2.4f;
                dir = 0.0f;
                pitch = 0.0f;
                sliding = false;
                slideReady = true;
                slideT = 0.0f;
            }
        }

        previousOverviewKey = overviewKeyPressed;

        if (overviewMode)
        {
            UpdateMouseMode();
            if (mouseCaptured)
                mouseCaptured = false;

            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glOrtho(-60.0, 67.0, -38.0, 38.0, 0.1, 150.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            gluLookAt(-5.0f, 55.0f, 35.0f,
                -5.0f, -1.0f, -5.0f,
                0.0f, 1.0f, 0.0f);
            return;
        }

        UpdateMouseMode();

        if (sliding)
        {
            slideT += 0.012f;
            if (slideT >= 1.0f)
            {
                AccessLayout::SlidePointWorld(1.0f, camX, camY, camZ);
                camY = 0.0f;
                sliding = false;
                slideReady = false;
                slideT = 0.0f;
            }
            else
            {
                float nextX = 0.0f;
                float nextY = 0.0f;
                float nextZ = 0.0f;
                AccessLayout::SlidePointWorld(slideT, camX, camY, camZ);
                camY += 0.42f;
                const float lookT = slideT + 0.03f > 1.0f ? 1.0f : slideT + 0.03f;
                AccessLayout::SlidePointWorld(lookT, nextX, nextY, nextZ);
                const float dx = nextX - camX;
                const float dy = nextY - (camY - 0.42f);
                const float dz = nextZ - camZ;
                dir = atan2f(dx, -dz);
                pitch = atan2f(dy, sqrtf(dx * dx + dz * dz));
            }

            float eyeY = camY;
            float lookX = sin(dir) * cos(pitch);
            float lookY = sin(pitch);
            float lookZ = -cos(dir) * cos(pitch);
            RECT rect;
            GetClientRect(hWnd, &rect);
            int width = rect.right - rect.left;
            int height = rect.bottom - rect.top;
            if (height == 0) height = 1;
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluPerspective(45.0, (double)width / height, 0.1, 250.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            gluLookAt(camX, eyeY, camZ, camX + lookX, eyeY + lookY, camZ + lookZ,
                0.0f, 1.0f, 0.0f);
            return;
        }

        if (mouseCaptured)
        {
            POINT screenCenter = center;
            ClientToScreen(hWnd, &screenCenter);

            POINT mouse;
            GetCursorPos(&mouse);

            auto dx = (float)(mouse.x - screenCenter.x);
            auto dy = (float)(mouse.y - screenCenter.y);

            float sensitivity = cameraSensitivity;

            dir += dx * sensitivity;
            pitch -= dy * sensitivity;

            // Limit vertical rotation
            if (pitch > 1.5f) pitch = 1.5f;
            if (pitch < -1.5f) pitch = -1.5f;

            SetCursorPos(screenCenter.x, screenCenter.y);
        }

        // Movement
        float speed = movementSpeed;

        if (keys[VK_SHIFT])
        {
            speed *= sprinting; // Sprinting
        }

        if (keys[VK_UP] || keys['W'])
        {
            camX += sin(dir) * speed;
            camZ -= cos(dir) * speed;
            step += 0.2f;
        }

        if (keys[VK_DOWN] || keys['S'])
        {
            camX -= sin(dir) * speed;
            camZ += cos(dir) * speed;
            step += 0.2f;
        }

        if (keys['A'])
        {
            camX -= cos(dir) * speed;
            camZ -= sin(dir) * speed;
        }

        if (keys['D'])
        {
            camX += cos(dir) * speed;
            camZ += sin(dir) * speed;
        }

        if (characters != nullptr)
            characters->ResolvePlayerCollision(camX, camZ, camY, WorldLayout::PlayerRadius);
        Collision::ResolvePlayer(camX, camZ);

        Collision::ResolvePlayer(camX, camZ);
        const float targetY = Collision::GroundHeight(camX, camZ, camY);
        camY += (targetY - camY) * 0.42f;
        if (fabsf(targetY - camY) < 0.01f)
            camY = targetY;

        const float entryX0 = AccessLayout::SlideEntryOldX0 + AccessLayout::ParkShiftX;
        const float entryX1 = AccessLayout::SlideEntryOldX1 + AccessLayout::ParkShiftX;
        const bool onSlideEntry = camX >= entryX0 && camX <= entryX1 &&
            camZ >= AccessLayout::SlideEntryOldZ0 && camZ <= AccessLayout::SlideEntryOldZ1 &&
            camY >= AccessLayout::CameraYOn(AccessLayout::SlideDeckTop) - 0.20f;
        if (!slideReady && !onSlideEntry)
            slideReady = true;
        if (slideReady && onSlideEntry)
        {
            sliding = true;
            slideT = 0.0f;
        }

        float eyeY = camY + 0.08f * sin(step);

        float lookX = sin(dir) * cos(pitch);
        float lookY = sin(pitch);
        float lookZ = -cos(dir) * cos(pitch);

        RECT rect;
        GetClientRect(hWnd, &rect);
        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;
        if (height == 0) height = 1;
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)width / height, 0.1, 250.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        gluLookAt(
            camX, eyeY, camZ,
            camX + lookX,
            eyeY + lookY,
            camZ + lookZ,
            0.0f, 1.0f, 0.0f
        );
    }
};
