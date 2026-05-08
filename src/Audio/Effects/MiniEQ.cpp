#include "Audio/Effects/MiniEQ.h"
#include <numbers>

XAPO_REGISTRATION_PROPERTIES MiniEQ::MiniEQProperties = SoundEffectProperties(L"MiniEQ", L"A 3 bands equalizer")


std::vector<SoundParameters> MiniEQ::GetParameters() {

    float** data = new float*[2];

    data[0] = m_xAxis.data();
    data[1] = m_bins.data();

    return {
                {
                    "EQ", ButtonStyle::PLOT, ValueType::FLOAT_ARRAY2, data, 1024 / 2.0f, 70, false,
                    1024, 1024
                }
    };
}

using Complex = std::complex<float>;
void MiniEQ::ProcessEffect(float const *in, float *out, UINT32 frames, int inChannels, int outChannels, BOOL IsEnabled)
{

    constexpr int bufferSize = 1024.0f;
    //DataIn
    fft_arg x(bufferSize * inChannels);
    std::fill(x.begin(), x.end(), Complex{0,0});

    //Hann Window
    for (int i = 0; i < frames * inChannels; i++)
    {
        float multiplier = 0.5f * (1.0f - cos(2.0*std::numbers::pi*i/bufferSize * (inChannels - 1)));
        x[i] = std::complex<float>(in[i] * multiplier, 0);
    }

    //FFT function
    Fft(x);

    for (int i = 0; i < bufferSize; i++)
    {
        float binMagnitude = sqrt( x[i].real() * x[i].real() + x[i].imag() * x[i].imag());
        float binDb = 20 * std::log10(binMagnitude);
        m_bins[i] = binDb;
        m_xAxis[i] = logf(i+1) * 100.0f;
    }

    memcpy(out, in, frames * inChannels * sizeof(float));
}

void MiniEQ::Fft(fft_arg &x)
{
    // DFT
    unsigned int N = x.size(), k = N, n;
    double thetaT = 3.14159265358979323846264338328L / N;
    Complex phiT = Complex(cos(thetaT), -sin(thetaT)), T;
    while (k > 1)
    {
        n = k;
        k >>= 1;
        phiT = phiT * phiT;
        T = 1.0L;
        for (unsigned int l = 0; l < k; l++)
        {
            for (unsigned int a = l; a < N; a += n)
            {
                unsigned int b = a + k;
                Complex t = x[a] - x[b];
                x[a] += x[b];
                x[b] = t * T;
            }
            T *= phiT;
        }
    }
    // Decimate
    unsigned int m = (unsigned int)log2(N);
    for (unsigned int a = 0; a < N; a++)
    {
        unsigned int b = a;
        // Reverse bits
        b = (((b & 0xaaaaaaaa) >> 1) | ((b & 0x55555555) << 1));
        b = (((b & 0xcccccccc) >> 2) | ((b & 0x33333333) << 2));
        b = (((b & 0xf0f0f0f0) >> 4) | ((b & 0x0f0f0f0f) << 4));
        b = (((b & 0xff00ff00) >> 8) | ((b & 0x00ff00ff) << 8));
        b = ((b >> 16) | (b << 16)) >> (32 - m);
        if (b > a)
        {
            Complex t = x[a];
            x[a] = x[b];
            x[b] = t;
        }
    }
    //// Normalize (This section make it not working correctly)
    //Complex f = 1.0 / sqrt(N);
    //for (unsigned int i = 0; i < N; i++)
    //	x[i] *= f;
}

