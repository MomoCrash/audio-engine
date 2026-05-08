#include "UI/SampleUI.h"

#include <filesystem>
#include <functional>
#include <iostream>
#include <valarray>

#include "imgui.h"
#include "Sequentity.h"
#include "Audio/AudioEngine.h"
#include "Audio/SoundDescriptor.h"
#include "Audio/SoundStream.h"
#include "UI/PlaylistUI.h"
#include "UI/SampleDescriptor.h"

SampleUI::SampleUI(PlaylistUI* playlist) : GUI("Samples"), m_playlist(playlist) {
    
    for (const auto & entry : std::filesystem::directory_iterator("Resources/")) {
        std::cout << entry.path() << std::endl;
        
        SoundStream* stream = new SoundStream();
        stream->Open(entry.path().string());
        WAVEFORMATEX & header = stream->GetWaveFormat();
        float size = stream->GetDataSize() / header.nAvgBytesPerSec;

        SampleDescriptor* desc = new SampleDescriptor();
        desc->Name = entry.path().string();
        desc->AvgBytesPerSec = header.nAvgBytesPerSec;
        desc->Channels = header.nChannels;
        desc->SamplesPerSec = header.nSamplesPerSec;
        desc->BlockAlign = header.nBlockAlign;
        desc->FormatTag = header.wFormatTag;
        desc->ByteSize = header.cbSize;
        desc->BitsPerSample = header.wBitsPerSample;
        desc->Duration = size;

        desc->SampleUI = this;

        desc->SoundStream = stream;
        
        m_descriptors.push_back(desc);
        m_loadedSoundsFiles.push_back(stream);
    }

    Sequentity::UseSampler(this);

}

void SampleUI::Update() {

    int maximum = 0;
    for (auto& [EventId, SoundDescriptor] : m_soundsDescriptor) {
        SoundDescriptor->playlistStart = m_playlist->GetSoundsUI_()[EventId]->time;
        m_playlist->GetSoundsUI_()[EventId]->length = SoundDescriptor->totalDuration;
        if (maximum < SoundDescriptor->playlistStart + SoundDescriptor->totalDuration) {
            maximum = SoundDescriptor->playlistStart + SoundDescriptor->totalDuration;
        }
    }
    m_playlist->GetPlaylistState_().PlaylistDuration = maximum;

}

void SampleUI::Render() {
    
    ImGui::Begin("Samples");

    const ImVec2& size = ImGui::GetContentRegionAvail();
    const float width = ImGui::GetWindowWidth() - 10;
    ImVec2 pos = ImGui::GetCursorPos();
    float elementHeight = ImGui::GetFontSize() + 10;

    for (int i = 0; i < m_descriptors.size(); ++i) {

        SampleDescriptor& desc = *m_descriptors[i];

        ImGui::PushID("sample");

        ImGui::SetNextItemWidth(width - ImGui::CalcItemWidth());

        ImGui::Button(desc.Name.c_str(), {width, elementHeight});
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {

            CreateSound(&desc, 0, m_playlist->GetPlaylistState().PlaylistDuration);

        }

        if (ImGui::BeginDragDropSource()) {
            // Set payload to carry the index of our item (could be anything)
            ImGui::SetDragDropPayload("DND_SAMPLE_DESC", &desc, sizeof(SampleDescriptor));
            ImGui::Text("Add %s", desc.Name.c_str());

            ImGui::EndDragDropSource();
        }

        ImGui::PopID();

        pos.y += elementHeight + 20;

        
    }
    
    ImGui::End();
    
}

SoundDescriptorID SampleUI::CreateSound(SampleDescriptor *sample, int16 channel, int16 start) {

    SoundDescriptor* desc = new SoundDescriptor();
    desc->playlistStart = start;
    desc->totalDuration = sample->Duration;
    desc->m_soundStream = sample->SoundStream;
    desc->filePath = sample->Name.c_str();
    desc->channel = channel;

    return CreateSound(desc, channel);
}

SoundDescriptorID SampleUI::CreateSound(SoundDescriptor const& sample, int16 channel, int16 start) {

    SoundDescriptor* desc = new SoundDescriptor();
    desc->playlistStart = start;
    desc->totalDuration = sample.totalDuration;
    desc->m_soundStream = sample.m_soundStream;
    desc->filePath = sample.filePath.c_str();
    desc->muted = sample.muted;
    desc->reversed = sample.reversed;
    desc->channel = channel;

    return CreateSound(desc, channel);
}

void SampleUI::RemoveSound(SoundDescriptorID id) {

    AudioEngine::RemoveSound(id);
    m_playlist->RemoveSoundUI(id);
    m_soundsDescriptor[id] = nullptr;
    m_soundsDescriptor.erase(id);

}

void SampleUI::ChangeSoundChannel(SoundDescriptorID id, int newChannel, int start) {
    SoundDescriptor * sound = m_soundsDescriptor[id];
    if (newChannel == sound->channel) return;

    AudioEngine::AssignToChannel(id, newChannel);

    sound->channel = newChannel;
    sound->playlistStart = start;

    m_playlist->RemoveSoundUI(id);
    m_playlist->CreateSoundUI(newChannel, id, ImColor(125, 125, 125));

}

void SampleUI::CutSound(SoundDescriptorID id, int16 start) {

    SoundDescriptor& leftCutDesc = *m_soundsDescriptor[id];

    if (start >= leftCutDesc.totalDuration + leftCutDesc.playlistStart) return;

    int32 baseDuration = leftCutDesc.totalDuration;
    int32 rightDuration = (leftCutDesc.playlistStart + baseDuration) - start;
    if (rightDuration <= 1) return;

    int32 leftDuration = baseDuration - rightDuration;
    leftCutDesc.totalDuration = leftDuration;

    SoundDescriptor* desc = new SoundDescriptor();
    desc->playlistStart = start;
    desc->totalDuration = rightDuration;
    desc->m_soundStream = leftCutDesc.m_soundStream;
    desc->filePath = leftCutDesc.filePath.c_str();
    desc->channel = leftCutDesc.channel;

    SoundDescriptorID rightPartId = CreateSound(desc, leftCutDesc.channel);
    Sound* rightPartSound = AudioEngine::GetSound(rightPartId);

    WAVEFORMATEX & originalSoundFormat = leftCutDesc.m_soundStream->GetWaveFormat();
    rightPartSound->SetPlayFromFrame(originalSoundFormat.nSamplesPerSec * rightDuration);
    desc->playlistStart = start;
    desc->totalDuration = rightDuration;

}

SoundDescriptorID SampleUI::CreateSound(SoundDescriptor* desc, int16 channel) {

    SoundDescriptorID engineID = AudioEngine::AddSound(*desc);
    AudioEngine::AssignToChannel(engineID, channel);

    m_soundsDescriptor[engineID] = &AudioEngine::GetSound(engineID)->GetDescriptor();
    m_playlist->CreateSoundUI(channel, engineID, ImColor(125, 125, 125));
    return engineID;

}
