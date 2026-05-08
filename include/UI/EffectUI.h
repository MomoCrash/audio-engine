#pragma once

#include <array>
#include <functional>
#include <map>

#include "Audio/SoundEffect.h"
#include "UI/GUI.h"

class MasteringChannel;
struct SoundParameters;
class AudioChannel;

enum EffectListUI {

    VOLUME_METER,
    PANOMATIC,
    SPATIALIZER,
    MINI_EQ,
    DELAY,
    TREMOLO,

    TOTAL_EFFECTS,

};

class SoundEffect;

class EffectUI : public GUI
{
public:
    explicit EffectUI(AudioChannel* channel, std::string name);
    ~EffectUI() override = default;

    void Update() override;
    void Render() override;

    void CreateButton(SoundParameters const& parameters);

    // Use to create instance of effect ui
    SoundEffect*    CreateAudioEffect(EffectListUI effect);

private:
    AudioChannel* m_linkedChannel;
    MasteringChannel* m_master;

    std::map<SoundEffect*, std::vector<SoundParameters>> m_effects;
    std::map<SoundEffect*, bool> m_effectsParametersWindow;

    std::string m_windowName;

    std::array<std::string, TOTAL_EFFECTS> m_effectName {
        "Volume Meter",
        "Panomatic",
        "Spatializer",
        "Mini EQ",
        "Delay",
        "Tremolo",
    };


};