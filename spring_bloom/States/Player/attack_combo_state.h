#pragma once
#include "../../../Components/animator.h"
#include "../../../Components/Character/enemy_base.h"
#include "../../../Components/Character/Attack/Player/AttackCombo/attack_combo_base.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::player::state
{
class AttackCombo : public State
{
protected:
    static constexpr float kAnimBlendSpeed = 3.0f;

    float m_timer_ = 0.0f;
    bool m_combo_enter_ = false;

    std::shared_ptr<engine::Transform> m_transform_;
    std::shared_ptr<EnemyBase> &m_target_enemy_;
    std::shared_ptr<AttackComboBase> m_attack_;
    std::shared_ptr<Animator> m_animator_;
    std::string m_next_combo_enter_key_ward_;

    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:

    AttackCombo(const std::shared_ptr<AttackComboBase> &attack, const std::shared_ptr<Animator> &animator, std::shared_ptr<EnemyBase> &target_enemy, std::shared_ptr<engine::Transform> transform, std::string next_combo_enter_key_ward = "");
    
};
}