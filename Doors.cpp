#include "Doors.h"
#include "WorldLayout.h"
#include <cmath>

extern bool isClicked;

namespace
{
    struct Door
    {
        float x;
        float z;
        float amount;
        bool open;
    };

    Door doors[4] = {
        { TownLayout::PineappleX, TownLayout::PineappleZ + TownLayout::PineappleOuterR, 0.0f, false },
        { TownLayout::RockX, TownLayout::RockZ + TownLayout::RockRadius, 0.0f, false },
        { TownLayout::SquidX, TownLayout::SquidZ + TownLayout::SquidOuterR, 0.0f, false },
        { TownLayout::KrabX, TownLayout::KrabZ + TownLayout::KrabHalfD, 0.0f, false }
    };

    bool previousOpenKey = false;
    const float InteractRange = 3.35f;
    const float PassableAmount = 0.70f;

    int NearestDoor(float playerX, float playerZ)
    {
        int best = -1;
        float bestDist = InteractRange;
        for (int i = 0; i < 4; ++i)
        {
            const float dx = playerX - doors[i].x;
            const float dz = playerZ - doors[i].z;
            const float dist = sqrtf(dx * dx + dz * dz);
            if (dist < bestDist)
            {
                bestDist = dist;
                best = i;
            }
        }
        return best;
    }
}

bool Doors::HandleInput(float playerX, float playerZ)
{
    bool toggled = false;
    const bool openKey = isClicked;
    if (openKey && !previousOpenKey)
    {
        const int index = NearestDoor(playerX, playerZ);
        if (index >= 0)
        {
            doors[index].open = !doors[index].open;
            toggled = true;
        }
    }
    previousOpenKey = openKey;
    return toggled;
}

void Doors::Update(float deltaTime)
{
    const float speed = 1.65f;
    for (int i = 0; i < 4; ++i)
    {
        const float target = doors[i].open ? 1.0f : 0.0f;
        if (doors[i].amount < target)
        {
            doors[i].amount += speed * deltaTime;
            if (doors[i].amount > target)
                doors[i].amount = target;
        }
        else if (doors[i].amount > target)
        {
            doors[i].amount -= speed * deltaTime;
            if (doors[i].amount < target)
                doors[i].amount = target;
        }
    }
}

float Doors::Pineapple() { return doors[0].amount; }
float Doors::Rock() { return doors[1].amount; }
float Doors::Squid() { return doors[2].amount; }
float Doors::Krab() { return doors[3].amount; }

bool Doors::PineapplePassable() { return doors[0].amount >= PassableAmount; }
bool Doors::RockPassable() { return doors[1].amount >= PassableAmount; }
bool Doors::SquidPassable() { return doors[2].amount >= PassableAmount; }
bool Doors::KrabPassable() { return doors[3].amount >= PassableAmount; }

bool Doors::NearInteractable(float playerX, float playerZ)
{
    return NearestDoor(playerX, playerZ) >= 0;
}

bool Doors::NearestIsOpen(float playerX, float playerZ)
{
    const int index = NearestDoor(playerX, playerZ);
    return index >= 0 && doors[index].open;
}
