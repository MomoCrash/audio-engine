#pragma once
#include "GUI.h"
#include "imgui.h"
#include "Audio/AudioChain/AudioMixer.h"

#include "Audio/Effects/VolumeMeter.h"

class Visualizer : public GUI {
public:
    explicit Visualizer();
    ~Visualizer() override = default;

    void Update() override {};
    void Render() override;

private:
    VolumeMeter* m_masterVolume;
    std::array<VolumeMeter*, AudioMixer::SubmixChannelAmount>   m_submixChannel;
    std::array<ImVec4, AudioMixer::SubmixChannelAmount>        m_channelColor;

};
