#include "pch.h"
#include "effect_manager.h"

#include "gui.h"

namespace spring_bloom
{
EffectManager *EffectManager::Instance()
{
    static EffectManager audio_manager;
    return &audio_manager;
}

void EffectManager::OnEnabled()
{
    for (int i = 0; i < static_cast<int>(kEffectId::kCount); ++i)
    {
        if (auto audio_id = static_cast<kEffectId>(i);
            !m_effects_.contains(audio_id))
        {
            m_effects_.emplace(audio_id, engine::AssetPtr<EffectEvent>());
        }
    }
}

void EffectManager::OnInspectorGui()
{
    for (auto &[key, value] : m_effects_)
    {
        ImGui::PushID(&key);
        engine::Gui::PropertyField(ToString(key), value);
        ImGui::PopID();
    }
}

bool EffectManager::Playing(const kEffectId effect_id)
{
    return m_effects_[effect_id].CastedLock()->Playing();
}

void EffectManager::Play(const kEffectId effect_id)
{
    if (auto effect = m_effects_[effect_id].CastedLock())
    {
        effect->Play();
    }
}

void EffectManager::Stop(const kEffectId effect_id)
{
    m_effects_[effect_id].CastedLock()->Stop();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::EffectManager)