#pragma once
#include "attack_combo_state.h"

namespace spring_bloom
{
class Animator;
}

namespace spring_bloom::player
{
class AttackComboBase;
}

namespace spring_bloom::player::state
{
class AttackThree : public AttackCombo
{
    
    void OnEnter() override;

public:

    AttackThree(const std::shared_ptr<AttackComboBase> &attack, const std::shared_ptr<Animator> &animator, std::shared_ptr<EnemyBase> &target_enemy, const std::shared_ptr<engine::Transform> &transform, const std::string &next_combo_enter_key_ward = "");
};
}