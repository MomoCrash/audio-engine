#pragma once
#include <complex>
#include <valarray>

#include "../SoundEffect.h"

using fft_arg = std::vector<std::complex<float>>;
enum class fft_dir {DIR_FWD = +1, DIR_BWD = -1};

#pragma comment(lib, "XAPOBase.lib")
class MiniEQ : public SoundEffect
{
public:

    static XAPO_REGISTRATION_PROPERTIES MiniEQProperties;

    std::vector<SoundParameters> GetParameters() override;

    MiniEQ() : SoundEffect(&MiniEQProperties)
    {
        m_bins.resize(1024);
        m_xAxis.resize(1024);
    }
    ~MiniEQ() override = default;

    std::vector<float> m_bins;
    std::vector<float> m_xAxis;

protected:
    void ProcessEffect(float const* in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;

    void Fft(fft_arg& x);


private:
    float m_low = 0;
    float m_mid = 0;
    float m_high = 0;
    
};