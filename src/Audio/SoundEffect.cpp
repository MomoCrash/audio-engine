#include "Audio/SoundEffect.h"

#include <hrtfapoapi.h>

HRESULT SoundEffect::IsInputFormatSupported(const WAVEFORMATEX* pOutputFormat,
                                            const WAVEFORMATEX* pRequestedInputFormat, WAVEFORMATEX** ppSupportedInputFormat)
{
    if (!pRequestedInputFormat) return E_POINTER;

    if (pRequestedInputFormat->wFormatTag == WAVE_FORMAT_IEEE_FLOAT &&
        pRequestedInputFormat->wBitsPerSample == 32 &&
        (pRequestedInputFormat->nChannels == 1 || pRequestedInputFormat->nChannels == 2))
    {
        if (ppSupportedInputFormat) *ppSupportedInputFormat = nullptr;
        return S_OK;
    }
    return S_FALSE;
}

HRESULT SoundEffect::IsOutputFormatSupported(const WAVEFORMATEX* pInputFormat,
    const WAVEFORMATEX* pRequestedOutputFormat, WAVEFORMATEX** ppSupportedOutputFormat)
{
    if (!pRequestedOutputFormat) return E_POINTER;

    if (pRequestedOutputFormat->wFormatTag == WAVE_FORMAT_IEEE_FLOAT &&
        pRequestedOutputFormat->wBitsPerSample == 32 &&
        (pRequestedOutputFormat->nChannels == 1 || pRequestedOutputFormat->nChannels == 2))
    {
        if (ppSupportedOutputFormat) *ppSupportedOutputFormat = nullptr;
        return S_OK;
    }
    return S_FALSE;
}

HRESULT SoundEffect::LockForProcess(UINT32 uint32,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 uint33,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    if (!pInputLockedParameters || !pOutputLockedParameters) return E_POINTER;

    const WAVEFORMATEX* inFmt = pInputLockedParameters[0].pFormat;
    const WAVEFORMATEX* outFmt = pOutputLockedParameters[0].pFormat;
    if (!inFmt || !outFmt) return E_FAIL;

    mInputChannels = static_cast<int>(inFmt->nChannels);
    mOutputChannels = static_cast<int>(outFmt->nChannels);

    //if (inFmt->wFormatTag != WAVE_FORMAT_IEEE_FLOAT || inFmt->wBitsPerSample != 32) return E_FAIL;
    //if (outFmt->wFormatTag != WAVE_FORMAT_IEEE_FLOAT || outFmt->wBitsPerSample != 32) return E_FAIL;

    return S_OK;
}

void SoundEffect::Process(UINT32, const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters, UINT32,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters, BOOL IsEnabled)
{
    if (!pInputProcessParameters || !pOutputProcessParameters) return;

    const XAPO_PROCESS_BUFFER_PARAMETERS& inBuf = pInputProcessParameters[0];
    XAPO_PROCESS_BUFFER_PARAMETERS& outBuf = pOutputProcessParameters[0];

    UINT32 frames = inBuf.ValidFrameCount;
    float const* inPtr = static_cast<float const*>(inBuf.pBuffer);
    float* outPtr = static_cast<float*>(outBuf.pBuffer);

    if (!inPtr || !outPtr || frames == 0)
        return;

    std::vector<float> temp;
    bool needCopy = (inPtr == outPtr) || (mInputChannels != mOutputChannels);
    if (needCopy)
    {
        temp.resize(static_cast<size_t>(frames) * static_cast<size_t>(mInputChannels));
        std::memcpy(temp.data(), inPtr, temp.size() * sizeof(float));
        inPtr = temp.data();
    }

    if (!IsEnabled)
    {
        if (inPtr != outPtr)
        {
            size_t samples = static_cast<size_t>(frames) * static_cast<size_t>(mOutputChannels);
            std::memcpy(outPtr, inPtr, samples * sizeof(float));
        }
        return;
    }

    if (pInputProcessParameters->BufferFlags == XAPO_BUFFER_VALID)
    {
        ProcessEffect(inPtr, outPtr, frames, mInputChannels, mOutputChannels, IsEnabled);
    }

    pOutputProcessParameters->BufferFlags = pInputProcessParameters->BufferFlags;
    pOutputProcessParameters->ValidFrameCount = pInputProcessParameters->ValidFrameCount;

}