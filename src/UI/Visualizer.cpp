#include "UI/Visualizer.h"

#include "imgui.h"
#include "implot.h"
#include "Audio/AudioEngine.h"

Visualizer::Visualizer() : GUI("Visualizer") {

    AudioMixer& mixer = AudioEngine::GetAudioMixer();
    m_masterVolume = mixer.GetMasterChannel().GetEffectChain().GetEffect<VolumeMeter>(0);

    for (int i = 0; i < AudioMixer::SubmixChannelAmount; i++) {
        m_submixChannel[i] = mixer.GetSubmixChannel(i).GetEffectChain().GetEffect<VolumeMeter>(0);
        m_channelColor[i] = ImVec4(125, (35 * i) % 255, (25 * i) % 255, 1.0f);
    }

}

void Visualizer::Render() {

    ImGui::Begin(m_name);

    int frameCount = m_masterVolume->GetCurrentFramesCount();

    if (frameCount > 0) {

        ImPlotAxisFlags flag = ImPlotAxisFlags_NoMenus | ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_Lock ;
        std::vector<float> xAxis;
        for (int i = 0; i < frameCount; i++) {
            xAxis.push_back(i);
        }
        ImPlot::PushStyleVar(ImPlotStyleVar_PlotPadding, ImVec2(0,0));
        ImPlot::PushStyleColor(ImPlotCol_FrameBg, {0,0,0,0.0f});
        if (ImPlot::BeginPlot("##t", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y))) {
            ImPlot::SetupAxisLimits(ImAxis_X1,0, frameCount);
            ImPlot::SetupAxisLimits(ImAxis_Y1, -2, 2);
            ImPlot::SetupAxes(nullptr,nullptr, flag, flag);

            for (int i = 0; i < AudioMixer::SubmixChannelAmount; i++) {
                float const* currentFrames = m_submixChannel[i]->GetCurrentFrameBuffer();
                float channelFrame = m_submixChannel[i]->GetCurrentFramesCount();

                ImGui::PushID(i);
                ImPlot::PushStyleColor(ImPlotCol_Line, m_channelColor[i]);
                ImPlot::PlotLine("##r", xAxis.data(), currentFrames, channelFrame);
                ImPlot::PopStyleColor();
                ImGui::PopID();
            }

            float const* currentFrames = m_masterVolume->GetCurrentFrameBuffer();

            ImPlot::PushStyleColor(ImPlotCol_Line, {0,0,0,0.0f});
            ImPlot::PlotLine("##r", xAxis.data(), currentFrames, frameCount);
            ImPlot::PopStyleColor();

            ImPlot::EndPlot();
        }
        ImPlot::PopStyleVar();
        ImPlot::PopStyleColor();

    } else {
        ImGui::Text("Not playing yet");
    }

    ImGui::End();

}
