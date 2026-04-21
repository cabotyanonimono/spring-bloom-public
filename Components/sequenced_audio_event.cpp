#include "pch.h"

#include "sequenced_audio_event.h"
#include "engine_time.h"
#include "gui.h"
#include "Audio/audio.h"

namespace spring_bloom
{
void SequencedAudioEvent::Play()
{
    GameObject()->SetActive(true);
}

bool SequencedAudioEvent::Playing()
{
    return GameObject()->IsActiveSelf();
}

void SequencedAudioEvent::OnEnabled()
{
    m_timer_ = 0.0f;
}

void SequencedAudioEvent::OnInspectorGui()
{
    for (auto &[key, value] : m_audio_keys_)
    {
        ImGui::PushID(&key);
        float time = key;
        
        if (engine::Gui::PropertyField("Time", time))
        {
            auto node = m_audio_keys_.extract(key);
            node.key() = time;
            m_audio_keys_.insert(std::move(node));
        }
        engine::Gui::PropertyField("Audio Asset", value);
        ImGui::PopID();
    }

    if (ImGui::Button("Add"))
        m_audio_keys_.emplace();
    AudioEvent::OnInspectorGui();
}

void SequencedAudioEvent::OnUpdate()
{
    const auto delta_time = engine::Time::GetDeltaTime();
    m_timer_ += delta_time;

    bool is_playing = false;
    for (auto &[key, value] : m_audio_keys_)
    {
        if (m_timer_ - key >= delta_time)
        {
            continue;
        }

        is_playing = true;
        if (m_timer_ >= key)
        {
            engine::Audio::Instance()->Play(value.CastedLock());
        }
    }

    if (!is_playing)
    {
        GameObject()->SetActive(false);
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::SequencedAudioEvent)