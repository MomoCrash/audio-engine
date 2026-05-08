#pragma once
#include "../SoundEffect.h"

#pragma comment(lib, "XAPOBase.lib")

class Panomatic : public SoundEffect
{
public:

    float panning = 0; //-1 -> left , 1 -> right, 0 -> center
    float volume = 1; //between 0 and 1

    static XAPO_REGISTRATION_PROPERTIES PanomaticEffectProperties;

    Panomatic() : SoundEffect(&PanomaticEffectProperties) {}
    ~Panomatic() override = default;

    protected:
    void ProcessEffect(float const* in,
                   float* out,
                   UINT32 frames,
                   int inChannels,
                   int outChannels,
                   BOOL IsEnabled) override;

    std::vector<SoundParameters> GetParameters() override;

};
