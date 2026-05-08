#include "UI/MixerUI.h"

#include <format>

#include "imgui-knobs.h"
#include "imgui.h"
#include "UI/PlaylistUI.h"

MixerUI::MixerUI(PlaylistUI* playlist) : GUI("Mixer") {
    m_playlist = playlist;

    for (int i = 0; i < AudioMixer::SubmixChannelAmount; i++) {

        m_channels.push_back(&AudioEngine::GetAudioMixer().GetSubmixChannel(i));
        m_effectPages.push_back(new EffectUI( m_channels[i], (std::string("Effect Ch") + std::to_string(i)) ));

    }

}

MixerUI::~MixerUI() {

    for (int i = 0; i < AudioMixer::SubmixChannelAmount; i++) {
        delete m_effectPages[i];
    }

}

void MixerUI::Update() {
}

void MixerUI::Render() {

    ImGui::Begin("Mixer");

    for (int8 index = 0; index < AudioMixer::SubmixChannelAmount; ++index) {

        Sequentity::Channel* channel = m_playlist->GetChannels()[index];
        MixerChannelParameters& parameters = GetMixerParameters(index);

        if (parameters.EffectOpen) {
            m_effectPages[index]->Render();
        }

        ImGui::PushID(channel->label);
        ImGui::BeginGroup();

        parameters.LiveVolume = m_channels[index]->GetEffectChain().GetEffect<VolumeMeter>(0)->GetDb();

        ImGui::Text("%s", channel->label);
        if (ImGuiKnobs::Knob("L  |  R",
            &parameters.Panning, -1.0f, 1.0f, 0.01f, "%.2f", ImGuiKnobVariant_WiperDot)) {

            m_channels[index]->SetPanning(parameters.Panning);
            m_channels[index]->UpdateChannelParameters();

            }
        ImVec2 size = ImGui::GetItemRectSize();
        if (ImGui::VSliderFloat("##v", ImVec2(20, ImGui::GetWindowHeight() - size.y * 2.0f),
            &parameters.Volume, 0.0f, 1.0f, "V")) {

            m_channels[index]->SetVolume(parameters.Volume);
            m_channels[index]->UpdateChannelParameters();

            }
        ImGui::SameLine();
        if (ImGui::VSliderFloat("##a", ImVec2(23, ImGui::GetWindowHeight() - size.y * 2.0f),
            &parameters.LiveVolume, -50.0f, 0.0f, "dB")) {
            }

        if (ImGui::Button("Effect")) {
            parameters.EffectOpen = !parameters.EffectOpen;
        }

        ImGui::EndGroup();

        ImGui::PopID();
        ImGui::SameLine();
        ImGui::Spacing();ImGui::SameLine();
        ImGui::Spacing();ImGui::SameLine();
    }
    ImGui::End();
    
}

MixerChannelParameters & MixerUI::GetMixerParameters(int8 channel) {
    return m_mixerParameters[channel];
}
