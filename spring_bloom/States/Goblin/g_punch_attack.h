#pragma once
#include "g_cooldown_attack.h"

namespace spring_bloom::goblin_king
{
class GPunchAttack : public GCooldownAttack
{
    
    void OnEnter() override;

public:
    
    GPunchAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
    
};
}