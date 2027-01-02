#pragma once

namespace Doors
{
    bool HandleInput(float playerX, float playerZ);
    void Update(float deltaTime);

    float Pineapple();
    float Rock();
    float Squid();
    float Krab();

    bool PineapplePassable();
    bool RockPassable();
    bool SquidPassable();
    bool KrabPassable();

    bool NearInteractable(float playerX, float playerZ);
    bool NearestIsOpen(float playerX, float playerZ);
}
