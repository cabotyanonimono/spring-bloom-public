#pragma once
#include "g_cooldown_attack.h"

namespace spring_bloom
{
class GKingPunchAttack : public goblin_king::GCooldownAttack
{
    
    void OnEnter() override;
    void OnExit() override;

public:
    
    GKingPunchAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
    
};
}