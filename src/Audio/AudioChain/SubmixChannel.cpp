#include "Audio/AudioChain/SubmixChannel.h"
#include "Audio/AudioEngine.h"
#include "Audio/Effects/VolumeMeter.h"

#include <assert.h>

IXAudio2Voice * SubmixChannel::GetXAudioVoice()
{
    return m_pSubmixVoice;
}

bool SubmixChannel::Init()
{
    HRESULT hr = AudioEngine::GetXAudioInterface()->CreateSubmixVoice(&m_pSubmixVoice, InputFileChannel, ChannelSampleRate);
    assert(SUCCEEDED(hr));

    m_pSubmixVoice->SetEffectChain(&m_effectChain.GetXAudioEffectChain());

    return true;
}

bool SubmixChannel::Uninit()
{
    //m_pSubmixVoice->DestroyVoice();
    return true;
}
