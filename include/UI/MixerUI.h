#pragma once

#include <array>

#include "EffectUI.h"
#include "GUI.h"
#include "Audio/AudioChain/AudioMixer.h"

class PlaylistUI;

struct MixerChannelParameters {

    bool EffectOpen : 1 = false;

    float Panning   = 0;
    float Volume    = 1;
    float LiveVolume= 0;
};

class MixerUI : public GUI
{
public:
    explicit MixerUI(PlaylistUI* playlist);
    ~MixerUI() override;

    void Update() override;
    void Render() override;

    MixerChannelParameters& GetMixerParameters(int8 channel );

private:
    PlaylistUI* m_playlist;

    std::vector<AudioChannel*> m_channels;
    std::vector<EffectUI*> m_effectPages;

    std::array<MixerChannelParameters, AudioMixer::SubmixChannelAmount> m_mixerParameters {};
    
};
