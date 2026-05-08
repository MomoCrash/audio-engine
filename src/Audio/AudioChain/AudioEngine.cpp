#include "Audio/AudioEngine.h"
#include "Audio/Sound.h"

#include <cassert>
#include <iostream>


AudioEngine::AudioEngine()
{
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    hr = XAudio2Create(&m_pXAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR);

    XAUDIO2_DEBUG_CONFIGURATION configuration {};
    configuration.TraceMask = XAUDIO2_LOG_ERRORS | XAUDIO2_LOG_WARNINGS | XAUDIO2_LOG_INFO;
    configuration.LogFunctionName = true;
    m_pXAudio2->SetDebugConfiguration(&configuration);
    assert(SUCCEEDED(hr));

}

SoundDescriptorID AudioEngine::AddSound(SoundDescriptor &descriptor)
{
    SoundDescriptorID& id = Instance().m_soundIndex;
    Sound* s = new Sound(descriptor);
    Instance().m_allSounds[id] = s;
    id++;

    return id-1;
}

bool AudioEngine::RemoveSound(SoundDescriptorID const descriptorID)
{
    AudioEngine& instance = Instance();
    if (descriptorID >= instance.m_allSounds.size() || instance.m_allSounds[descriptorID] == nullptr)
        return false;

    delete instance.m_allSounds[descriptorID];
    instance.m_allSounds[descriptorID] = nullptr;
    return true;
}

Sound* AudioEngine::GetSound(SoundDescriptorID id) {
    AudioEngine& instance = Instance();
    return instance.m_allSounds[id];
}

void AudioEngine::AssignToChannel(SoundDescriptorID id, int32 channelId)
{
    AudioEngine& instance = Instance();
    instance.m_allSounds[id]->AssignToChannel(instance.m_audioMixer.GetSubmixChannel(channelId));
}

bool AudioEngine::Init()
{
    return Instance().m_audioMixer.Init();
}

bool AudioEngine::Uninit()
{
    for (Sound* sPtr : Instance().m_allSounds)
    {
        delete sPtr;
    }

    Instance().m_audioMixer.Uninit();
    Instance().m_pXAudio2->Release();
    return true;
}

void AudioEngine::Update(int32 const currentTime)
{
    AudioEngine& instance = Instance();
    for (int s = 0; s < instance.m_soundIndex; s++)
    {
        Sound* sPtr = instance.m_allSounds[s];
        if (sPtr == nullptr) continue;
        SoundDescriptor& descriptor = sPtr->GetDescriptor();
        
        //Start a sound
        if (currentTime >= descriptor.playlistStart && currentTime < descriptor.playlistStart + descriptor.totalDuration)
        {
            if (descriptor.playing) {

                if (currentTime == -1) {
                    sPtr->Pause();
                }

                continue;
            }
            sPtr->Play();
        }
        else if (descriptor.playing)
            sPtr->Stop();
    }
}
