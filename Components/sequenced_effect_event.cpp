#include "pch.h"
#include "sequenced_effect_event.h"

#include "engine_time.h"
#include "gui.h"

namespace spring_bloom
{
void SequencedEffectEvent::Play()
{
    GameObject()->SetActive(true);
}

void SequencedEffectEvent::Stop()
{
    bool is_playing = false;
    for (auto &[key, value] : m_effect_keys_)
    {
        auto effect_renderer = value.CastedLock();

        effect_renderer->Stop();
    }
}

bool SequencedEffectEvent::Playing()
{
    return GameObject()->IsActiveSelf();
}

void SequencedEffectEvent::OnEnabled()
{
    m_timer_ = 0.0f;
}

void SequencedEffectEvent::OnInspectorGui()
{
    for (auto &[key, value] : m_effect_keys_)
    {
        ImGui::PushID(&key);
        float time = key;

        if (engine::Gui::PropertyField("Time", time))
        {
            auto node = m_effect_keys_.extract(key);
            node.key() = time;
            m_effect_keys_.insert(std::move(node));
        }
        engine::Gui::PropertyField("Effect Asset", value);
        engine::Gui::PropertyField("Parent Position", m_parent_);
        engine::Gui::PropertyField("Parent Rotation", m_parent_rotation_);

        ImGui::Checkbox("Is Follow", &m_is_follow_);
        ImGui::PopID();
    }

    if (ImGui::Button("Add"))
        m_effect_keys_.emplace();
    EffectEvent::OnInspectorGui();
}

void SequencedEffectEvent::OnUpdate()
{
    const auto delta_time = engine::Time::GetDeltaTime();
    m_timer_ += delta_time;

    bool is_playing = false;
    for (auto &[key, value] : m_effect_keys_)
    {
        const auto effect_renderer = value.CastedLock();

        if (key > m_timer_)
        {
            is_playing = true;
        }
        
        const auto to_key_start_time = m_timer_ - key;
        if (to_key_start_time >= delta_time)
        {
            continue;
        }

        auto parent_position = m_parent_.CastedLock();
        auto parent_rotation = m_parent_rotation_.CastedLock();

        if (parent_position == nullptr && parent_rotation == nullptr)
        {
            effect_renderer->Play();
            continue;
        }

        if (m_timer_ >= key)
        {
            if (m_is_follow_)
            {
                effect_renderer->GameObject()->Transform()->SetParent(parent_position);
            }

            if (parent_position)
            {
                effect_renderer->GameObject()->Transform()->SetPosition(parent_position->Position());
            }
            if (parent_rotation)
            {
                effect_renderer->GameObject()->Transform()->SetRotation(parent_rotation->Rotation());
            }
            effect_renderer->Play();
        }
    }

    if (!is_playing)
    {
        GameObject()->SetActive(false);
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::SequencedEffectEvent)