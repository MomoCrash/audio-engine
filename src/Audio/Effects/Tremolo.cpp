#include "Audio/Effects/Tremolo.h"

XAPO_REGISTRATION_PROPERTIES Tremolo::TremoloEffectProperties = SoundEffectProperties(L"Tremolo", L"Tremolo description");

void Tremolo::SetFrequency(float hz)
{
    if (hz < 0.1f) hz = 0.1f;
    if (hz > 20.0f) hz = 20.0f;
    m_frequency = hz;
}

void Tremolo::SetDepth(float depth)
{
    if (depth < 0.0f) depth = 0.0f;
    if (depth > 1.0f) depth = 1.0f;
    m_depth = depth;
}

void Tremolo::SetTweenType(Tweening::EasingType type)
{
    m_tweenType = type;
}

std::vector<SoundParameters> Tremolo::GetParameters()
{
    return {
            { "Frequency", ButtonStyle::KNOB, ValueType::FLOAT_32, &m_frequency, 0.1f, 20.f, true },
            { "Depth", ButtonStyle::KNOB, ValueType::FLOAT_32, &m_depth, 0.f, 1.f, true },
            {"Tween", ButtonStyle::DROPDOWN, ValueType::TWEEN_TYPE, &m_tweenType, 0.f, 30.f},
        };
}

void Tremolo::ProcessEffect(float const* in, float* out, UINT32 frames, int inChannels, int outChannels, BOOL IsEnabled)
{
    if (m_sampleRate == 0) return;

    float phaseStep = m_frequency / static_cast<float>(m_sampleRate);

    for (UINT32 i = 0; i < frames; ++i)
    {
        float t = Tweening::GetFunction(m_tweenType)(m_phase);
        float gain = 1.0f - (t * m_depth);

        for (int ch = 0; ch < outChannels; ++ch)
        {
            int inputCh = (ch < inChannels) ? ch : 0;
            out[i * outChannels + ch] = in[i * inChannels + inputCh] * gain;
        }

        m_phase += phaseStep;
        if (m_phase >= 1.0f) m_phase -= 1.0f;
    }
}