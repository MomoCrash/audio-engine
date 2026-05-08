#include "Audio/Effects/VolumeMeter.h"

#include <cmath>
#undef max

XAPO_REGISTRATION_PROPERTIES VolumeMeter::VolumeEffectProperties = SoundEffectProperties(L"Volume meter", L"A simple volume meter")

std::vector<SoundParameters> VolumeMeter::GetParameters() {
    return {};
}

void VolumeMeter::ProcessEffect(float const *in, float *out, UINT32 frames, int inChannels, int outChannels,
                            BOOL IsEnabled)
{
    m_RMS = 0;
    for (int32 i = 0; i < frames * inChannels; i++) {
        m_RMS += in[i] * in[i];
        out[i] = in[i];
    }

    m_pCurrentFrames = in;
    m_currentFramesCount = frames;

    m_RMS = std::sqrt( 1.0f/(frames * inChannels) * m_RMS);
    float db = 20.0f * std::log10(abs(m_RMS));
    if (db < 0)
        m_Db = db;
};

