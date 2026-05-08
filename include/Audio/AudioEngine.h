#pragma once
#include <vector>
#include <xaudio2.h>

#include "Sound.h"
#include "SoundDescriptor.h"
#include "AudioChain/AudioMixer.h"

class Sound;

class AudioEngine
{
public:
    static constexpr int8 MaxLoadedSound {50};
    
    static SoundDescriptorID AddSound(SoundDescriptor& descriptor);
    static bool RemoveSound(SoundDescriptorID descriptorID);
    static Sound* GetSound(SoundDescriptorID id);
    static void AssignToChannel(SoundDescriptorID id, int32 channelId);

    static bool Init();
    static bool Uninit();

    //Must be called every frame
    static void Update(int32 currentTime);

    static AudioMixer& GetAudioMixer() { return Instance().m_audioMixer; }
    static IXAudio2* GetXAudioInterface() { return Instance().m_pXAudio2; }
    static std::array<Sound*, MaxLoadedSound> GetAllSounds() { return Instance().m_allSounds; }


private:
    AudioEngine();
    ~AudioEngine() = default;

    static AudioEngine& Instance()
    {
        static AudioEngine engine;
        return engine;
    }

private:
    AudioMixer m_audioMixer;
    std::array<Sound*, MaxLoadedSound> m_allSounds {};
    int32 m_soundIndex = 0;

    IXAudio2* m_pXAudio2 = nullptr;
};
