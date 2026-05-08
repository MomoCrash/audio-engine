#pragma once
#include <atomic>
#include <xapobase.h>
#include <xaudio2.h>

#include "pch.h"
#include "SoundDescriptor.h"
#include "SoundStream.h"

class AudioChannel;
struct IXAudio2SourceVoice;
#pragma comment(lib, "XAPOBase.lib")
class  Sound : public CXAPOBase
{
public:

    static XAPO_REGISTRATION_PROPERTIES SoundXapoProperties;

    Sound(SoundDescriptor& descriptor);
    ~Sound() override;

    STDMETHOD(LockForProcess)(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) override;

    STDMETHOD_(void, Process)(
        UINT32 InputProcessParameterCount,
        const XAPO_PROCESS_BUFFER_PARAMETERS *pInputProcessParameters,
        UINT32 OutputProcessParameterCount, XAPO_PROCESS_BUFFER_PARAMETERS *pOutputProcessParameters,
        BOOL IsEnabled) override;

    SoundDescriptor& GetDescriptor() { return m_descriptor; }

    void Play();
    void Pause();
    void Stop();
    void SetPlayFromFrame(int32 start);
    void AssignToChannel(AudioChannel& channel);

private:
    SoundDescriptor m_descriptor ;
    SoundStream* m_soundStream;

    //XAudio Object
    IXAudio2SourceVoice* m_pSourceVoice = nullptr;
    XAUDIO2_BUFFER m_buffer {};
    byte* m_pEmptyBuffer;
    int32 m_emptyBufferSize;

    //temp for debugging
    WAVEFORMATEX m_waveformatex {};
    XAUDIO2_EFFECT_DESCRIPTOR effectDescriptor {};
    XAUDIO2_EFFECT_CHAIN effectChain {};
    int32 m_currentFrame    = 0;
    int32 m_startFrame      = 0;
};
