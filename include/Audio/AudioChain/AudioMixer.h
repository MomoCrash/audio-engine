#pragma once
#include <array>

#include "MasteringChannel.h"
#include "pch.h"
#include "SubmixChannel.h"

class AudioMixer
{
public:
    AudioMixer() = default;
    ~AudioMixer() = default;

    static constexpr int8 SubmixChannelAmount {11};

    bool Init();
    bool Uninit();

    MasteringChannel& GetMasterChannel() { return m_masterChannel; }
    SubmixChannel& GetSubmixChannel(const int32 channelID) { return m_submixChannel[channelID]; }

private:
    MasteringChannel m_masterChannel;
    std::array<SubmixChannel, SubmixChannelAmount> m_submixChannel;
};