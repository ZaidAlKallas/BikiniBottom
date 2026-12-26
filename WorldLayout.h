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
