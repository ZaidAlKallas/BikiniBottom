#pragma once
#include <cmath>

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

    inline constexpr float FenceInset = 0.18f;
    inline constexpr float FenceGateHalf = 1.20f;
    inline constexpr float FenceHalfThickness = 0.07f;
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

// Shared access geometry so stairs, platforms, railings, and player height stay aligned.
namespace AccessLayout
{
    inline constexpr float ParkShiftX =
        WorldLayout::WaterParkCenterX - OldLayout::WaterParkCenterX;
    inline constexpr float PortShiftX =
        WorldLayout::SeaportCenterX - OldLayout::SeaportCenterX;
    inline constexpr float CameraLift = 0.0f - WorldLayout::VisibleFloorY;
    inline constexpr float FloorTop = WorldLayout::VisibleFloorY;
    inline constexpr float PromenadeTop = -0.52f;
    inline constexpr float DockTop = -0.18f;
    inline constexpr float SlideDeckTop = 3.48f;
    inline constexpr float SlideDeckY = 3.34f;

    inline constexpr float GateHalfWidth = WorldLayout::FenceGateHalf - 0.12f;
    inline constexpr float StairZ0 = WorldLayout::CenterZ - GateHalfWidth;
    inline constexpr float StairZ1 = WorldLayout::CenterZ + GateHalfWidth;

    inline constexpr float ParkGateOldX =
        OldLayout::WaterParkLeft + WorldLayout::FenceInset;
    inline constexpr int ParkStepCount = 4;
    inline constexpr float ParkStepRun = 0.26f;
    inline constexpr float ParkStairOuterOldX =
        ParkGateOldX - ParkStepCount * ParkStepRun;
    inline constexpr float ParkStairInnerOldX = ParkGateOldX;

    inline constexpr float PortGateOldX =
        OldLayout::SeaportLeft + WorldLayout::FenceInset;
    inline constexpr int PortStepCount = 6;
    inline constexpr float PortStepRun = 0.26f;
    inline constexpr float PortStairOuterOldX =
        PortGateOldX - PortStepCount * PortStepRun;
    inline constexpr float PortStairInnerOldX = PortGateOldX;
    inline constexpr float PortDockOldX0 = PortGateOldX;
    inline constexpr float PortDockOldX1 = 36.0f;
    inline constexpr float PortDockOldZ0 = WorldLayout::CenterZ - 0.70f;
    inline constexpr float PortDockOldZ1 = WorldLayout::CenterZ + 0.70f;

    inline constexpr float SlideStairLeftOld = 12.98f;
    inline constexpr float SlideStairRightOld = 13.86f;
    inline constexpr int SlideStepCount = 16;
    inline constexpr float SlideStepRun = 0.30f;
    inline constexpr float SlideStairTopZ = -0.50f;
    inline constexpr float SlideStairBottomZ =
        SlideStairTopZ - SlideStepCount * SlideStepRun;
    inline constexpr float SlideDeckOldX0 = 12.86f;
    inline constexpr float SlideDeckOldX1 = 14.08f;
    inline constexpr float SlideDeckOldZ0 = -0.50f;
    inline constexpr float SlideDeckOldZ1 = 0.68f;
    inline constexpr float SlideEntryOldX0 = 13.52f;
    inline constexpr float SlideEntryOldX1 = 14.08f;
    inline constexpr float SlideEntryOldZ0 = -0.22f;
    inline constexpr float SlideEntryOldZ1 = 0.28f;

    inline float CameraYOn(float surfaceY)
    {
        return surfaceY + CameraLift;
    }

    inline void SlidePointOld(float t, float& x, float& y, float& z)
    {
        x = 14.0f + 5.0f * t;
        y = 3.6f - 3.85f * t + 0.2f * sinf(t * 2.0f * 3.14159265f);
        z = 0.0f - 5.2f * t + 1.15f * sinf(t * 2.0f * 3.14159265f);
    }

    inline void SlidePointWorld(float t, float& x, float& y, float& z)
    {
        SlidePointOld(t, x, y, z);
        x += ParkShiftX;
    }
}
