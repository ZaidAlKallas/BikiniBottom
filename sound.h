#pragma once
#include "window.h"
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

enum class Sound
{
    SFX_COIN,         
};

inline void initSounds()
{
    static bool soundsReady = false;
    if (soundsReady) return;

    mciSendStringA("open \"coin.wav\"          type mpegvideo alias sfx_coin", nullptr, 0, nullptr);

    mciSendStringA("setaudio sfx_coin volume to 450", nullptr, 0, nullptr);
    mciSendStringA("setaudio sfx_coin   volume to 650", nullptr, 0, nullptr);

    soundsReady = true;
}

inline void playSound(Sound s)
{
    initSounds();
	using enum Sound;
    switch (s)
    {
    case SFX_COIN:     mciSendStringA("play sfx_coin from 0", nullptr, 0, nullptr); break;
    }
}