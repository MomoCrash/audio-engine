 #include "Audio/Sound.h"
#include "Audio/AudioEngine.h"

#include <assert.h>
#include <iostream>
#include <valarray>

 XAPO_REGISTRATION_PROPERTIES Sound::SoundXapoProperties = {
    _GUID{static_cast<unsigned long>(rand()), static_cast<unsigned short>(rand()), static_cast<unsigned short>(rand()), "XRZDXFA"}, // GUID unique
    L"Sound",        // Nom
    L"Streaming sound player", // Description
    0, 0, // versions
    XAPO_FLAG_FRAMERATE_MUST_MATCH, // Un flag
    1, 2, // nombre min max d'entrées
    1, 2,  // Nombre min max de sorties
};

Sound::Sound(SoundDescriptor& descriptor) : CXAPOBase(&SoundXapoProperties)
{
    m_soundStream = descriptor.m_soundStream;
    m_waveformatex = m_soundStream->GetWaveFormat();
    m_descriptor = descriptor;

    HRESULT hr = AudioEngine::GetXAudioInterface()->CreateSourceVoice(&m_pSourceVoice, &m_waveformatex);
    assert(SUCCEEDED(hr));

    m_emptyBufferSize = m_waveformatex.nSamplesPerSec * (m_waveformatex.wBitsPerSample / 8.0f) * m_waveformatex.nChannels;
    m_pEmptyBuffer = static_cast<byte *>(malloc(m_emptyBufferSize));

    m_buffer.pAudioData = m_pEmptyBuffer;
    m_buffer.AudioBytes = m_emptyBufferSize;
    m_buffer.Flags = XAUDIO2_END_OF_STREAM;
    m_buffer.LoopCount = XAUDIO2_LOOP_INFINITE;

    hr = m_pSourceVoice->SubmitSourceBuffer(&m_buffer);
    assert(SUCCEEDED(hr));

    effectDescriptor.InitialState = true;
    effectDescriptor.OutputChannels = m_waveformatex.nChannels;
    effectDescriptor.pEffect = this;

    effectChain.EffectCount = 1;
    effectChain.pEffectDescriptors = &effectDescriptor;

    m_pSourceVoice->SetEffectChain(&effectChain);
    m_pSourceVoice->EnableEffect(0);
}

Sound::~Sound()
{
    m_pSourceVoice->DestroyVoice();
    free(m_pEmptyBuffer);
}

void Sound::Play()
{
     m_descriptor.playing = true;
    m_pSourceVoice->Start();
}

 void Sound::Pause() {
    m_descriptor.playing = false;
    m_pSourceVoice->Stop();
 }

 void Sound::Stop()
{
    m_descriptor.playing = false;
    m_currentFrame = m_startFrame;
    m_pSourceVoice->Stop();
}

 void Sound::SetPlayFromFrame(int32 start) {
    m_startFrame = start;
    m_currentFrame = start;
 }

 void Sound::AssignToChannel(AudioChannel &channel)
{
    XAUDIO2_SEND_DESCRIPTOR desc = {0, channel.GetXAudioVoice()};
    XAUDIO2_VOICE_SENDS voiceSends = {1, &desc};

    m_pSourceVoice->SetOutputVoices(&voiceSends);
}

HRESULT Sound::LockForProcess(UINT32 InputLockedParameterCount,
                              const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *pInputLockedParameters, UINT32 OutputLockedParameterCount,
                              const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *pOutputLockedParameters)
{
    assert(!IsLocked());
    assert(InputLockedParameterCount == 1);
    assert(OutputLockedParameterCount == 1);
    assert(pInputLockedParameters != NULL);
    assert(pOutputLockedParameters != NULL);
    assert(pInputLockedParameters[0].pFormat != NULL);
    assert(pOutputLockedParameters[0].pFormat != NULL);

    WAVEFORMATEX format =  *pInputLockedParameters[0].pFormat;

    return CXAPOBase::LockForProcess(
        InputLockedParameterCount,
        pInputLockedParameters,
        OutputLockedParameterCount,
        pOutputLockedParameters
    );
}


//THREADED !!!
void Sound::Process(UINT32 InputProcessParameterCount, const XAPO_PROCESS_BUFFER_PARAMETERS *pInputProcessParameters,
                    UINT32 OutputProcessParameterCount, XAPO_PROCESS_BUFFER_PARAMETERS *pOutputProcessParameters, BOOL IsEnabled)
{
    if (m_descriptor.reversed)
        m_soundStream->StreamInterlacedFromEnd(static_cast<char*>(pOutputProcessParameters->pBuffer), m_currentFrame, static_cast<int32>(pInputProcessParameters->ValidFrameCount));
    else
        m_soundStream->StreamInterlaced(static_cast<char*>(pOutputProcessParameters->pBuffer), m_currentFrame, static_cast<int32>(pInputProcessParameters->ValidFrameCount));

    m_currentFrame += pInputProcessParameters->ValidFrameCount;
    pOutputProcessParameters[0].ValidFrameCount = pInputProcessParameters[0].ValidFrameCount; // set destination frame count same as source
    pOutputProcessParameters[0].BufferFlags = pInputProcessParameters[0].BufferFlags;

}
