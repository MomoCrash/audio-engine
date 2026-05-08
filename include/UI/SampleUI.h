#pragma once

#include <map>
#include <vector>

#include "GUI.h"
#include "Audio/SoundDescriptor.h"

struct SoundDescriptor;
class SoundStream;
struct SampleDescriptor;
class PlaylistUI;

class SampleUI : public GUI {
public:
    explicit SampleUI(PlaylistUI* playlist);
    // TODO IMPLEMENT THIS
    ~SampleUI() override = default;

    void Update() override ;
    void Render() override;

    SoundDescriptorID CreateSound(SampleDescriptor* desc, int16 channel, int16 start);
    SoundDescriptorID CreateSound(SoundDescriptor const& desc, int16 channel, int16 start);

    void RemoveSound(SoundDescriptorID id);
    void ChangeSoundChannel(SoundDescriptorID id, int newChannel, int start);

    void CutSound(SoundDescriptorID id, int16 start);

private:

    SoundDescriptorID CreateSound(SoundDescriptor* desc, int16 channel);

    std::map<int32, SoundDescriptor*>   m_soundsDescriptor; /* Represent sounds information */

    // TODO DELETE
    std::vector<SampleDescriptor*> m_descriptors;
    std::vector<SoundStream*> m_loadedSoundsFiles;
    PlaylistUI* m_playlist;
};
