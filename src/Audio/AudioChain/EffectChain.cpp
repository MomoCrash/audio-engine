#include "Audio/AudioChain/EffectChain.h"
#include "Audio/SoundEffect.h"

EffectChain::EffectChain(int32 maxEffects) : m_effectsChain( 0, nullptr)
{
    AddEffect(m_pVolumeMeter);
}

void EffectChain::AddEffect(SoundEffect &effect)
{
    m_effectDescriptors.emplace_back(&effect, true, 2);
    UpdateEffectChain();
}

void EffectChain::AddEffect(IXAPO *effect) {
    m_effectDescriptors.emplace_back(effect, true, 2);
    UpdateEffectChain();
}

void EffectChain::AddEffect(SoundEffect &effect, int32 slot)
{
    if (slot >= maxEffectAmount) return;
    m_effectDescriptors[slot] = {&effect, true, 2};
    UpdateEffectChain();
}

void EffectChain::RemoveEffect(const int32 slot)
{
    auto it = m_effectDescriptors.begin();
    std::advance(it, slot);
    m_effectDescriptors.erase(it);
    UpdateEffectChain();
}

void EffectChain::MoveToSlot(int32 startSlot, int32 endSlot)
{
    std::swap(m_effectDescriptors[startSlot], m_effectDescriptors[endSlot]);
    UpdateEffectChain();
}

void EffectChain::UpdateEffectChain()
{
    m_effectsChain.EffectCount = m_effectDescriptors.size();
    m_effectsChain.pEffectDescriptors = m_effectDescriptors.data();
}
