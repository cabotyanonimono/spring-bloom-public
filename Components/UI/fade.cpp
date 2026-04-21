#include "pch.h"
#include "fade.h"

#include "engine_time.h"

void spring_bloom::Fade::StartFadeIn()
{
    m_is_fade_out_ = false;
    m_is_enabled_ = true;
    auto fade_speed = abs(m_fade_speed_);
    m_fade_speed_ = -fade_speed;
    m_fade_radius_ = 0.0f;
}

void spring_bloom::Fade::StartFadeOut()
{
    m_is_fade_out_ = true;
    m_is_enabled_ = true;
    auto fade_speed = abs(m_fade_speed_);
    m_fade_speed_ = fade_speed;
    m_fade_radius_ = 1.0f;
}

void spring_bloom::Fade::OnInspectorGui()
{
    engine::Gui::PropertyField("Fade Speed", m_fade_speed_);
    engine::Gui::PropertyField("Image", m_image_);
}

void spring_bloom::Fade::OnAwake()
{
    m_cooldown_manager_.AddCooldown(1, 0.05f);
}

void spring_bloom::Fade::OnUpdate()
{
    if (!m_is_enabled_)
    {
        return;
    }
    
    if (m_is_first_update_)
    {
        m_is_first_update_ = false;
        return;
    }

    m_fade_radius_ -= engine::Time::GetDeltaTime() * m_fade_speed_ * std::max(1 - m_fade_radius_, 0.3f);
    m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());

    if (const auto image = m_image_.CastedLock();
        image != nullptr && m_cooldown_manager_.TryConsume(1))
    {
        image->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("FadeRadius", m_fade_radius_);
    }

    if (HasFadeInEnded() || HasFadeOutEnded())
    {
        m_is_enabled_ = false;
    }
}

bool spring_bloom::Fade::IsFading() const
{
    return m_is_enabled_;
}

bool spring_bloom::Fade::HasFadeInEnded() const
{
    return m_fade_radius_ >= 1.1f && !m_is_fade_out_;
}

bool spring_bloom::Fade::HasFadeOutEnded() const
{
    return m_fade_radius_ <= -0.1f && m_is_fade_out_;
}

CEREAL_REGISTER_TYPE(spring_bloom::Fade)