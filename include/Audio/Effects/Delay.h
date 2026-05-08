#pragma once
#include "Audio/SoundEffect.h"

#pragma comment(lib, "XAPOBase.lib")

class Delay : public SoundEffect
{
public:
    static XAPO_REGISTRATION_PROPERTIES DelayEffectProperties;

    Delay() : SoundEffect(&DelayEffectProperties) {}
    ~Delay() override = default;

    void SetDelay(float seconds);
    void SetFeedback(float feedback);
    void SetMix(float mix);

    STDMETHOD(LockForProcess)(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) override;

    std::vector<SoundParameters> GetParameters() override;

protected:

    void ProcessEffect(float const *in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;


private:
    struct DelayLine
    {
        std::vector<float> buffer;
        size_t writePos = 0;
    };

    std::vector<DelayLine> m_channels;

    float m_targetDelayTime = 0.5f;
    float m_feedback = 0.5f;
    float m_mix = 0.5f;
    UINT32 m_sampleRate = 44100;

};