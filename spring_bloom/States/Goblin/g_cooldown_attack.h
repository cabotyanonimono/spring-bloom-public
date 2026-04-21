#pragma once
#include "../../cooldown_manager.h"
#include "../../CooldownEnums/goblin_king_cooldowns.h"
#include "../Enemy/attack.h"

namespace spring_bloom::goblin_king
{
class GCooldownAttack : public enemy::state::Attack
{
protected:
    
    CooldownManager<kGoblinKingCooldowns> *m_cooldown_manager_;
    kGoblinKingCooldowns m_cooldown_type_;
    void OnExit() override;
    
public:
    
    GCooldownAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
};
}