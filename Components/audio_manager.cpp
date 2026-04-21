#include "pch.h"
#include "audio_manager.h"

#include "gui.h"
#include "Audio/audio.h"

namespace spring_bloom
{
AudioManager *AudioManager::Instance()
{
    static AudioManager audio_manager;
    return &audio_manager;
}

void AudioManager::OnEnabled()
{
    for (int i = 0; i < static_cast<int>(kAudioId::kCount); ++i)
    {
        if (auto audio_id = static_cast<kAudioId>(i);
            !m_audios_.contains(audio_id))
        {
            m_audios_.emplace(audio_id, engine::AssetPtr<AudioEvent>());
        }
    }
}

void AudioManager::OnInspectorGui()
{
    for (auto &[key, value] : m_audios_)
    {
        ImGui::PushID(&key);
        engine::Gui::PropertyField(ToString(key), value);
        ImGui::PopID();
    }
}

bool AudioManager::Playing(kAudioId audio_id)
{
    return m_audios_[audio_id].CastedLock()->Playing();
}

void AudioManager::Play(const kAudioId audio_id)
{
    if (const auto audio = m_audios_[audio_id].CastedLock())
        audio->Play();
}

void AudioManager::Stop(kAudioId audio_id)
{
    m_audios_[audio_id].CastedLock()->Stop();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::AudioManager)