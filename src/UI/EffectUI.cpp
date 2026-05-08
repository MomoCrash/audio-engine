#include "../../include/UI/EffectUI.h"

#include "imgui-knobs.h"
#include "imgui.h"
#include "implot.h"
#include "Audio/AudioEngine.h"

#include "Audio/AudioChain/AudioChannel.h"
#include "Audio/Effects/Delay.h"
#include "Audio/Effects/MiniEQ.h"
#include "Audio/Effects/Panomatic.h"
#include "Audio/Effects/Spatializer.h"
#include "UI/Slider3D.h"
#include "Audio/Effects/Tremolo.h"

EffectUI::EffectUI(AudioChannel* channel, std::string name) : GUI(""), m_windowName(name), m_linkedChannel(channel) {
    m_master = &AudioEngine::GetAudioMixer().GetMasterChannel();
}

void EffectUI::Update() {
}

void EffectUI::Render() {

    ImGui::Begin(m_windowName.c_str());

    static int item_selected_idx = 0; // Here we store our selection data as an index.

    const char* combo_preview_value = m_effectName[item_selected_idx].c_str();
    if (ImGui::BeginCombo("##combo", combo_preview_value)) {

        for (int i = 0; i < m_effectName.size(); i++) {
            std::string& name = m_effectName[i];

            const bool is_selected = (item_selected_idx == i);
            if (ImGui::Selectable(name.c_str(), is_selected))
                item_selected_idx = i;

            if (is_selected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    ImGui::SameLine();
    if (ImGui::Button("+")) {

        SoundEffect* effect = CreateAudioEffect(static_cast<EffectListUI>(item_selected_idx));
        m_effects[effect] = effect->GetParameters();
        m_effectsParametersWindow[effect] = true;
        EffectChain & chain = m_linkedChannel->GetEffectChain();
        chain.AddEffect(*effect);
        chain.UpdateEffectChain();

        m_linkedChannel->UpdateChannelParameters();

    }

    ImGui::Separator();
    int index = 0;
    for (auto& [SoundEffect, Parameters] : m_effects) {

        std::wstring str = std::wstring(SoundEffect->GetProperties().FriendlyName);
        ImGui::Dummy(ImVec2(0.0f, 3.0f));
        ImGui::Text("%s", std::string(str.begin(), str.end()).c_str() );
        ImGui::SameLine();
        ImGui::PushID(index);
        if (ImGui::Button("Edit effect")) {
            m_effectsParametersWindow[SoundEffect] = !m_effectsParametersWindow[SoundEffect];
        }
        ImGui::Dummy(ImVec2(0.0f, 3.0f));
        ImGui::Separator();
        ImGui::PopID();
        index++;

    }

    ImGui::End();

    for (auto& [SoundEffect, EffectWindowOpen] : m_effectsParametersWindow) {

        if (Spatializer* spatializer = dynamic_cast<Spatializer *>(SoundEffect)) {
            XAUDIO2_VOICE_DETAILS details = {};
            m_master->GetXAudioVoice()->GetVoiceDetails(&details);

            X3DAudioCalculate(spatializer->Get3DAudio(), &spatializer->GetListener(), &spatializer->GetEmitter(),
            X3DAUDIO_CALCULATE_MATRIX, &spatializer->GetDSPSettings() );

            m_linkedChannel->GetXAudioVoice()->SetOutputMatrix(m_master->GetXAudioVoice(), AudioChannel::InputFileChannel, details.InputChannels, spatializer->GetDSPSettings().pMatrixCoefficients);

            // XAUDIO2_FILTER_PARAMETERS FilterParameters = { LowPassFilter, 2.0f * sinf(X3DAUDIO_PI/6.0f * spatializer->GetDSPSettings().LPFDirectCoefficient), 1.0f };
            // m_linkedChannel->GetXAudioVoice()->SetFilterParameters(&FilterParameters);
        }

        std::vector<SoundParameters>& parameters = m_effects[SoundEffect];
        if (!EffectWindowOpen) continue;

        ImGui::SetWindowSize(ImVec2{200, 300}, ImGuiCond_Once);

        std::wstring str = std::wstring(SoundEffect->GetProperties().FriendlyName);
        ImGui::Begin((m_windowName + " : " + std::string(str.begin(), str.end())).c_str());

        for (auto & param : parameters) {
            CreateButton(param);
        }

        ImGui::End();

    }



}

SoundEffect * EffectUI::CreateAudioEffect(EffectListUI effect) {

    switch (effect) {
        case VOLUME_METER:
            return new VolumeMeter();
        case PANOMATIC:
            return new Panomatic();
        case SPATIALIZER:
            return new Spatializer(m_linkedChannel);
        case MINI_EQ:
            return new MiniEQ();
        case DELAY:
            return new Delay();
        case TREMOLO:
            return new Tremolo();
    }

}

void EffectUI::CreateButton(SoundParameters const& p) {

    float speed = 0.01f;
    switch (p.valueType) {
        case FLOAT_32:
            speed = 0.01f;
    }

    switch (p.buttonStyle) {

        case KNOB:
            {
            ImGuiKnobs::Knob(p.name.c_str(),
            static_cast<float*>(p.value), p.minimum, p.maximum, speed, "%.2f", ImGuiKnobVariant_WiperDot);
            break;
            }
        case::SLIDER:
        {
            ImGui::SliderFloat(p.name.c_str(), static_cast<float*>(p.value), p.minimum, p.maximum, "%.2f");
            break;
        }
        case::VERTICAL_SLIDER:
        {
            ImGui::VSliderFloat(p.name.c_str(), ImVec2{20, 100}, static_cast<float*>(p.value), p.minimum, p.maximum, "%.2f");
            break;
        }
        case PLOT:
        {
            float* arrays1 = ((float**)p.value)[0];
            float* arrays2 = ((float**)p.value)[1];

            ImPlotAxisFlags flag = ImPlotAxisFlags_NoMenus | ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_Lock ;

            ImPlot::PushStyleVar(ImPlotStyleVar_PlotPadding, ImVec2(0,0));
            ImPlot::PushStyleColor(ImPlotCol_FrameBg, {0,0,0,0.0f});
            if (ImPlot::BeginPlot("##t", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y))) {
                ImPlot::SetupAxisLimits(ImAxis_X1,0, p.minimum);
                ImPlot::SetupAxisLimits(ImAxis_Y1, 0, p.maximum);
                ImPlot::SetupAxes(nullptr,nullptr, flag, flag);
                ImPlot::PlotLine("##r", arrays1, arrays2, p.elementCount1);
                ImPlot::EndPlot();
            }
            ImPlot::PopStyleVar();
            ImPlot::PopStyleColor(1);
            break;
        }
        case DROPDOWN:
            if (p.valueType == TWEEN_TYPE)
            {
                static const char* tweenNames[] =
                {
                    "Linear",
                    "SineIn", "SineOut", "SineInOut",
                    "CubicIn", "CubicOut", "CubicInOut",
                    "QuintIn", "QuintOut", "QuintInOut",
                    "CircIn", "CircOut", "CircInOut",
                    "ElasticIn", "ElasticOut", "ElasticInOut",
                    "QuadIn", "QuadOut", "QuadInOut",
                    "QuartIn", "QuartOut", "QuartInOut",
                    "ExpoIn", "ExpoOut", "ExpoInOut",
                    "BackIn", "BackOut", "BackInOut",
                    "BounceIn", "BounceOut", "BounceInOut"
                };

                int* current_item = static_cast<int*>(p.value);
                ImGui::Combo(p.name.c_str(), current_item, tweenNames, IM_ARRAYSIZE(tweenNames));
                break;
            }
        case SLIDER_3D: {

            float* x = ((float**)p.value)[0];
            float* y = ((float**)p.value)[1];
            float* z = ((float**)p.value)[2];

            SliderScalar3D(p.name.c_str(), x, y, z, p.minimum, p.maximum, p.minimum, p.maximum, p.minimum, p.maximum, 0.5f);

            break;

            }   

    }

    if (p.sameLine)
        ImGui::SameLine();

}
