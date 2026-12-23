#pragma once
#include "utilities.h"
#include "sound.h"
#include <iostream>
#include "math3d.h"
#include <cmath>
#include <string>

using enum Color;

class Player {
    float camX = 0.0f;
    float camY = 0.0f;
    float camZ = 6.0f;

    float dir = 0.0f;
    float pitch = 0.0f;
    float step = 0.0f;

	float movementSpeed = 0.1f;
	float cameraSensitivity = 0.002f;

    bool initialized = false;
    bool previousCaptureState = false;

    POINT center;

    void UpdateMouseMode()
    {
        if (mouseCaptured == previousCaptureState)
            return;

        previousCaptureState = mouseCaptured;

        if (mouseCaptured)
        {
            // Hide cursor
            //while (ShowCursor(FALSE) >= 0) {}
            ShowCursor(FALSE);
            // Reposition cursor at center
            UpdateCenter();
        }
        else
        {
            // Show cursor
            //while (ShowCursor(TRUE) < 0) {}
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

    void Walk()
    {
        if (!initialized)
            InitMouse();

        UpdateMouseMode();

        if (mouseCaptured)
        {
            POINT screenCenter = center;
            ClientToScreen(hWnd, &screenCenter);

            POINT mouse;
            GetCursorPos(&mouse);

            float dx = (float)(mouse.x - screenCenter.x);
            float dy = (float)(mouse.y - screenCenter.y);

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
            speed *= 1.8f; // Sprinting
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

        float eyeY = camY + 0.08f * sin(step);

        float lookX = sin(dir) * cos(pitch);
        float lookY = sin(pitch);
        float lookZ = -cos(dir) * cos(pitch);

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
