#pragma once
#include "Audio/SoundEffect.h"

#pragma comment(lib, "XAPOBase.lib")
#pragma comment(lib, "xaudio2.lib")
#include "x3daudio.h"

class AudioChannel;

class Spatializer : public SoundEffect
{
public:
    static XAPO_REGISTRATION_PROPERTIES SpatializerEffectProperties;

    Spatializer(AudioChannel* channel);
    ~Spatializer() override = default;

    X3DAUDIO_HANDLE&        Get3DAudio() { return X3DInstance; };
    X3DAUDIO_LISTENER&      GetListener() { return Listener; };
    X3DAUDIO_EMITTER&       GetEmitter() { return Emitter; };

    //IXAPO* GetXAPO() { return m_xapo; }

    float GetX() const { return m_x; }
    float GetZ() const { return m_z; }

    void SetX(float x) { m_x = x; }
    void SetZ(float z) { m_z = z; }
    void SetPosition(float x, float z) { m_x = x; m_z = z; }

    std::vector<SoundParameters> GetParameters() override;

    X3DAUDIO_DSP_SETTINGS& GetDSPSettings() { return DSPSettings; }
    AudioChannel* GetChannel() { return m_channel; }

protected:

    void ProcessEffect(float const *in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;


private:

    static inline bool                     Initialized = false;
    static inline X3DAUDIO_HANDLE          X3DInstance;
    static inline X3DAUDIO_LISTENER        Listener;

    X3DAUDIO_EMITTER Emitter = {};
    X3DAUDIO_DSP_SETTINGS DSPSettings = {};

    AudioChannel* m_channel;

    // HrtfOrientation m_orientation{ 0.0f, 0.0f, 0.0f };
    // HrtfPosition    m_position{ 1.0f, 0.0f, 0.0f };
    //
    // HrtfDistanceDecay       m_distanceDecay { NaturalDecay, 12, -10, 10, 10};
    // HrtfDirectivity         m_directivity { OmniDirectional, 0.5f};
    //
    // HrtfApoInit             m_init = { nullptr, nullptr };
    // IXAPOHrtfParameters*    _hrtfParams;
    // IXAPO*                  m_xapo;

    float m_x = 0.0f;
    float m_z = 1.0f;

};
