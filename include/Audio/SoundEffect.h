#pragma once
#include <xaudio2.h>
#include <xapo.h>
#include <xapobase.h>
#include <vector>
#include <cstring>
#include <cassert>
#include <string>


#define SoundEffectProperties(Name, Description) \
{  \
    _GUID { (unsigned long)rand(), (unsigned short)rand(), (unsigned short)rand(), "AZERTYU"}, \
    Name, \
    Description, \
    0, 0,  \
    XAPO_FLAG_FRAMERATE_MUST_MATCH, \
    1, 2,  \
    1, 2, \
};

enum ButtonStyle {

    KNOB,
    SLIDER,
    VERTICAL_SLIDER,
    PLOT,
    SLIDER_3D,
    DROPDOWN,

};
enum ValueType {

    FLOAT_32,
    FLOAT_ARRAY2,
    TWEEN_TYPE,

};

struct SoundParameters {

    std::string     name;
    ButtonStyle     buttonStyle = ButtonStyle::SLIDER;
    ValueType       valueType   = ValueType::FLOAT_32;

    void*           value       = {nullptr};
    float           minimum     = 0.0f;
    float           maximum     = 1.0f;


    bool            sameLine    = false;

    // For data type plot
    int             elementCount1= 0;
    int             elementCount2= 0;
};


class SoundEffect : public CXAPOBase
{
public:

    // HrtfDistanceDecay test;
    // HrtfDirectivity

    SoundEffect(const XAPO_REGISTRATION_PROPERTIES* props)
        : CXAPOBase(props), mInputChannels(0), m_Properties(props), mOutputChannels(0) {}
    ~SoundEffect() override = default;

    HRESULT IsInputFormatSupported(
        const WAVEFORMATEX* pOutputFormat,
        const WAVEFORMATEX* pRequestedInputFormat,
        WAVEFORMATEX** ppSupportedInputFormat) override;


    HRESULT IsOutputFormatSupported(
        const WAVEFORMATEX* pInputFormat,
        const WAVEFORMATEX* pRequestedOutputFormat,
        WAVEFORMATEX** ppSupportedOutputFormat) override;


    HRESULT LockForProcess(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) override;


    void Process(
        UINT32 InputProcessParameterCount,
        const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
        UINT32 OutputProcessParameterCount,
        XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
        BOOL IsEnabled) override;

    virtual std::vector<SoundParameters> GetParameters() = 0;

    XAPO_REGISTRATION_PROPERTIES const& GetProperties() const { return *m_Properties; }

protected:

    const XAPO_REGISTRATION_PROPERTIES* m_Properties;

    virtual void ProcessEffect(float const* in,
                           float* out,
                           UINT32 frames,
                           int inChannels,
                           int outChannels,
                           BOOL IsEnabled) = 0;

protected:
    int mInputChannels;
    int mOutputChannels;
};
