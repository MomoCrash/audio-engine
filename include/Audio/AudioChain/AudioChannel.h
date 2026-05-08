#pragma once
#include "pch.h"
#include "EffectChain.h"

#include <vector>
#include <xaudio2.h>

class SoundEffect;
class VolumeMeter;

struct IXAudio2Voice;
class AudioChannel
{

public:
    virtual ~AudioChannel() = default;

    static constexpr uint32 InputFileChannel {2};
    static constexpr uint32 ChannelSampleRate {48'000};

    void SetVolume(const float volume) { m_volume = volume; }
    void SetPanning(const float panning) { m_panning = panning; }     //-1 -> left , 1 -> right, 0 -> center
    void SetMuted(const bool muted) { m_muted = muted; }
    void SetEffectEnabled(const bool effectEnabled) { m_effectEnabled = effectEnabled; }

    [[nodiscard]] float GetVolume() const { return m_volume; }
    [[nodiscard]] float GetPanning() const { return m_panning; }     //-1 -> left , 1 -> right, 0 -> center
    [[nodiscard]] bool IsMuted() const { return m_muted; }
    [[nodiscard]] bool IsEffectEnabled() const { return m_effectEnabled; }
    [[nodiscard]] EffectChain& GetEffectChain() { return m_effectChain; }

    void UpdateChannelParameters();

    virtual IXAudio2Voice* GetXAudioVoice() = 0;
    virtual bool Init() = 0;
    virtual bool Uninit() = 0;

protected:
    AudioChannel() = default;

    float m_volume = 1;
    float m_panning = 0; //-1 -> left , 1 -> right, 0 -> center
    bool m_muted = false;
    bool m_effectEnabled = true;

    EffectChain m_effectChain{30};
};
