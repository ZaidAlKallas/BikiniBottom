#include "Collision.h"
#include "WorldLayout.h"
#include "Doors.h"
#include <cmath>

namespace
{
    struct Box
    {
        float minX;
        float maxX;
        float minZ;
        float maxZ;
    };

    float Clamp(float value, float minimum, float maximum)
    {
        if (value < minimum) return minimum;
        if (value > maximum) return maximum;
        return value;
    }

    bool InsideBox(float x, float z, const Box& box, float pad)
    {
        return x > box.minX - pad && x < box.maxX + pad &&
            z > box.minZ - pad && z < box.maxZ + pad;
    }

    void PushOutOfBox(float& x, float& z, const Box& box, float radius)
    {
        const float nearestX = Clamp(x, box.minX, box.maxX);
        const float nearestZ = Clamp(z, box.minZ, box.maxZ);
        float dx = x - nearestX;
        float dz = z - nearestZ;
        const float distSq = dx * dx + dz * dz;

        if (distSq >= radius * radius)
            return;

        if (distSq < 1.0e-8f)
        {
            const float left = x - box.minX;
            const float right = box.maxX - x;
            const float back = z - box.minZ;
            const float front = box.maxZ - z;
            const float minPen = fminf(fminf(left, right), fminf(back, front));
            if (minPen == left) x = box.minX - radius;
            else if (minPen == right) x = box.maxX + radius;
            else if (minPen == back) z = box.minZ - radius;
            else z = box.maxZ + radius;
            return;
        }

        const float dist = sqrtf(distSq);
        const float push = (radius - dist) / dist;
        x += dx * push;
        z += dz * push;
    }

    void PushOutOfCircle(float& x, float& z, float cx, float cz, float radius, float playerRadius)
    {
        float dx = x - cx;
        float dz = z - cz;
        float dist = sqrtf(dx * dx + dz * dz);
        const float limit = radius + playerRadius;
        if (dist >= limit)
            return;
        if (dist < 1.0e-5f)
        {
            x = cx + limit;
            return;
        }
        const float scale = limit / dist;
        x = cx + dx * scale;
        z = cz + dz * scale;
    }

    void KeepInsideCircle(float& x, float& z, float cx, float cz, float radius, float playerRadius)
    {
        float dx = x - cx;
        float dz = z - cz;
        float dist = sqrtf(dx * dx + dz * dz);
        const float limit = radius - playerRadius;
        if (limit <= 0.05f || dist <= limit)
            return;
        if (dist < 1.0e-5f)
            return;
        const float scale = limit / dist;
        x = cx + dx * scale;
        z = cz + dz * scale;
    }

    bool InDoorStrip(float x, float z, float cx, float cz, float halfWidth,
        float zMin, float zMax)
    {
        return fabsf(x - cx) <= halfWidth && z >= zMin && z <= zMax;
    }

    bool InPineappleDoor(float x, float z)
    {
        return InDoorStrip(x, z, TownLayout::PineappleX, TownLayout::PineappleZ,
            TownLayout::PineappleDoorHalf,
            TownLayout::PineappleZ - 0.15f,
            TownLayout::PineappleZ + TownLayout::PineappleOuterR + 0.85f);
    }

    bool InRockDoor(float x, float z)
    {
        return InDoorStrip(x, z, TownLayout::RockX, TownLayout::RockZ,
            TownLayout::RockDoorHalf,
            TownLayout::RockZ - 0.10f,
            TownLayout::RockZ + TownLayout::RockOuterR + 0.90f);
    }

    bool InSquidDoor(float x, float z)
    {
        return InDoorStrip(x, z, TownLayout::SquidX, TownLayout::SquidZ,
            TownLayout::SquidDoorHalf,
            TownLayout::SquidZ - 0.10f,
            TownLayout::SquidZ + TownLayout::SquidOuterR + 0.90f);
    }

    bool InKrabDoor(float x, float z)
    {
        const float front = TownLayout::KrabZ + TownLayout::KrabHalfD;
        return fabsf(x - TownLayout::KrabX) <= TownLayout::KrabDoorHalf &&
            z >= front - 0.55f &&
            z <= front + 0.95f;
    }

    void ResolveRoundHouse(float& x, float& z, float playerRadius,
        float cx, float cz, float innerR, float outerR, bool doorOpen, bool inDoor)
    {
        const float dx = x - cx;
        const float dz = z - cz;
        const float dist = sqrtf(dx * dx + dz * dz);

        if (!doorOpen)
        {
            PushOutOfCircle(x, z, cx, cz, outerR, playerRadius);
            return;
        }

        if (inDoor)
            return;

        if (dist < innerR)
            KeepInsideCircle(x, z, cx, cz, innerR, playerRadius);
        else
            PushOutOfCircle(x, z, cx, cz, outerR, playerRadius);
    }

    void ResolvePineapple(float& x, float& z, float playerRadius)
    {
        ResolveRoundHouse(x, z, playerRadius,
            TownLayout::PineappleX, TownLayout::PineappleZ,
            TownLayout::PineappleInnerR, TownLayout::PineappleOuterR,
            Doors::PineapplePassable(), InPineappleDoor(x, z));
    }

    void ResolveRock(float& x, float& z, float playerRadius)
    {
        ResolveRoundHouse(x, z, playerRadius,
            TownLayout::RockX, TownLayout::RockZ,
            TownLayout::RockInnerR, TownLayout::RockOuterR,
            Doors::RockPassable(), InRockDoor(x, z));
    }

    void ResolveSquid(float& x, float& z, float playerRadius)
    {
        ResolveRoundHouse(x, z, playerRadius,
            TownLayout::SquidX, TownLayout::SquidZ,
            TownLayout::SquidInnerR, TownLayout::SquidOuterR,
            Doors::SquidPassable(), InSquidDoor(x, z));
    }

    void ResolveKrabWalls(float& x, float& z, float playerRadius)
    {
        const float left = TownLayout::KrabX - TownLayout::KrabHalfW;
        const float right = TownLayout::KrabX + TownLayout::KrabHalfW;
        const float back = TownLayout::KrabZ - TownLayout::KrabHalfD;
        const float front = TownLayout::KrabZ + TownLayout::KrabHalfD;
        const float wall = 0.22f;
        const bool inDoor = Doors::KrabPassable() && InKrabDoor(x, z);

        const Box walls[] = {
            { left, left + wall, back, front },
            { right - wall, right, back, front },
            { left, right, back, back + wall },
            { left, TownLayout::KrabX - TownLayout::KrabDoorHalf, front - wall, front },
            { TownLayout::KrabX + TownLayout::KrabDoorHalf, right, front - wall, front }
        };

        for (const Box& wallBox : walls)
        {
            if (inDoor && wallBox.minZ >= front - wall - 0.01f)
                continue;
            PushOutOfBox(x, z, wallBox, playerRadius);
        }

        if (!Doors::KrabPassable())
        {
            const Box closedDoor = {
                TownLayout::KrabX - TownLayout::KrabDoorHalf,
                TownLayout::KrabX + TownLayout::KrabDoorHalf,
                front - wall, front
            };
            PushOutOfBox(x, z, closedDoor, playerRadius);
        }
    }

    void ResolveFurniture(float& x, float& z, float playerRadius)
    {
        const Box furniture[] = {
            // Pineapple living room (couch, TV, coffee table, bookshelf)
             { TownLayout::PineappleX - 1.94f, TownLayout::PineappleX - 1.10f,
               TownLayout::PineappleZ - 0.42f, TownLayout::PineappleZ + 0.62f },
             { TownLayout::PineappleX + 1.44f, TownLayout::PineappleX + 1.80f,
               TownLayout::PineappleZ - 0.22f, TownLayout::PineappleZ + 0.42f },
             { TownLayout::PineappleX - 0.86f, TownLayout::PineappleX - 0.34f,
               TownLayout::PineappleZ - 0.20f, TownLayout::PineappleZ + 0.40f },
             { TownLayout::PineappleX - 1.68f, TownLayout::PineappleX - 1.26f,
               TownLayout::PineappleZ - 1.34f, TownLayout::PineappleZ - 0.68f },
               // Pineapple kitchen (counter and fridge)
               { TownLayout::PineappleX - 1.22f, TownLayout::PineappleX + 1.22f,
                 TownLayout::PineappleZ - 1.78f, TownLayout::PineappleZ - 1.34f },
               { TownLayout::PineappleX + 0.82f, TownLayout::PineappleX + 1.32f,
                 TownLayout::PineappleZ - 1.34f, TownLayout::PineappleZ - 0.86f },
            // Rock house bed
            { TownLayout::RockX - 0.85f, TownLayout::RockX + 0.15f,
              TownLayout::RockZ - 1.15f, TownLayout::RockZ - 0.35f },
            // Krusty Krab kitchen and cashier
            { TownLayout::KrabX - 4.20f, TownLayout::KrabX - 1.30f,
              TownLayout::KrabZ - 3.40f, TownLayout::KrabZ - 2.35f },
            { TownLayout::KrabX + 2.60f, TownLayout::KrabX + 4.20f,
              TownLayout::KrabZ + 1.70f, TownLayout::KrabZ + 2.70f },
            // Dining tables and barrel seats
            { TownLayout::KrabX - 3.80f, TownLayout::KrabX - 2.00f,
              TownLayout::KrabZ + 0.40f, TownLayout::KrabZ + 2.20f },
            { TownLayout::KrabX + 2.00f, TownLayout::KrabX + 3.80f,
              TownLayout::KrabZ + 0.40f, TownLayout::KrabZ + 2.20f },
            { TownLayout::KrabX - 3.80f, TownLayout::KrabX - 2.00f,
              TownLayout::KrabZ - 2.10f, TownLayout::KrabZ - 0.30f },
            { TownLayout::KrabX + 2.00f, TownLayout::KrabX + 3.80f,
              TownLayout::KrabZ - 2.10f, TownLayout::KrabZ - 0.30f },
            { TownLayout::KrabX - 2.50f, TownLayout::KrabX - 2.10f,
              TownLayout::KrabZ + 0.00f, TownLayout::KrabZ + 0.40f },
            { TownLayout::KrabX + 2.10f, TownLayout::KrabX + 2.50f,
              TownLayout::KrabZ + 0.00f, TownLayout::KrabZ + 0.40f }
        };

        for (const Box& box : furniture)
            PushOutOfBox(x, z, box, playerRadius);
    }

    float SquidStairHeight(float localX, float localZ)
    {
        const float twoPi = 6.2831853f;
        float angle = atan2f(localX, localZ);
        float fromStart = angle - 0.95f;
        if (fromStart < 0.0f)
            fromStart += twoPi;
        const float span = twoPi - 1.90f;
        float t = fromStart / span;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        return t * TownLayout::SquidUpperCamY;
    }
}

void Collision::ResolvePlayer(float& x, float& z)
{
    const float radius = WorldLayout::PlayerRadius;
    x = Clamp(x, WorldLayout::WorldLeft + radius, WorldLayout::WorldRight - radius);
    z = Clamp(z, WorldLayout::BackZ + radius, WorldLayout::PlayableFrontZ - radius);

    for (int i = 0; i < 4; ++i)
    {
        ResolvePineapple(x, z, radius);
        ResolveRock(x, z, radius);
        ResolveSquid(x, z, radius);
        PushOutOfCircle(x, z, -44.0f, TownLayout::StreetZ + 1.7f, 0.16f, radius);
        PushOutOfCircle(x, z, -32.0f, TownLayout::StreetZ + 1.7f, 0.16f, radius);
        PushOutOfCircle(x, z, -20.5f, TownLayout::StreetZ + 1.7f, 0.16f, radius);
        PushOutOfCircle(x, z, TownLayout::KrabX - 6.3f, TownLayout::KrabZ + 4.6f,
            0.22f, radius);
        ResolveKrabWalls(x, z, radius);
        ResolveFurniture(x, z, radius);
        x = Clamp(x, WorldLayout::WorldLeft + radius, WorldLayout::WorldRight - radius);
        z = Clamp(z, WorldLayout::BackZ + radius, WorldLayout::PlayableFrontZ - radius);
    }
}

float Collision::GroundHeight(float x, float z, float currentCamY)
{
    const float localX = x - TownLayout::SquidX;
    const float localZ = z - TownLayout::SquidZ;
    const float dist = sqrtf(localX * localX + localZ * localZ);
    if (!Doors::SquidPassable() && dist > TownLayout::SquidInnerR)
        return 0.0f;
    if (dist > TownLayout::SquidInnerR + 0.05f)
        return 0.0f;

    const bool inDoorway = localZ > 0.88f && fabsf(localX) < 0.48f;
    const bool onStairs = !inDoorway && dist >= 0.70f && dist <= 1.08f;
    const bool onLanding = localZ > -0.12f && dist < 1.08f;

    if (onStairs)
        return SquidStairHeight(localX, localZ);
    if (onLanding && currentCamY > 1.02f)
        return TownLayout::SquidUpperCamY;
    return 0.0f;
}
