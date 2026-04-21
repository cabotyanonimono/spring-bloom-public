#include "pch.h"
#include "wave_motion_2d.h"
#include "engine_time.h"
#include "game_object.h"
#include "gui.h"

float spring_bloom::WaveMotion2D::CalcYPosition()
{
    return m_base_y_ + sin(engine::Time::Get()->TimeSinceStartUp() * m_speed_) * m_amplitude_;
}

void spring_bloom::WaveMotion2D::OnInspectorGui()
{
    engine::Gui::PropertyField("Amplitude", m_amplitude_);
    engine::Gui::PropertyField("Speed", m_speed_);
}

void spring_bloom::WaveMotion2D::OnAwake()
{
    m_rect_transform_ = GameObject()->GetComponent<engine::RectTransform>();
    if (m_rect_transform_ != nullptr)
    {
        m_base_y_ = m_rect_transform_->anchored_position.y;
    }
}

void spring_bloom::WaveMotion2D::OnFixedUpdate()
{
    if (m_rect_transform_ == nullptr)
    {
        return;
    }
    
    m_rect_transform_->anchored_position.y = CalcYPosition();
}

CEREAL_REGISTER_TYPE(spring_bloom::WaveMotion2D)