#include "Audio/Effects/Spatializer.h"

#include <cmath>

#include "Audio/AudioEngine.h"

XAPO_REGISTRATION_PROPERTIES Spatializer::SpatializerEffectProperties = SoundEffectProperties(L"Spatializer", L"Spatializer description")

Spatializer::Spatializer(AudioChannel* channel) : SoundEffect(&SpatializerEffectProperties) {

    // m_init = {};
    // m_init.directivity = &m_directivity;
    // m_init.distanceDecay = &m_distanceDecay;
    //
    // auto hr = CreateHrtfApo(&m_init, &m_xapo);
    // assert(SUCCEEDED(hr));
    //
    // hr = m_xapo->QueryInterface(__uuidof(IXAPOHrtfParameters), reinterpret_cast<void**>(&_hrtfParams));
    // assert(SUCCEEDED(hr));
    //
    // hr = _hrtfParams->SetEnvironment(HrtfEnvironment::Small);
    // assert(SUCCEEDED(hr));
    //
    // hr = _hrtfParams->SetSourcePosition(&m_position);
    // assert(SUCCEEDED(hr));

    IXAudio2MasteringVoice * pMaster = AudioEngine::GetAudioMixer().GetMasterChannel().GetXAudio2MasteringVoice();
    if (!Initialized) {
        DWORD dwChannelMask;
        pMaster->GetChannelMask( &dwChannelMask );

        HRESULT hr = X3DAudioInitialize( dwChannelMask, X3DAUDIO_SPEED_OF_SOUND, X3DInstance );
        assert(SUCCEEDED(hr));

        Listener.OrientFront    = { 0.f, 0.f, 1.f };
        Listener.OrientTop      = { 0.f, 1.f, 0.f };
        Listener.Position       = {0.0f, 0.0f, 0.0f };
        Listener.pCone = nullptr;

        Initialized = true;
    }

    XAUDIO2_VOICE_DETAILS detailsMaster = {};
    XAUDIO2_VOICE_DETAILS detailsSource = {};

    pMaster->GetVoiceDetails(&detailsMaster);
    channel->GetXAudioVoice()->GetVoiceDetails(&detailsSource);

    FLOAT32 * matrix = new FLOAT32[detailsSource.InputChannels * detailsMaster.InputChannels];
    memset(matrix, 0, sizeof(FLOAT32) * detailsSource.InputChannels * detailsMaster.InputChannels);

    DSPSettings.SrcChannelCount = detailsSource.InputChannels;
    DSPSettings.DstChannelCount = detailsMaster.InputChannels;
    DSPSettings.pDelayTimes     = nullptr;
    DSPSettings.pMatrixCoefficients = matrix;

    Emitter = {};

    Emitter.OrientFront     = { 0.0f, 0.0f, -1.0f };
    Emitter.OrientTop       = { 0.0f, 1.0f, 0.0f };
    Emitter.Position        = { 0.0f, 0.0f, 0.0f };
    Emitter.InnerRadius = 2.0f;
    Emitter.InnerRadiusAngle = X3DAUDIO_PI / 4.0f;
    Emitter.CurveDistanceScaler = 1.0f;
    Emitter.DopplerScaler = 1.0f;
    Emitter.ChannelRadius = 10.f;
    Emitter.ChannelCount = detailsSource.InputChannels;
    Emitter.pCone = nullptr;

    if (Emitter.ChannelCount > 1) {
        FLOAT32* azimuths = new FLOAT32[Emitter.ChannelCount];
        memset(azimuths, 0, sizeof(FLOAT32) * Emitter.ChannelCount);

        Emitter.pChannelAzimuths = azimuths;
    }

    X3DAudioCalculate(Get3DAudio(), &GetListener(), &GetEmitter(),
        X3DAUDIO_CALCULATE_MATRIX, &GetDSPSettings() );

}

std::vector<SoundParameters> Spatializer::GetParameters() {
    float** values = new float*[3];
    values[0] = &Emitter.Position.x;
    values[1] = &Emitter.Position.y;
    values[2] = &Emitter.Position.z;

    return {
        {"3D Spatializer", ButtonStyle::SLIDER_3D, ValueType::FLOAT_32, values, -50, 50 }
    };
}

void Spatializer::ProcessEffect(float const *in, float *out, UINT32 frames, int inChannels, int outChannels, BOOL IsEnabled)
{
    memcpy(out, in, frames * outChannels * sizeof(float));
}
