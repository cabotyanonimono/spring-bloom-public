#include "pch.h"
#include "g_cooldown_attack.h"

#include "../../../Components/audio_manager.h"

namespace spring_bloom::goblin_king
{

void GCooldownAttack::OnExit()
{
    Attack::OnExit();
}

GCooldownAttack::GCooldownAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator):
Attack(anim_blend_speed, attack, animator)
{
    m_cooldown_type_ = cooldown_type;
    m_cooldown_manager_ = cooldown_manager;
}
}