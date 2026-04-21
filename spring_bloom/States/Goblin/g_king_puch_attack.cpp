#include "pch.h"
#include "g_king_puch_attack.h"

#include "../../../Components/audio_manager.h"

namespace spring_bloom
{

void GKingPunchAttack::OnEnter()
{
    GCooldownAttack::OnEnter();
    AudioManager::Play(kAudioId::kGoblinKingAttack);
}

void GKingPunchAttack::OnExit()
{
    GCooldownAttack::OnExit();
    m_cooldown_manager_->ResetCooldown(kAttack);
}

GKingPunchAttack::GKingPunchAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator)
    : GCooldownAttack(cooldown_manager, cooldown_type, anim_blend_speed, attack, animator)
{
}
}