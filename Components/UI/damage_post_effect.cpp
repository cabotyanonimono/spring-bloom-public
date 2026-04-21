#include "pch.h"
#include "damage_post_effect.h"

#include "../Character/Player/player.h"

void spring_bloom::DamagePostEffect::OnAwake()
{
    m_player_ = Player::Get();
    m_player_->on_damage.AddListener([this](const float damage) {
        if (damage > 0.0f)
        {
            m_intensity_ = kIntensity;
            m_time_ = 0.0f;
        }
    });

    m_cooldown_manager_.AddCooldown(1, 0.05f);
}

void spring_bloom::DamagePostEffect::OnInspectorGui()
{
    engine::Gui::PropertyField("Fade Speed", m_fade_speed_);
    engine::Gui::PropertyField("Image", m_image_);
}

void spring_bloom::DamagePostEffect::OnUpdate()
{
    m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());
    m_intensity_ = std::max(m_intensity_ - engine::Time::GetDeltaTime(), 0.0f);
    m_time_ += engine::Time::GetDeltaTime();

    m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Intensity", m_intensity_);
    m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Time", m_time_);
}

CEREAL_REGISTER_TYPE(spring_bloom::DamagePostEffect);