#include "pch.h"
#include "player_take_damage_reaction.h"

#include "audio_manager.h"

void spring_bloom::player::PlayerTakeDamageReaction::OnAwake()
{
    if (const auto player = m_player_.CastedLock())
    {
        auto func = [this](const float damage) {
            if (engine::Mathf::Approximately(damage, 0.0f))
                return;
            
            ShakeParam shake_param = {};
            shake_param.amplitude = 0.2f;
            shake_param.frequency = 0.2f;
            shake_param.duration = 0.5f;

            m_camera_shake_.CastedLock()->Play(shake_param);
            AudioManager::Play(kAudioId::kPlayerHit);
        };

        player->on_damage.AddListener(func);
    }
}

void spring_bloom::player::PlayerTakeDamageReaction::OnInspectorGui()
{
    engine::Gui::PropertyField("Camera Shake Component", m_camera_shake_);
    engine::Gui::PropertyField("Player", m_player_);
}

CEREAL_REGISTER_TYPE(spring_bloom::player::PlayerTakeDamageReaction)