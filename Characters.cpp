#include "Characters.h"
#include "SceneDraw.h"
#include "WorldLayout.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

namespace
{
    using namespace SceneDraw;

    constexpr float RadToDeg = 180.0f / Pi;
    constexpr float FloorY = WorldLayout::VisibleFloorY;
    constexpr float KrabFloorY = FloorY + 0.07f; // Match raised green interior floor

    float ShortestAngleDiff(float targetDeg, float currentDeg)
    {
        float diff = targetDeg - currentDeg;
        while (diff > 180.0f) diff -= 360.0f;
        while (diff < -180.0f) diff += 360.0f;
        return diff;
    }

    // Draws a cylinder hanging downward from a pivot joint (shoulder or hip)
    void DrawLimb(float pivotX, float pivotY, float pivotZ,
        float radius, float length, float swingDeg,
        float red, float green, float blue)
    {
        glPushMatrix();
        glTranslatef(pivotX, pivotY, pivotZ);
        glRotatef(swingDeg, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -length, 0.0f);
        DrawCylinder(radius, length, 10, red, green, blue);
        glPopMatrix();
    }

    void DrawSimpleEye(float x, float y, float z,
        float whiteR, float whiteH, float irisR,
        float irisRed, float irisGreen, float irisBlue)
    {
        glPushMatrix();
        glTranslatef(x, y, z);
        DrawEllipsoid(whiteR, whiteH, whiteR * 0.45f, 8, 12, 0.98f, 0.98f, 0.98f);
        glTranslatef(0.0f, 0.0f, whiteR * 0.36f);
        DrawEllipsoid(irisR, irisR * 1.1f, irisR * 0.5f, 6, 10, irisRed, irisGreen, irisBlue);
        glTranslatef(0.0f, 0.0f, irisR * 0.42f);
        DrawEllipsoid(irisR * 0.52f, irisR * 0.58f, irisR * 0.35f, 6, 8, 0.05f, 0.05f, 0.06f);
        glPopMatrix();
    }
}

// ============================================================
// Base Character: waypoint walking, smooth turning & collision
// ============================================================

Character::Character(std::vector<Waypoint> waypoints,
    float groundY, float radius, float walkSpeed, float walkAnimSpeed)
    : waypoints_(std::move(waypoints))
    , groundY_(groundY)
    , radius_(radius)
    , walkSpeed_(walkSpeed)
    , walkAnimSpeed_(walkAnimSpeed)
{
    if (!waypoints_.empty())
    {
        x_ = waypoints_[0].x;
        z_ = waypoints_[0].z;
    }

    if (waypoints_.size() > 1)
    {
        currentWaypoint_ = 1;
        const float dx = waypoints_[1].x - x_;
        const float dz = waypoints_[1].z - z_;
        yawDeg_ = atan2f(dx, dz) * RadToDeg;
    }
}

void Character::Update(float deltaTime)
{
    if (waypoints_.size() < 2)
        return;

    const Waypoint& target = waypoints_[currentWaypoint_];
    const float dx = target.x - x_;
    const float dz = target.z - z_;
    const float dist = sqrtf(dx * dx + dz * dz);

    if (dist < 0.10f)
    {
        currentWaypoint_ = (currentWaypoint_ + 1) % waypoints_.size();
        return;
    }

    float step = walkSpeed_ * deltaTime;
    if (step > dist)
        step = dist;

    x_ += (dx / dist) * step;
    z_ += (dz / dist) * step;

    const float targetYaw = atan2f(dx, dz) * RadToDeg;
    float turnFactor = deltaTime * 7.5f;
    if (turnFactor > 1.0f)
        turnFactor = 1.0f;
    yawDeg_ += ShortestAngleDiff(targetYaw, yawDeg_) * turnFactor;

    walkPhase_ += deltaTime * walkAnimSpeed_;
    if (walkPhase_ > 2.0f * Pi)
        walkPhase_ -= 2.0f * Pi;
}

void Character::Draw() const
{
    const float swing = sinf(walkPhase_);
    const float bob = fabsf(swing) * 0.022f;

    glPushMatrix();
    glTranslatef(x_, groundY_ + bob, z_);
    glRotatef(yawDeg_, 0.0f, 1.0f, 0.0f);
    DrawModel(swing);
    glPopMatrix();
}

void Character::ResolveCollision(float& playerX, float& playerZ,
    float playerCamY, float playerRadius) const
{
    // Ignore ground-level characters when the player is upstairs (e.g. Squidward 2nd floor)
    if (playerCamY > 0.8f)
        return;

    const float dx = playerX - x_;
    const float dz = playerZ - z_;
    const float minDist = radius_ + playerRadius;
    const float distSq = dx * dx + dz * dz;

    if (distSq >= minDist * minDist)
        return;

    if (distSq < 1.0e-6f)
    {
        playerX = x_ + minDist;
        return;
    }

    const float dist = sqrtf(distSq);
    const float push = minDist - dist;
    playerX += (dx / dist) * push;
    playerZ += (dz / dist) * push;
}

// ============================================================
// SpongeBob (walks between Pineapple yard and Conch Street)
// ============================================================

SpongeBob::SpongeBob()
    : Character(
        {
            { -38.0f, -4.9f },
            { -38.0f, -3.0f },
            { -18.5f, -3.0f },
            { -18.5f, -4.5f },
            { -35.0f, -4.5f }
        },
        FloorY, 0.30f, 1.15f, 7.5f)
{
}

void SpongeBob::DrawModel(float swing) const
{
    const float legAngle = swing * 26.0f;

    // Legs and black shoes
    for (int side = -1; side <= 1; side += 2)
    {
        const float lx = side * 0.10f;
        const float angle = side * legAngle;
        glPushMatrix();
        glTranslatef(lx, 0.28f, 0.0f);
        glRotatef(angle, 1.0f, 0.0f, 0.0f);
        DrawCylinder(0.025f, -0.21f, 8, 0.98f, 0.90f, 0.12f);
        glTranslatef(0.0f, -0.21f, 0.0f);
        DrawCylinder(0.028f, 0.07f, 8, 0.95f, 0.95f, 0.95f);
        DrawBlock(-0.045f, -0.07f, -0.05f, 0.045f, 0.0f, 0.10f, 0.08f, 0.08f, 0.10f);
        glPopMatrix();
    }

    // Brown pants & belt dashes
    DrawBlock(-0.22f, 0.28f, -0.11f, 0.22f, 0.42f, 0.11f, 0.48f, 0.28f, 0.10f);
    DrawBlock(-0.20f, 0.37f, 0.111f, -0.10f, 0.40f, 0.118f, 0.08f, 0.08f, 0.08f);
    DrawBlock(-0.04f, 0.37f, 0.111f, 0.04f, 0.40f, 0.118f, 0.08f, 0.08f, 0.08f);
    DrawBlock(0.10f, 0.37f, 0.111f, 0.20f, 0.40f, 0.118f, 0.08f, 0.08f, 0.08f);

    // White shirt & red tie
    DrawBlock(-0.22f, 0.42f, -0.11f, 0.22f, 0.52f, 0.11f, 0.96f, 0.96f, 0.96f);
    DrawBlock(-0.032f, 0.46f, 0.112f, 0.032f, 0.52f, 0.125f, 0.86f, 0.10f, 0.10f);
    DrawBlock(-0.028f, 0.38f, 0.112f, 0.028f, 0.46f, 0.125f, 0.86f, 0.10f, 0.10f);

    // Yellow sponge body
    DrawBlock(-0.22f, 0.52f, -0.11f, 0.22f, 0.96f, 0.11f, 0.98f, 0.90f, 0.12f);

    // Decorative sponge pores
    const float pores[][3] = {
        { -0.16f, 0.89f, 0.112f },
        { 0.16f, 0.86f, 0.112f },
        { -0.15f, 0.58f, 0.112f },
        { 0.15f, 0.60f, 0.112f }
    };
    for (const auto& p : pores)
    {
        glPushMatrix();
        glTranslatef(p[0], p[1], p[2]);
        DrawEllipsoid(0.032f, 0.032f, 0.012f, 6, 8, 0.78f, 0.68f, 0.08f);
        glPopMatrix();
    }

    // Eyes, nose, smile and buck teeth
    DrawSimpleEye(-0.075f, 0.78f, 0.115f, 0.072f, 0.080f, 0.035f, 0.22f, 0.62f, 0.90f);
    DrawSimpleEye(0.075f, 0.78f, 0.115f, 0.072f, 0.080f, 0.035f, 0.22f, 0.62f, 0.90f);

    glPushMatrix();
    glTranslatef(0.0f, 0.70f, 0.11f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    DrawCylinder(0.024f, 0.10f, 8, 0.98f, 0.90f, 0.12f);
    glPopMatrix();

    DrawBlock(-0.09f, 0.60f, 0.112f, 0.09f, 0.635f, 0.122f, 0.45f, 0.12f, 0.12f);
    DrawBlock(-0.042f, 0.56f, 0.114f, -0.006f, 0.60f, 0.124f, 0.98f, 0.98f, 0.98f);
    DrawBlock(0.006f, 0.56f, 0.114f, 0.042f, 0.60f, 0.124f, 0.98f, 0.98f, 0.98f);

    // Arms with white sleeves
    for (int side = -1; side <= 1; side += 2)
    {
        const float ax = side * 0.255f;
        const float armSwing = -side * legAngle;
        glPushMatrix();
        glTranslatef(ax, 0.56f, 0.0f);
        glRotatef(armSwing, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.07f, 0.0f);
        DrawCylinder(0.040f, 0.07f, 8, 0.96f, 0.96f, 0.96f);
        glTranslatef(0.0f, -0.22f, 0.0f);
        DrawCylinder(0.022f, 0.22f, 8, 0.98f, 0.90f, 0.12f);
        glPopMatrix();
    }
}

// ============================================================
// Squidward (strolls calmly in front of his house)
// ============================================================

Squidward::Squidward()
    : Character(
        {
            { -50.2f, -6.2f },
            { -50.2f, -3.2f },
            { -41.5f, -3.2f },
            { -41.5f, -5.0f },
            { -48.5f, -5.0f }
        },
        FloorY, 0.30f, 0.88f, 5.5f)
{
}

void Squidward::DrawModel(float swing) const
{
    const float legAngle = swing * 20.0f;
    const float legOffsets[][2] = {
        { -0.08f,  0.06f },
        { 0.08f, -0.06f },
        { -0.08f, -0.06f },
        { 0.08f,  0.06f }
    };
    for (int i = 0; i < 4; ++i)
    {
        const float angle = (i < 2) ? legAngle : -legAngle;
        DrawLimb(legOffsets[i][0], 0.38f, legOffsets[i][1],
            0.036f, 0.38f, angle, 0.38f, 0.68f, 0.66f);
    }

    // Brown shirt torso
    glPushMatrix();
    glTranslatef(0.0f, 0.56f, 0.0f);
    DrawEllipsoid(0.15f, 0.21f, 0.13f, 10, 14, 0.62f, 0.42f, 0.16f);
    glPopMatrix();

    // Arms
    DrawLimb(-0.17f, 0.68f, 0.0f, 0.028f, 0.34f, -swing * 15.0f, 0.38f, 0.68f, 0.66f);
    DrawLimb(0.17f, 0.68f, 0.0f, 0.028f, 0.34f, swing * 15.0f, 0.38f, 0.68f, 0.66f);

    // Neck and large head
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 0.0f);
    DrawCylinder(0.052f, 0.18f, 10, 0.38f, 0.68f, 0.66f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.05f, 0.0f);
    DrawEllipsoid(0.18f, 0.20f, 0.16f, 12, 16, 0.38f, 0.68f, 0.66f);
    glPopMatrix();

    // Half-lidded grumpy eyes
    DrawSimpleEye(-0.065f, 1.05f, 0.140f, 0.052f, 0.062f, 0.022f, 0.45f, 0.14f, 0.10f);
    DrawSimpleEye(0.065f, 1.05f, 0.140f, 0.052f, 0.062f, 0.022f, 0.45f, 0.14f, 0.10f);
    DrawBlock(-0.125f, 1.06f, 0.130f, -0.008f, 1.12f, 0.180f, 0.32f, 0.58f, 0.56f);
    DrawBlock(0.008f, 1.06f, 0.130f, 0.125f, 1.12f, 0.180f, 0.32f, 0.58f, 0.56f);

    // Long droopy nose
    glPushMatrix();
    glTranslatef(0.0f, 0.96f, 0.175f);
    glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
    DrawEllipsoid(0.042f, 0.10f, 0.042f, 8, 12, 0.36f, 0.65f, 0.63f);
    glPopMatrix();

    // Frown
    DrawBlock(-0.075f, 0.91f, 0.145f, 0.075f, 0.93f, 0.158f, 0.16f, 0.30f, 0.30f);
}

// ============================================================
// Mr. Krabs (patrols the open center aisle inside Krusty Krab)
// ============================================================

MrKrabs::MrKrabs()
    : Character(
        {
            { TownLayout::KrabX,         TownLayout::KrabZ + 1.25f },
            { TownLayout::KrabX + 0.65f, TownLayout::KrabZ + 0.70f },
            { TownLayout::KrabX + 0.65f, TownLayout::KrabZ - 1.55f },
            { TownLayout::KrabX - 0.65f, TownLayout::KrabZ - 1.55f },
            { TownLayout::KrabX - 0.65f, TownLayout::KrabZ + 0.70f }
        },
        KrabFloorY, 0.35f, 0.85f, 6.5f)
{
}

void MrKrabs::DrawModel(float swing) const
{
    const float legAngle = swing * 24.0f;

    // Red peg legs
    DrawLimb(-0.11f, 0.24f, 0.0f, 0.030f, 0.24f, legAngle, 0.86f, 0.14f, 0.12f);
    DrawLimb(0.11f, 0.24f, 0.0f, 0.030f, 0.24f, -legAngle, 0.86f, 0.14f, 0.12f);

    // Navy pants, belt and buckle
    glPushMatrix();
    glTranslatef(0.0f, 0.36f, 0.0f);
    DrawEllipsoid(0.24f, 0.13f, 0.17f, 10, 14, 0.18f, 0.22f, 0.48f);
    glPopMatrix();
    DrawBlock(-0.23f, 0.43f, -0.16f, 0.23f, 0.47f, 0.16f, 0.10f, 0.10f, 0.12f);
    DrawBlock(-0.05f, 0.42f, 0.155f, 0.05f, 0.48f, 0.175f, 0.94f, 0.78f, 0.16f);

    // Light-blue shirt torso
    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    DrawEllipsoid(0.25f, 0.19f, 0.18f, 10, 16, 0.58f, 0.82f, 0.95f);
    glPopMatrix();

    // Red crab head and smile
    glPushMatrix();
    glTranslatef(0.0f, 0.80f, 0.02f);
    DrawEllipsoid(0.20f, 0.12f, 0.15f, 10, 14, 0.86f, 0.14f, 0.12f);
    glPopMatrix();
    DrawBlock(-0.11f, 0.74f, 0.155f, 0.11f, 0.78f, 0.172f, 0.98f, 0.98f, 0.98f);

    // Tall eye stalks
    for (int side = -1; side <= 1; side += 2)
    {
        const float ex = side * 0.08f;
        glPushMatrix();
        glTranslatef(ex, 0.86f, 0.04f);
        DrawCylinder(0.028f, 0.24f, 8, 0.86f, 0.14f, 0.12f);
        glPopMatrix();
        DrawSimpleEye(ex, 1.09f, 0.06f, 0.046f, 0.055f, 0.022f, 0.12f, 0.12f, 0.12f);
    }

    // Arms and big red pincer claws
    for (int side = -1; side <= 1; side += 2)
    {
        const float armAngle = -side * swing * 20.0f;
        glPushMatrix();
        glTranslatef(side * 0.26f, 0.64f, 0.0f);
        glRotatef(armAngle, 1.0f, 0.0f, 0.0f);
        glTranslatef(side * 0.06f, -0.05f, 0.10f);
        DrawEllipsoid(0.095f, 0.085f, 0.12f, 8, 12, 0.86f, 0.14f, 0.12f);
        // Upper and lower pincers
        DrawBlock(-0.045f, 0.015f, 0.07f, 0.045f, 0.065f, 0.19f, 0.86f, 0.14f, 0.12f);
        DrawBlock(-0.040f, -0.055f, 0.07f, 0.040f, -0.015f, 0.17f, 0.80f, 0.12f, 0.10f);
        glPopMatrix();
    }
}

// ============================================================
// Patrick (wanders slowly around the Rock House area)
// ============================================================

Patrick::Patrick()
    : Character(
        {
            { -26.2f, -6.2f },
            { -26.2f, -3.8f },
            { -34.0f, -3.8f },
            { -34.0f, -5.2f },
            { -28.0f, -5.2f }
        },
        FloorY, 0.34f, 0.72f, 5.2f)
{
}

void Patrick::DrawModel(float swing) const
{
    const float legAngle = swing * 22.0f;

    // Short pink legs
    DrawLimb(-0.12f, 0.22f, 0.0f, 0.062f, 0.22f, legAngle, 0.96f, 0.58f, 0.62f);
    DrawLimb(0.12f, 0.22f, 0.0f, 0.062f, 0.22f, -legAngle, 0.96f, 0.58f, 0.62f);

    // Lime-green shorts with purple spots
    glPushMatrix();
    glTranslatef(0.0f, 0.33f, 0.0f);
    DrawEllipsoid(0.25f, 0.14f, 0.21f, 10, 14, 0.58f, 0.86f, 0.22f);
    glPopMatrix();
    const float spots[][3] = {
        { -0.14f, 0.33f, 0.18f },
        { 0.14f, 0.34f, 0.18f },
        { 0.00f, 0.33f, -0.20f }
    };
    for (const auto& s : spots)
    {
        glPushMatrix();
        glTranslatef(s[0], s[1], s[2]);
        DrawEllipsoid(0.052f, 0.048f, 0.025f, 6, 8, 0.58f, 0.26f, 0.72f);
        glPopMatrix();
    }

    // Round pink belly and cone head
    glPushMatrix();
    glTranslatef(0.0f, 0.56f, 0.0f);
    DrawEllipsoid(0.26f, 0.26f, 0.22f, 10, 16, 0.96f, 0.58f, 0.62f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.54f, 0.0f);
    DrawCone(0.22f, 0.58f, 16, 0.96f, 0.58f, 0.62f);
    glPopMatrix();

    // Eyes, thick eyebrows and goofy smile
    DrawSimpleEye(-0.048f, 0.80f, 0.135f, 0.046f, 0.058f, 0.020f, 0.12f, 0.12f, 0.12f);
    DrawSimpleEye(0.048f, 0.80f, 0.135f, 0.046f, 0.058f, 0.020f, 0.12f, 0.12f, 0.12f);
    DrawBlock(-0.090f, 0.87f, 0.118f, -0.012f, 0.895f, 0.140f, 0.15f, 0.10f, 0.10f);
    DrawBlock(0.012f, 0.87f, 0.118f, 0.090f, 0.895f, 0.140f, 0.15f, 0.10f, 0.10f);
    DrawBlock(-0.085f, 0.68f, 0.172f, 0.085f, 0.708f, 0.190f, 0.52f, 0.12f, 0.18f);

    // Chubby stubby arms
    DrawLimb(-0.24f, 0.62f, 0.0f, 0.055f, 0.24f, -swing * 22.0f, 0.96f, 0.58f, 0.62f);
    DrawLimb(0.24f, 0.62f, 0.0f, 0.055f, 0.24f, swing * 22.0f, 0.96f, 0.58f, 0.62f);
}

// ============================================================
// Plankton (scuttles quickly across the Krusty Krab plaza)
// ============================================================

Plankton::Plankton()
    : Character(
        {
            { TownLayout::PlazaX - 3.8f, TownLayout::PlazaZ + 0.4f },
            { TownLayout::PlazaX + 3.2f, TownLayout::PlazaZ + 0.4f },
            { TownLayout::PlazaX + 3.2f, TownLayout::PlazaZ - 1.2f },
            { TownLayout::PlazaX - 3.8f, TownLayout::PlazaZ - 1.2f }
        },
        FloorY, 0.22f, 1.45f, 11.0f)
{
}

void Plankton::DrawModel(float swing) const
{
    const float legAngle = swing * 32.0f;

    // Tiny legs
    DrawLimb(-0.048f, 0.12f, 0.0f, 0.015f, 0.12f, legAngle, 0.10f, 0.46f, 0.36f);
    DrawLimb(0.048f, 0.12f, 0.0f, 0.015f, 0.12f, -legAngle, 0.10f, 0.46f, 0.36f);

    // Green capsule body
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.0f);
    DrawCylinder(0.095f, 0.18f, 12, 0.10f, 0.46f, 0.36f);
    DrawEllipsoid(0.095f, 0.075f, 0.095f, 8, 12, 0.10f, 0.46f, 0.36f);
    glTranslatef(0.0f, 0.18f, 0.0f);
    DrawEllipsoid(0.095f, 0.075f, 0.095f, 8, 12, 0.10f, 0.46f, 0.36f);
    glPopMatrix();

    // One large yellow eye with red iris & angry unibrow
    DrawSimpleEye(0.0f, 0.26f, 0.085f, 0.058f, 0.064f, 0.030f, 0.85f, 0.12f, 0.12f);
    DrawBlock(-0.068f, 0.325f, 0.088f, 0.068f, 0.352f, 0.112f, 0.06f, 0.12f, 0.10f);

    // Long waving antennae
    for (int side = -1; side <= 1; side += 2)
    {
        glPushMatrix();
        glTranslatef(side * 0.045f, 0.37f, 0.0f);
        glRotatef(side * (20.0f + swing * 6.0f), 0.0f, 0.0f, 1.0f);
        DrawCylinder(0.012f, 0.19f, 6, 0.08f, 0.34f, 0.26f);
        glPopMatrix();
    }

    // Tiny arms
    DrawLimb(-0.105f, 0.24f, 0.0f, 0.014f, 0.12f, -swing * 28.0f, 0.10f, 0.46f, 0.36f);
    DrawLimb(0.105f, 0.24f, 0.0f, 0.014f, 0.12f, swing * 28.0f, 0.10f, 0.46f, 0.36f);
}

// ============================================================
// CharacterManager
// ============================================================

void CharacterManager::Update(float deltaTime)
{
    spongeBob_.Update(deltaTime);
    squidward_.Update(deltaTime);
    mrKrabs_.Update(deltaTime);
    patrick_.Update(deltaTime);
    plankton_.Update(deltaTime);
}

void CharacterManager::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
        GL_TEXTURE_BIT | GL_POLYGON_BIT);
    glDisable(GL_TEXTURE_2D);
    SetLighting(0.38f, 18.0f);

    spongeBob_.Draw();
    squidward_.Draw();
    mrKrabs_.Draw();
    patrick_.Draw();
    plankton_.Draw();

    glPopAttrib();
}

void CharacterManager::ResolvePlayerCollision(float& playerX, float& playerZ,
    float playerCamY, float playerRadius) const
{
    spongeBob_.ResolveCollision(playerX, playerZ, playerCamY, playerRadius);
    squidward_.ResolveCollision(playerX, playerZ, playerCamY, playerRadius);
    mrKrabs_.ResolveCollision(playerX, playerZ, playerCamY, playerRadius);
    patrick_.ResolveCollision(playerX, playerZ, playerCamY, playerRadius);
    plankton_.ResolveCollision(playerX, playerZ, playerCamY, playerRadius);
}