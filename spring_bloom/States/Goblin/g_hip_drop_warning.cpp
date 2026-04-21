#include "pch.h"
#include "g_hip_drop_warning.h"

#include "engine_time.h"

void spring_bloom::GHipDropWarning::OnEnter()
{
    PlayAnimation::OnEnter();
    m_timer_ = 0.0f;
}

void spring_bloom::GHipDropWarning::Update()
{
    PlayAnimation::Update();
    m_timer_ += engine::Time::GetDeltaTime();
    m_hip_drop_time_ratio_ = m_timer_ / m_wait_time_;
}

spring_bloom::GHipDropWarning::GHipDropWarning(float &hip_drop_time_ratio, const float wait_time, const std::shared_ptr<Animator> &animator) : PlayAnimation(1.0f, "Idle", animator, wait_time), m_is_warning_color_(false), m_timer_(0), m_wait_time_(wait_time),
    m_hip_drop_time_ratio_(hip_drop_time_ratio)
{
    m_cooldown_manager_.AddCooldown(1, kBlinkTime);
}