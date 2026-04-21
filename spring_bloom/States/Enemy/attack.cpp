#include "pch.h"
#include "attack.h"

#include "../../StateMachine/state_machine.h"

void spring_bloom::enemy::state::Attack::OnEnter()
{
    m_attack_->GameObject()->SetActive(true);
    m_state_machine_.lock()->SetParameter("attack_exit", false);

    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    
    current_anim_name.empty() ?
    m_animator_->PlayAnim(m_attack_->GetAnimName()) :
    m_animator_->BlendAnim(current_anim_name, m_attack_->GetAnimName(), m_animation_blend_speed_);
}

void spring_bloom::enemy::state::Attack::Update()
{
    const auto state = m_animator_->GetState(m_attack_->GetAnimName());
    if (state->HasEnded())
    {
        m_state_machine_.lock()->SetParameter("attack_exit", true);
    }
}

void spring_bloom::enemy::state::Attack::OnExit()
{
    m_attack_->GameObject()->SetActive(false);
}

spring_bloom::enemy::state::Attack::Attack(const float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator)
{
    m_animation_blend_speed_ = anim_blend_speed;
    m_attack_ = attack;
    m_animator_ = animator;
}