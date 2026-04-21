#include "pch.h"
#include "rolling_attack.h"

#include "engine_time.h"
#include "../../../Components/audio_manager.h"
#include "../../../Components/effect_manager.h"
#include "../../StateMachine/state_machine.h"

namespace spring_bloom::goblin_king
{
void RollingAttack::OnEnter()
{
    m_attack_->GameObject()->SetActive(true);
    m_state_machine_.lock()->SetParameter("roll_exit", false);
    
    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    
    current_anim_name.empty() ?
    m_animator_->PlayAnim("Rolling") :
    m_animator_->BlendAnim(current_anim_name, "Rolling", kAnimBlendSpeed);

    m_anim_speed_ = 1.0f;
    const auto state = m_animator_->GetState("Rolling");
    state->speed = m_anim_speed_;
    
    AudioManager::Play(kAudioId::kGoblinRolling);
    EffectManager::Play(kEffectId::kGoblinRolling);
}

void RollingAttack::Update()
{
    m_rolling_timer_ += engine::Time::GetDeltaTime();

    if (m_rolling_timer_ >= kSpeedDownStartTime)
    {
        m_anim_speed_ = 1 - engine::Mathf::Clamp01((m_rolling_timer_ - kSpeedDownStartTime) / (m_rolling_time_ - kSpeedDownStartTime));
        const auto state = m_animator_->GetState("Rolling");

        state->speed = m_anim_speed_;
    }
    
    if (m_rolling_timer_ >= m_rolling_time_)
    {
        m_rolling_timer_ = 0.0f;
        m_state_machine_.lock()->SetParameter("roll_exit", true);
    }
}

void RollingAttack::FixedUpdate()
{
    auto direction = m_rotation_transform_->Forward();
    direction.y = 0.0f;
    const auto velocity = direction * m_rolling_speed_ * m_anim_speed_;

    m_owner_transform_->SetLocalPosition(m_owner_transform_->LocalPosition() + velocity);
}

void RollingAttack::OnExit()
{
    m_cooldown_manager_->ResetCooldown(kRolling);
    m_attack_->GameObject()->SetActive(false);
    AudioManager::Stop(kAudioId::kGoblinRolling);
}

RollingAttack::RollingAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, const std::shared_ptr<engine::Transform> &owner_transform, const std::shared_ptr<engine::Transform> &rotation_transform, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator)
{
    m_cooldown_manager_ = cooldown_manager;
    m_owner_transform_ = owner_transform;
    m_rotation_transform_ = rotation_transform;
    m_attack_ = attack;
    m_animator_ = animator;
}
}