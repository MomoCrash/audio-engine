#include "UI/PlaylistUI.h"

#include <sstream>

#include "Audio/SoundDescriptor.h"
#include "GLFW/glfw3.h"

PlaylistUI::PlaylistUI() : GUI("Playlist") {
    
    AudioMixer& mixer = AudioEngine::GetAudioMixer();
    
    Sequentity::Track& track = CreateTrack("Main track");
    
    for (int i = 0; i < mixer.SubmixChannelAmount; i++) {
        
        m_submixChannels.at(i) = &CreateChannel(track, i, "Channel", ImColor(125, (35 * i) % 255, (25 * i) % 255));
        
    }
}

void PlaylistUI::Update() {
    
    m_currentState = &m_registry.set<Sequentity::State>();

    m_totalElapsedTime = glfwGetTime();
    m_elapsedTime = m_totalElapsedTime - m_lastTime;
    m_lastTime = m_totalElapsedTime;

    if (--m_playlistState.shouldRestart == 0) {
        m_playlistState.shouldRestart = 0;
        m_playlistState.playing = true;
        Play();
    }
    
    if (m_playlistState.playing) {
        m_playlistState.PlaylistTime += m_elapsedTime;
        
        if (m_playlistState.looping && m_playlistState.PlaylistTime > m_playlistState.PlaylistDuration) {
            m_playlistState.PlaylistTime = 0;
            m_playlistState.shouldRestart = 5;
            m_playlistState.playing = false;
            Pause();
        }
        
        m_currentState->current_time = m_playlistState.PlaylistTime;
        
    } else {
        
        m_currentState->current_time = m_playlistState.LastPlaylistStart;
        m_playlistState.PlaylistTime = -1;
        
    }
    


}

void PlaylistUI::Render() {
    
    ImGui::Begin(m_name);
    
    {
        
        Sequentity::EventEditor(m_registry);
        
        if (ImGui::IsKeyPressed(ImGuiKey_Space, false)) {
            if (m_playlistState.playing) {
                Pause();
            } else {
                Play();
            }
        }
        
        const ImVec2 windowPos = ImGui::GetWindowPos();
        
        ImGui::SetCursorPos(ImVec2(0, windowPos.y + 24));
        if (ImGui::Button("Play")) {
            Play();
        }

        ImGui::SameLine();
        if (ImGui::Button("Stop")) {
            Pause();
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset")) {
            m_playlistState.PlaylistTime = 0;
        }
        ImGui::Text("Loop");
        ImGui::SameLine();
        ImGui::Checkbox("##looping", &m_playlistState.looping);
        

    }
    
    ImGui::End();
    
}

void PlaylistUI::Play() {
    if (m_playlistState.playing || m_playlistState.paused) {
        m_playlistState.PlaylistTime = m_playlistState.LastPlaylistStart;
    } else {

        m_playlistState.LastPlaylistStart = m_currentState->current_time;
        m_playlistState.PlaylistTime  = m_currentState->current_time;
    }
    m_playlistState.playing = true;
    m_playlistState.paused = false;
}

void PlaylistUI::Pause() {
    m_playlistState.LastPlaylistStart = m_currentState->current_time;
    m_playlistState.playing = false;
    m_playlistState.paused = true;
}

entt::registry & PlaylistUI::GetRegistry() {
    return m_registry;
}

PlaylistState const& PlaylistUI::GetPlaylistState() {
    return m_playlistState;
}

Sequentity::Track& PlaylistUI::CreateTrack(const char* name, ImColor color) {
    
    auto entity = m_registry.create();
    
    auto& track = m_registry.assign<Sequentity::Track>(entity);
    track.label = name;
    track.color = color;
    
    return track;
}

Sequentity::Channel& PlaylistUI::CreateChannel(Sequentity::Track& track, int index, const char* name, ImColor color) {
    
    auto& channel = Sequentity::PushChannel(track, index); 
    
    std::stringstream stream;
    stream << name << " " << index;
    char* n = new char[12];
    strcpy_s(n, 12, stream.str().c_str());
    channel.label = n;
    
    channel.color = color;
    
    return channel;
}

int PlaylistUI::CreateSoundUI(int channel, SoundDescriptorID id, ImColor color) {
    
    auto& event = Sequentity::PushEvent(*m_submixChannels.at(channel));
    
    Sound* sound = AudioEngine::GetSound(id);
    SoundDescriptor& descriptor = sound->GetDescriptor();
    
    event.time = descriptor.playlistStart;
    event.length = descriptor.totalDuration;
    
    std::vector<byte> channel0 = descriptor.m_soundStream->Stream(0, descriptor.totalDuration * descriptor.m_soundStream->GetWaveFormat().nSamplesPerSec, 0);
    std::vector<byte> channel1 = descriptor.m_soundStream->Stream(0, descriptor.totalDuration * descriptor.m_soundStream->GetWaveFormat().nSamplesPerSec, 1);
    
    event.maxFrequency = std::numeric_limits<float>::min();
    event.minFrequency = std::numeric_limits<float>::max();
    int indexFloat = 0;
    for (int i = 0; i < channel0.size(); i+=4096) {

        if (channel1.size() > 0) {
            if (indexFloat%2 == 0) {
                event.sequence.push_back(*reinterpret_cast<float*>(&channel0[i]));
                event.sequence[indexFloat] = std::_Linear_for_lerp(event.sequence[indexFloat], -1.0f, 0.15f);
            }
            else {
                event.sequence.push_back(-*reinterpret_cast<float*>(&channel1[i]));
                event.sequence[indexFloat] = std::_Linear_for_lerp(-event.sequence[indexFloat], 1.0f, 0.15f);
            }
        } else {
            event.sequence.push_back(*reinterpret_cast<float*>(&channel0[i]));
            event.sequence[indexFloat] = std::_Linear_for_lerp(event.sequence[indexFloat], -1.0f, 0.15f);
        }
        
        if (event.maxFrequency < event.sequence[indexFloat]) {
            event.maxFrequency = event.sequence[indexFloat];
        }
        if (event.minFrequency > event.sequence[indexFloat]) {
            event.minFrequency = event.sequence[indexFloat];
        }
        
        event.sequenceX.push_back(indexFloat);
        indexFloat++;
    }

    event.color = color;
    event.descriptor = &descriptor;
    event.id = id;
    
    if (event.time + event.length > m_playlistState.PlaylistDuration) 
        m_playlistState.PlaylistDuration = event.time + event.length;

    m_events[id] = &event;
    return m_events.size() - 1;
    
}

void PlaylistUI::RemoveSoundUI(SoundDescriptorID id) {

    m_events[id]->removed = true;

    m_events[id] = nullptr;
    m_events.erase(id);

    if (m_events.size() == 0) {
        m_playlistState.PlaylistDuration = 0;
    }

}

std::array<Sequentity::Channel *, AudioMixer::SubmixChannelAmount> & PlaylistUI::GetChannels() {
    return m_submixChannels;
}

std::map<int32, Sequentity::Event *> & PlaylistUI::GetSoundsUI_() {
    return m_events;
}

PlaylistState & PlaylistUI::GetPlaylistState_() {
    return m_playlistState;
}
