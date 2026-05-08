#pragma once
#include "pch.h"

#include <string>

class SoundStream;

using SoundDescriptorID = int32;

struct SoundDescriptor
{
    bool muted : 1 = false;
    bool playing : 1 = false;
    bool reversed = false;

    int16 playlistStart = 0;
    int16 totalDuration = 0;

    int8 channel = 0;
    std::string filePath = "";

    SoundStream* m_soundStream;

};