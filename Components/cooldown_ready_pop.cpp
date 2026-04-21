#include "pch.h"
#include "cooldown_ready_pop.h"

#include "Components/rect_transform.h"

void spring_bloom::CooldownReadyPop::PlayPop()
{
    if (m_rect_transform_ == nullptr)
        return;
    
    m_base_size_delta_ = m_rect_transform_->size_delta;
    m_pop_timer_ = 0.0f;
    m_is_enable_ = true;
}

void spring_bloom::CooldownReadyPop::OnAwake()
{
    m_rect_transform_ = GameObject()->GetComponent<engine::RectTransform>();
}

void spring_bloom::CooldownReadyPop::OnInspectorGui()
{
    engine::Gui::PropertyField("Pop Multiply", m_pop_multiply_);
    engine::Gui::PropertyField("Pop Time", m_pop_time_);
}

void spring_bloom::CooldownReadyPop::OnUpdate()
{
    if (!m_is_enable_)
    {
        return;
    }

    m_pop_timer_ += engine::Time::GetDeltaTime();
    
    if (m_pop_timer_ >= m_pop_time_)
    {
        m_is_enable_ = false;
        m_rect_transform_->size_delta = m_base_size_delta_;
        return;
    }

    const float t = m_pop_timer_ / m_pop_time_;
    float multiply = 1.0f;
    
    if (t < 0.5f)
    {
        const float rate = t / 0.5f;
        multiply = 1.0f + rate * (m_pop_multiply_ - 1.0f);
    }
    else
    {
        const float rate = (t - 0.5f) - 0.5f;
        multiply = m_pop_multiply_ + (1.0f - m_pop_multiply_) * rate;
    }
    
    m_rect_transform_->size_delta = m_base_size_delta_ * multiply;
}

CEREAL_REGISTER_TYPE(spring_bloom::CooldownReadyPop)