#include "pch.h"
#include "g_punch_attack.h"

#include "../../../Components/audio_manager.h"

namespace spring_bloom::goblin_king
{
void GPunchAttack::OnEnter()
{
    GCooldownAttack::OnEnter();
    AudioManager::Play(kAudioId::kGoblinAttack);
}

GPunchAttack::GPunchAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, const kGoblinKingCooldowns cooldown_type, const float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator)
    :GCooldownAttack(cooldown_manager, cooldown_type, anim_blend_speed, attack, animator)
{
}
}