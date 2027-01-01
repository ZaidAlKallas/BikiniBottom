#pragma once

namespace Collision
{
    void ResolvePlayer(float& x, float& z);
    float GroundHeight(float x, float z, float currentCamY);
}
