#pragma once
#include "AudioChannel.h"

struct IXAudio2SubmixVoice;
class SubmixChannel : public AudioChannel
{
public:
    //TODO constructor
    SubmixChannel() = default;
    ~SubmixChannel() override = default;

    IXAudio2Voice *GetXAudioVoice() override;

    bool Init() override;
    bool Uninit() override;

private:
    IXAudio2SubmixVoice* m_pSubmixVoice;
};