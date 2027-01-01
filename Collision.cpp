#include "Collision.h"
#include "WorldLayout.h"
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

    bool InPineappleDoor(float x, float z)
    {
        return fabsf(x - TownLayout::PineappleX) <= TownLayout::PineappleDoorHalf &&
            z >= TownLayout::PineappleZ - 0.15f &&
            z <= TownLayout::PineappleZ + TownLayout::PineappleOuterR + 0.85f;
    }

    bool InKrabDoor(float x, float z)
    {
        const float front = TownLayout::KrabZ + TownLayout::KrabHalfD;
        return fabsf(x - TownLayout::KrabX) <= TownLayout::KrabDoorHalf &&
            z >= front - 0.55f &&
            z <= front + 0.95f;
    }

    void ResolvePineapple(float& x, float& z, float playerRadius)
    {
        const float dx = x - TownLayout::PineappleX;
        const float dz = z - TownLayout::PineappleZ;
        const float dist = sqrtf(dx * dx + dz * dz);
        if (InPineappleDoor(x, z))
            return;

        if (dist < TownLayout::PineappleInnerR)
            KeepInsideCircle(x, z, TownLayout::PineappleX, TownLayout::PineappleZ,
                TownLayout::PineappleInnerR, playerRadius);
        else
            PushOutOfCircle(x, z, TownLayout::PineappleX, TownLayout::PineappleZ,
                TownLayout::PineappleOuterR, playerRadius);
    }

    void ResolveKrabWalls(float& x, float& z, float playerRadius)
    {
        const float left = TownLayout::KrabX - TownLayout::KrabHalfW;
        const float right = TownLayout::KrabX + TownLayout::KrabHalfW;
        const float back = TownLayout::KrabZ - TownLayout::KrabHalfD;
        const float front = TownLayout::KrabZ + TownLayout::KrabHalfD;
        const float wall = 0.22f;
        const bool inDoor = InKrabDoor(x, z);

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
    }

    void ResolveFurniture(float& x, float& z, float playerRadius)
    {
        const Box furniture[] = {
            // Pineapple living room
            { TownLayout::PineappleX - 1.55f, TownLayout::PineappleX - 0.55f,
              TownLayout::PineappleZ - 0.55f, TownLayout::PineappleZ + 0.55f },
            { TownLayout::PineappleX + 0.85f, TownLayout::PineappleX + 1.45f,
              TownLayout::PineappleZ - 0.42f, TownLayout::PineappleZ + 0.42f },
            { TownLayout::PineappleX - 0.42f, TownLayout::PineappleX + 0.42f,
              TownLayout::PineappleZ - 0.42f, TownLayout::PineappleZ + 0.42f },
            // Pineapple kitchen
            { TownLayout::PineappleX - 1.45f, TownLayout::PineappleX + 1.45f,
              TownLayout::PineappleZ - 1.78f, TownLayout::PineappleZ - 1.28f },
            { TownLayout::PineappleX + 0.85f, TownLayout::PineappleX + 1.45f,
              TownLayout::PineappleZ - 1.28f, TownLayout::PineappleZ - 0.72f },
            // Krusty Krab cashier and kitchen
            { TownLayout::KrabX - 1.40f, TownLayout::KrabX + 1.40f,
              TownLayout::KrabZ + 1.35f, TownLayout::KrabZ + 2.05f },
            { TownLayout::KrabX - 3.9f, TownLayout::KrabX + 3.9f,
              TownLayout::KrabZ - 3.35f, TownLayout::KrabZ - 2.35f },
            { TownLayout::KrabX - 1.15f, TownLayout::KrabX + 1.15f,
              TownLayout::KrabZ - 2.35f, TownLayout::KrabZ - 1.55f },
            // Dining tables
            { TownLayout::KrabX - 3.70f, TownLayout::KrabX - 2.40f,
              TownLayout::KrabZ - 0.75f, TownLayout::KrabZ + 0.75f },
            { TownLayout::KrabX + 2.40f, TownLayout::KrabX + 3.70f,
              TownLayout::KrabZ - 0.75f, TownLayout::KrabZ + 0.75f },
            { TownLayout::KrabX - 3.70f, TownLayout::KrabX - 2.40f,
              TownLayout::KrabZ - 2.10f, TownLayout::KrabZ - 0.60f },
            { TownLayout::KrabX + 2.40f, TownLayout::KrabX + 3.70f,
              TownLayout::KrabZ - 2.10f, TownLayout::KrabZ - 0.60f }
        };

        for (const Box& box : furniture)
            PushOutOfBox(x, z, box, playerRadius);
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
        PushOutOfCircle(x, z, TownLayout::RockX, TownLayout::RockZ,
            TownLayout::RockRadius, radius);
        PushOutOfCircle(x, z, TownLayout::SquidX, TownLayout::SquidZ,
            TownLayout::SquidRadius, radius);
        PushOutOfCircle(x, z, TownLayout::ChumX, TownLayout::ChumZ,
            TownLayout::ChumRadius, radius);
        ResolveKrabWalls(x, z, radius);
        ResolveFurniture(x, z, radius);
        x = Clamp(x, WorldLayout::WorldLeft + radius, WorldLayout::WorldRight - radius);
        z = Clamp(z, WorldLayout::BackZ + radius, WorldLayout::PlayableFrontZ - radius);
    }
}
