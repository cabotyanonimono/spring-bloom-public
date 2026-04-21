#include "pch.h"
#include "attack_one.h"

#include "attack_combo_state.h"
#include "../../../Components/audio_manager.h"

namespace spring_bloom::player::state
{
void AttackOne::OnEnter()
{
    AttackCombo::OnEnter();
    AudioManager::Play(kAudioId::kPlayerAttackOne);
}

AttackOne::AttackOne(const std::shared_ptr<AttackComboBase> &attack, const std::shared_ptr<Animator> &animator, std::shared_ptr<EnemyBase> &target_enemy, const std::shared_ptr<engine::Transform> &transform, const std::string &next_combo_enter_key_ward)
    :AttackCombo(attack, animator, target_enemy, transform, next_combo_enter_key_ward)
{
}
}