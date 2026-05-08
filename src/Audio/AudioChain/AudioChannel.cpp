#include "Audio/AudioChain/AudioChannel.h"
#include "Audio/AudioEngine.h"

void AudioChannel::UpdateChannelParameters()
{
    IXAudio2Voice* pVoice = GetXAudioVoice();

    float panning[InputFileChannel] {};

    if (m_panning < 0)
    {
        panning[0] = m_volume;
        panning[1] = m_volume - std::abs(m_panning);
        pVoice->SetChannelVolumes(InputFileChannel, panning, 0);
    } else if (m_panning > 0)
    {
        panning[0] = m_volume - std::abs(m_panning);
        panning[1] = m_volume;
        pVoice->SetChannelVolumes(InputFileChannel, panning, 0);
    }
    else
        pVoice->SetVolume(m_volume);


    for (int e = 0; e < m_effectChain.GetEffectCount(); e++)
        m_effectEnabled ? pVoice->EnableEffect(e) : pVoice->DisableEffect(e);

    if (m_muted) pVoice->SetVolume(0);

    pVoice->SetEffectChain(&m_effectChain.GetXAudioEffectChain());
}