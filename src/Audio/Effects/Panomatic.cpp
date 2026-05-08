#include "Audio/Effects/Panomatic.h"

XAPO_REGISTRATION_PROPERTIES Panomatic::PanomaticEffectProperties = SoundEffectProperties(L"Panomatic", L"Panomatic panning automation");

void Panomatic::ProcessEffect(float const* in, float* out, UINT32 frames, int inChannels, int outChannels, BOOL IsEnabled)
{
    float leftGain = (1.0f - panning) * 0.5f * volume;
    float rightGain = (1.0f + panning) * 0.5f * volume;

    if (inChannels == 1 && outChannels == 2)
    {
        for (UINT32 i = 0; i < frames; ++i)
        {
            float s = in[i];
            out[2 * i]     = s * leftGain;
            out[2 * i + 1] = s * rightGain;
        }
    }
    else if (inChannels == 2 && outChannels == 2)
    {
        for (UINT32 i = 0; i < frames; ++i)
        {
            float l = in[2 * i];
            float r = in[2 * i + 1];
            out[2 * i]     = l * leftGain;
            out[2 * i + 1] = r * rightGain;
        }
    }
    else if (inChannels == 2 && outChannels == 1)
    {
        for (UINT32 i = 0; i < frames; ++i)
        {
            float l = in[2 * i];
            float r = in[2 * i + 1];
            out[i] = 0.5f * (l + r) * volume;
        }
    }
    else if (inChannels == 1 && outChannels == 1)
    {
        for (UINT32 i = 0; i < frames; ++i)
        {
            out[i] = in[i] * volume;
        }
    }
}

std::vector<SoundParameters> Panomatic::GetParameters() {
    return {
        {"Volume", SLIDER, FLOAT_32, &volume, 0, 1, true},
        {"Panning", KNOB, FLOAT_32, &panning, -1, 1},

    };
}
