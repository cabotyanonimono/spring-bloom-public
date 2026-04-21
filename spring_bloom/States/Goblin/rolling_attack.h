#pragma once
#include "../../cooldown_manager.h"
#include "../../../Components/animator.h"
#include "../../../Components/Character/Attack/attack_base.h"
#include "../../CooldownEnums/goblin_king_cooldowns.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::goblin_king
{
class RollingAttack : public State 
{
    static constexpr float kAnimBlendSpeed = 5.0f;
    static constexpr float kSpeedDownStartTime = 0.1f;

    float m_anim_speed_ = 0.0f;
    float m_rolling_timer_ = 0.0f;
    float m_rolling_time_ = 3.1f;
    float m_rolling_speed_ = 0.3f;
    CooldownManager<kGoblinKingCooldowns> *m_cooldown_manager_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<AttackBase> m_attack_;
    std::shared_ptr<engine::Transform> m_owner_transform_;
    std::shared_ptr<engine::Transform> m_rotation_transform_;

    void OnEnter() override;
    void Update() override;
    void FixedUpdate() override;
    void OnExit() override;
    
public:
    
    RollingAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, const std::shared_ptr<engine::Transform> &owner_transform, const std::shared_ptr<engine::Transform> &rotation_transform, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
};
}