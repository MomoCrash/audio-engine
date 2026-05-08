#pragma once
#include "Audio/SoundEffect.h"
#include "Utils/Tweens.h"

#pragma comment(lib, "XAPOBase.lib")

class Tremolo : public SoundEffect
{
public:
    static XAPO_REGISTRATION_PROPERTIES TremoloEffectProperties;

    Tremolo() : SoundEffect(&TremoloEffectProperties) {}
    ~Tremolo() override = default;

    void SetFrequency(float hz);
    void SetDepth(float depth);
    void SetTweenType(Tweening::EasingType type);

    std::vector<SoundParameters> GetParameters() override;


protected:
    void ProcessEffect(float const* in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;

private:
    float m_frequency = 2.0f;
    float m_depth = 1.0f;
    float m_phase = 0.0f;

    UINT32 m_sampleRate = 44100;
    
    Tweening::EasingType m_tweenType = Tweening::EasingType::EaseInOutSine;
};