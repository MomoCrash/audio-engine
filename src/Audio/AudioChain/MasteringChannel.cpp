#include "Audio/AudioChain/MasteringChannel.h"
#include "Audio/AudioEngine.h"

#include <cassert>

IXAudio2Voice* MasteringChannel::GetXAudioVoice()
{
    return m_pMasteringVoice;
}

bool MasteringChannel::Init()
{
    HRESULT hr = AudioEngine::GetXAudioInterface()->CreateMasteringVoice(&m_pMasteringVoice, 2, 0, 0, 0, &m_effectChain.GetXAudioEffectChain(), AudioCategory_GameEffects);
    assert(SUCCEEDED(hr));

    return true;
}

bool MasteringChannel::Uninit()
{
    m_pMasteringVoice->DestroyVoice();
    return true;
}
