#include "pch.h"
#include "play_animation.h"

#include "engine_time.h"
#include "../StateMachine/state_machine.h"

void spring_bloom::PlayAnimation::OnEnter()
{
    m_total_animation_time_ = 0;
    m_state_machine_.lock()->SetParameter("animation_exit", false);

    const auto current_anim_name = m_animator_->GetCurrentAnimName();

    current_anim_name.empty() ? m_animator_->PlayAnim(m_animation_name_) : m_animator_->BlendAnim(current_anim_name, m_animation_name_, m_animation_blend_speed_);
}

void spring_bloom::PlayAnimation::Update()
{
    const auto state = m_animator_->GetState(m_animation_name_);
    if (m_animation_time_ == 0)
    {
        if (state->HasEnded())
        {
            m_state_machine_.lock()->SetParameter("animation_exit", true);
        }
        return;
    }

    m_total_animation_time_ += engine::Time::GetDeltaTime();
    if (m_animation_time_ <= m_total_animation_time_)
    {
        m_state_machine_.lock()->SetParameter("animation_exit", true);
    }
}

spring_bloom::PlayAnimation::PlayAnimation(const float anim_blend_speed, const std::string &anim_name, const std::shared_ptr<Animator> &animator, const float animation_time)
{
    m_animation_blend_speed_ = anim_blend_speed;
    m_animation_name_ = anim_name;
    m_animator_ = animator;
    m_animation_time_ = animation_time;
}