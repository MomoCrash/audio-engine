#pragma once
#include "AudioChannel.h"

struct IXAudio2MasteringVoice;
class MasteringChannel : public AudioChannel
{
public:
    //TODO constructor
    MasteringChannel() = default;
    ~MasteringChannel() override = default;

    IXAudio2Voice *GetXAudioVoice() override;
    IXAudio2MasteringVoice * GetXAudio2MasteringVoice() { return m_pMasteringVoice; };

    bool Init() override;
    bool Uninit() override;
private:
    IXAudio2MasteringVoice* m_pMasteringVoice = nullptr;
};
