#pragma once

#include <map>

#include "GUI.h"
#include "Audio/AudioChain/AudioMixer.h"

#include "Audio/AudioEngine.h"

#include "Sequentity.h"

struct PlaylistEvent;

struct PlaylistState {
    
    bool playing                = false;
    bool paused                 = false;
    bool looping                = true;

    double PlaylistTime         = 0;
    double PlaylistDuration     = 0;
    
    double LastPlaylistStart    = 0;
    int shouldRestart           = 0;
    
};

class PlaylistUI : public GUI
{
    
public:
    explicit PlaylistUI();
    ~PlaylistUI() override = default;

    void Update() override;
    void Render() override;
    
    void Play();
    void Pause();

    entt::registry& GetRegistry();
    PlaylistState const& GetPlaylistState();
    int CreateSoundUI(int channel, SoundDescriptorID id, ImColor color = ImColor(125, 125, 125));
    void RemoveSoundUI(int id);

    std::array<Sequentity::Channel*, AudioMixer::SubmixChannelAmount>& GetChannels();
private:

    /* Internal func */
    PlaylistState& GetPlaylistState_();
    std::map<int32, Sequentity::Event*>& GetSoundsUI_();

    
    Sequentity::Track& CreateTrack(const char* name, ImColor color = ImColor(125, 125, 125));
    Sequentity::Channel& CreateChannel(Sequentity::Track& track, int index, const char* name, ImColor color = ImColor(125, 125, 125));
    
    PlaylistState m_playlistState;
    
    double m_elapsedTime = 0;
    double m_lastTime = 0;
    double m_totalElapsedTime = 0;

    entt::registry m_registry;
    Sequentity::State* m_currentState;

    ///// SEQUENTITY INFORMATIONS /////
    std::array<Sequentity::Channel*, AudioMixer::SubmixChannelAmount> m_submixChannels{};

    std::map<int32, Sequentity::Event*> m_events; /* Represent sounds graphics on playlist */

    friend class SampleUI;
};
