#pragma once

#include "WorldLayout.h"

namespace RocketSite
{
    inline constexpr float CenterX = WorldLayout::RocketCenterX;
    inline constexpr float CenterZ = WorldLayout::CenterZ;
    inline constexpr float DeckY = -0.62f;
}

class RocketPlatform
{
public:
    void Draw(float launchElapsed = 0.0f) const;
};
