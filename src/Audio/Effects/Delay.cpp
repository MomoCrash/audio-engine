#include "Audio/Effects/Delay.h"

XAPO_REGISTRATION_PROPERTIES Delay::DelayEffectProperties = SoundEffectProperties(L"Delay", L"Delay description")

void Delay::SetDelay(float seconds)
{
    if (seconds < 0.0f) seconds = 0.0f;
    if (seconds > 5.0f) seconds = 5.0f;
    m_targetDelayTime = seconds;
}

void Delay::SetFeedback(float feedback)
{
    if (feedback < 0.0f) feedback = 0.0f;
    if (feedback > 0.99f) feedback = 0.99f;
    m_feedback = feedback;
}

void Delay::SetMix(float mix)
{
    if (mix < 0.0f) mix = 0.0f;
    if (mix > 1.0f) mix = 1.0f;
    m_mix = mix;
}

HRESULT Delay::LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    HRESULT hr = SoundEffect::LockForProcess(InputLockedParameterCount, pInputLockedParameters, OutputLockedParameterCount, pOutputLockedParameters);
    if (FAILED(hr)) return hr;

    m_sampleRate = pInputLockedParameters[0].pFormat->nSamplesPerSec;
    size_t maxBufferSize = static_cast<size_t>(m_sampleRate * 5.0f);

    m_channels.resize(mInputChannels);
    for (auto& channel : m_channels)
    {
        channel.buffer.assign(maxBufferSize, 0.0f);
        channel.writePos = 0;
    }

    return S_OK;
}

std::vector<SoundParameters> Delay::GetParameters() {
    return {
        { "Delay time", ButtonStyle::SLIDER, ValueType::FLOAT_32, &m_targetDelayTime, 0, 5 },
        { "Feedback", ButtonStyle::KNOB, ValueType::FLOAT_32, &m_feedback, 0, 0.99f, true },
        { "Mix", ButtonStyle::KNOB, ValueType::FLOAT_32, &m_mix, 0, 0.99f },
    };
}

void Delay::ProcessEffect(float const *in, float *out, UINT32 frames, int inChannels, int outChannels, BOOL IsEnabled)
{
    if (m_channels.empty() || m_channels[0].buffer.empty())
    {
        if (in != out)
            memcpy(out, in, frames * outChannels * sizeof(float));
        return;
    }

    size_t delaySamples = m_targetDelayTime * m_sampleRate;
    size_t bufferLen = m_channels[0].buffer.size();
    if (delaySamples >= bufferLen) delaySamples = bufferLen - 1;

    for (UINT32 i = 0; i < frames; ++i)
    {
        int processCount = (std::min)(inChannels, static_cast<int>(m_channels.size()));

        for (int ch = 0; ch < processCount; ++ch)
        {
            DelayLine& line = m_channels[ch];

            float input = in[i * inChannels + ch];

            size_t readPos = (line.writePos + bufferLen - delaySamples) % bufferLen;
            float delayed = line.buffer[readPos];
            float toWrite = input + (delayed * m_feedback);

            if (toWrite > 2.0f) toWrite = 2.0f;
            else if (toWrite < -2.0f) toWrite = -2.0f;

            line.buffer[line.writePos] = toWrite;
            line.writePos = (line.writePos + 1) % bufferLen;

            if (ch < outChannels)
                out[i * outChannels + ch] = (input * (1.0f - m_mix)) + (delayed * m_mix);
        }

        if (processCount == 1 && outChannels == 2)
        {
            out[i * outChannels + 1] = out[i * outChannels + 0];
        }
    }
}
