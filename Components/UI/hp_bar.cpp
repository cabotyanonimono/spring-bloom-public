#include "pch.h"
#include "hp_bar.h"

#include "engine_time.h"
#include "gui.h"
#include "Components/rect_transform.h"

void spring_bloom::HpBar::ApplyImageSize()
{
    const auto bar_rect = m_bar_image_.CastedLock()->GameObject()->GetComponent<engine::RectTransform>();
    const auto delay_bar_rect = m_delay_bar_image_.CastedLock()->GameObject()->GetComponent<engine::RectTransform>();
    const auto frame_rect = m_bar_frame_image_.CastedLock()->GameObject()->GetComponent<engine::RectTransform>();

    bar_rect->anchored_position = m_box_.pos;
    bar_rect->size_delta = m_box_.extents;

    delay_bar_rect->anchored_position = m_box_.pos;
    delay_bar_rect->size_delta = m_box_.extents;

    frame_rect->anchored_position = m_box_.pos;
    frame_rect->size_delta = m_box_.extents - Vector2::One;
}

void spring_bloom::HpBar::ApplyHpRatio()
{
    const auto character_status = m_character_base_.CastedLock()->status;
    const auto hp_ratio = character_status->health / character_status->max_health;
    m_bar_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("HpRatio", hp_ratio);
}

void spring_bloom::HpBar::OnInspectorGui()
{
    engine::Gui::PropertyField("Character", m_character_base_);
    engine::Gui::PropertyField("Bar Image", m_bar_image_);
    engine::Gui::PropertyField("Delay Bar Image", m_delay_bar_image_);
    engine::Gui::PropertyField("Bar Frame Image", m_bar_frame_image_);

    bool is_box_resized = false;
    if (engine::Gui::PropertyField("BarPos", m_box_.pos))
    {
        is_box_resized = true;
    }
    
    if (engine::Gui::PropertyField("BarExtents", m_box_.extents))
    {
        is_box_resized = true;
    }

    if (is_box_resized)
    {
        ApplyImageSize();
    }
}

void spring_bloom::HpBar::OnAwake()
{
    if (auto character = m_character_base_.CastedLock())
    {
        character->on_hp_changed.AddListener([this]() {
            ApplyHpRatio();
        });

        ApplyHpRatio();
    }
}

void spring_bloom::HpBar::OnUpdate()
{
    const auto character_status = m_character_base_.CastedLock()->status;
    const auto hp_ratio = character_status->health / character_status->max_health;
    if (engine::Mathf::Approximately(m_delay_hp_ratio_, hp_ratio))
    {
        return;
    }

    auto t = engine::Mathf::Clamp01(engine::Time::GetDeltaTime() * kLerpSpeed);
    m_delay_hp_ratio_ = engine::Mathf::Lerp(m_delay_hp_ratio_, hp_ratio, t);

    if (std::abs(hp_ratio - m_delay_hp_ratio_) < 0.0001f)
    {
        m_delay_hp_ratio_ = hp_ratio;
    }

    m_delay_bar_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("HpRatio", m_delay_hp_ratio_);
}

spring_bloom::HpBar::HpBar() : m_box_(Vector2(100, 100), Vector2(100, 100))
{}

CEREAL_REGISTER_TYPE(spring_bloom::HpBar)