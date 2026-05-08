#pragma once
#include <atomic>

#include "../SoundEffect.h"

#pragma comment(lib, "XAPOBase.lib")
class VolumeMeter : public SoundEffect
{
public:
    static XAPO_REGISTRATION_PROPERTIES VolumeEffectProperties;

    VolumeMeter() : SoundEffect(&VolumeEffectProperties) {}
    ~VolumeMeter() override = default;

    float GetRMS() const { return m_RMS.load(); }
    float GetDb() const { return m_Db.load(); }
    float const* GetCurrentFrameBuffer() const { return m_pCurrentFrames; }

    uint32 GetCurrentFramesCount() const { return m_currentFramesCount; }

    std::vector<SoundParameters> GetParameters() override;

protected:

    void ProcessEffect(float const* in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;

private:
    std::atomic<float> m_RMS = 0;
    std::atomic<float> m_Db = -std::numeric_limits<float>::infinity();
    float const* m_pCurrentFrames = nullptr;
    uint32 m_currentFramesCount = 0;
};