#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <cstdio>

#pragma comment(lib, "winmm.lib")

namespace Audio
{
    enum class AmbientZone
    {
        UNDERWATER,
        HOUSE,
        KRUSTY_KRAB,
        SEAPORT
    };

    enum class Sfx
    {
        DOOR,
        ROCKET
    };

    inline bool initialized = false;
    inline bool muted = false;
    inline bool hasCurrentZone = false;
    inline AmbientZone currentZone = AmbientZone::UNDERWATER;
    inline bool previousMuteKey = false;

    inline const char* AmbientAlias(AmbientZone zone)
    {
        switch (zone)
        {
        case AmbientZone::UNDERWATER:  return "amb_water";
        case AmbientZone::HOUSE:       return "amb_house";
        case AmbientZone::KRUSTY_KRAB: return "amb_krusty";
        case AmbientZone::SEAPORT:     return "amb_seaport";
        }
        return "amb_water";
    }

    inline void OpenClip(const char* filename, const char* alias, int volume)
    {
        char cmd[256];
        sprintf_s(cmd, "open \"%s\" type mpegvideo alias %s", filename, alias);
        if (mciSendStringA(cmd, nullptr, 0, nullptr) != 0)
            return; // Silently skip if the file is missing

        sprintf_s(cmd, "setaudio %s volume to %d", alias, volume);
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    inline void Init()
    {
        if (initialized)
            return;

        OpenClip("ambient_water.wav", "amb_water", 240);
        OpenClip("ambient_house.wav", "amb_house", 220);
        OpenClip("ambient_krusty.wav", "amb_krusty", 260);
        OpenClip("ambient_seaport.wav", "amb_seaport", 280);
        OpenClip("door.wav", "sfx_door", 650);
        OpenClip("rocket.wav", "sfx_rocket", 750);

        initialized = true;
    }

    inline void StopAmbient()
    {
        if (!hasCurrentZone)
            return;

        char cmd[128];
        sprintf_s(cmd, "stop %s", AmbientAlias(currentZone));
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    inline void StartAmbient(AmbientZone zone)
    {
        char cmd[128];
        sprintf_s(cmd, "play %s from 0 repeat", AmbientAlias(zone));
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    inline void UpdateAmbient(AmbientZone zone)
    {
        Init();

        if (hasCurrentZone && zone == currentZone)
            return;

        if (!muted)
            StopAmbient();

        currentZone = zone;
        hasCurrentZone = true;

        if (!muted)
            StartAmbient(currentZone);
    }

    inline void PlaySfx(Sfx effect)
    {
        Init();
        if (muted)
            return;

        switch (effect)
        {
        case Sfx::DOOR:   mciSendStringA("play sfx_door from 0", nullptr, 0, nullptr);   break;
        case Sfx::ROCKET: mciSendStringA("play sfx_rocket from 0", nullptr, 0, nullptr); break;
        }
    }

    inline void HandleMuteInput(bool muteKeyDown)
    {
        Init();
        if (muteKeyDown && !previousMuteKey)
        {
            muted = !muted;
            if (muted)
                StopAmbient();
            else if (hasCurrentZone)
                StartAmbient(currentZone);
        }
        previousMuteKey = muteKeyDown;
    }

    inline bool IsMuted()
    {
        return muted;
    }
}