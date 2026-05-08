#pragma once
#include "pch.h"
#include "Audio/Effects/VolumeMeter.h"

#include <vector>
#include <xaudio2.h>

class SoundEffect;

class EffectChain
{
public:
    EffectChain(int32 maxEffects);
    EffectChain(EffectChain const& other) = default;
    EffectChain(EffectChain && other) noexcept = default;

    EffectChain& operator=(EffectChain const& other) = default;
    EffectChain& operator=(EffectChain && other) noexcept = default;
    ~EffectChain() = default;

    static constexpr int8 maxEffectAmount = {10};

    void AddEffect(SoundEffect& effect);
    void AddEffect(IXAPO* effect);
    void AddEffect(SoundEffect& effect, int32 slot);
    void RemoveEffect(int32 slot);
    void MoveToSlot(int32 startSlot, int32 endSlot);
    void UpdateEffectChain();

    int GetEffectCount() const { return m_effectDescriptors.size(); }

    template<typename T>
    T* GetEffect(int32 slot)
    {
        static_assert(std::is_base_of_v<SoundEffect, T>);
        return static_cast<T*>(m_effectDescriptors[slot].pEffect);
    }

    XAUDIO2_EFFECT_CHAIN& GetXAudioEffectChain() {
        return m_effectsChain;
    }

private:
    XAUDIO2_EFFECT_CHAIN m_effectsChain{};
    std::vector<XAUDIO2_EFFECT_DESCRIPTOR> m_effectDescriptors {};

    //Base Effect inside the chain
    VolumeMeter m_pVolumeMeter;
};
