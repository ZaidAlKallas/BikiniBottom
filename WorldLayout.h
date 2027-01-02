#pragma once

namespace WorldLayout
{
    inline constexpr float OriginalSectionSize = 20.0f;
    inline constexpr float OriginalSectionHalf = OriginalSectionSize * 0.5f;
    inline constexpr float SectionGap = 4.0f;
    inline constexpr float FloorY = -1.02f;
    inline constexpr float VisibleFloorY = -0.96f;
    inline constexpr float CenterZ = -8.0f;

    // Split the floor at the crate (x = 0) into two equal halves.
    // The right half holds three original sections plus two 4-unit gaps.
    inline constexpr float CrateSplitX = 0.0f;
    inline constexpr float HalfWidth =
        3.0f * OriginalSectionSize + 2.0f * SectionGap;
    inline constexpr float MidX = CrateSplitX;
    inline constexpr float WorldLeft = MidX - HalfWidth;
    inline constexpr float WorldRight = MidX + HalfWidth;
    inline constexpr float BackZ = CenterZ - OriginalSectionHalf;
    inline constexpr float FrontZ = CenterZ + OriginalSectionHalf;
    inline constexpr float SectionHalfZ = OriginalSectionHalf;

    inline constexpr float RightSectionWidth = OriginalSectionSize;
    inline constexpr float RightSectionHalfX = OriginalSectionHalf;
    inline constexpr float ObjectScale = 1.0f;

    inline constexpr float RocketLeft = MidX;
    inline constexpr float RocketRight = RocketLeft + RightSectionWidth;
    inline constexpr float RocketCenterX = (RocketLeft + RocketRight) * 0.5f;

    inline constexpr float WaterParkLeft = RocketRight + SectionGap;
    inline constexpr float WaterParkRight = WaterParkLeft + RightSectionWidth;
    inline constexpr float WaterParkCenterX = (WaterParkLeft + WaterParkRight) * 0.5f;

    inline constexpr float SeaportLeft = WaterParkRight + SectionGap;
    inline constexpr float SeaportRight = SeaportLeft + RightSectionWidth;
    inline constexpr float SeaportCenterX = (SeaportLeft + SeaportRight) * 0.5f;

    inline constexpr float PlayableFrontZ = 7.2f;
    inline constexpr float PlayerRadius = 0.38f;
}

// Bikini Bottom town on the left half: Conch Street, plaza, and restaurants.
namespace TownLayout
{
    inline constexpr float StreetZ = -3.15f;
    inline constexpr float StreetHalfWidth = 1.35f;

    inline constexpr float PineappleX = -38.0f;
    inline constexpr float PineappleZ = -10.6f;
    inline constexpr float PineappleRadiusXZ = 3.25f;
    inline constexpr float PineappleRadiusY = 3.55f;
    inline constexpr float PineappleCenterY = 2.20f;
    inline constexpr float PineappleOuterR = 3.05f;
    inline constexpr float PineappleInnerR = 2.25f;
    inline constexpr float PineappleWallHeight = 2.85f;
    inline constexpr float PineappleDoorHalf = 0.74f;

    inline constexpr float RockX = -26.2f;
    inline constexpr float RockZ = -10.7f;
    inline constexpr float RockRadius = 2.45f;
    inline constexpr float RockOuterR = 2.22f;
    inline constexpr float RockInnerR = 1.78f;
    inline constexpr float RockDoorHalf = 0.88f;

    inline constexpr float SquidX = -50.2f;
    inline constexpr float SquidZ = -10.6f;
    inline constexpr float SquidRadius = 2.35f;
    inline constexpr float SquidOuterR = 1.74f;
    inline constexpr float SquidInnerR = 1.46f;
    inline constexpr float SquidDoorHalf = 0.52f;
    inline constexpr float SquidUpperCamY = 1.39f;

    inline constexpr float KrabX = -12.4f;
    inline constexpr float KrabZ = -12.4f;
    inline constexpr float KrabHalfW = 4.90f;
    inline constexpr float KrabHalfD = 3.75f;
    inline constexpr float KrabDoorHalf = 0.92f;

    inline constexpr float PlazaX = -12.4f;
    inline constexpr float PlazaZ = -5.4f;

    inline constexpr float ChumX = -22.6f;
    inline constexpr float ChumZ = -6.1f;
    inline constexpr float ChumRadius = 1.85f;

    inline constexpr float SpawnX = -38.0f;
    inline constexpr float SpawnZ = -2.4f;
}

// Original object coordinates, kept so each zone can be moved into its new section.
namespace OldLayout
{
    inline constexpr float RocketCenterX = 2.5f;
    inline constexpr float WaterParkCenterX = 22.5f;
    inline constexpr float SeaportCenterX = 42.5f;
    inline constexpr float SectionHalf = 10.0f;
    inline constexpr float WaterParkLeft = WaterParkCenterX - SectionHalf;
    inline constexpr float WaterParkRight = WaterParkCenterX + SectionHalf;
    inline constexpr float SeaportLeft = SeaportCenterX - SectionHalf;
    inline constexpr float SeaportRight = SeaportCenterX + SectionHalf;
}
