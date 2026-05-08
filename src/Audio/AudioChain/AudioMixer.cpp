#include "Audio/AudioChain/AudioMixer.h"

bool AudioMixer::Init()
{
    bool success = true;
    success |= m_masterChannel.Init();
    for (AudioChannel& channel : m_submixChannel)
        success |= channel.Init();

    return success;
}

bool AudioMixer::Uninit()
{
    bool success = true;
    for (AudioChannel& channel : m_submixChannel)
        success |= channel.Uninit();

    success |= m_masterChannel.Uninit();
    return success;
}
