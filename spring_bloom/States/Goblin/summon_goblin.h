#pragma once
#include "../../cooldown_manager.h"
#include "../../../Components/animator.h"
#include "../../../Components/enemy_manager.h"
#include "../../../Components/Character/Goblin/goblin.h"
#include "../../../Components/Character/GoblinKing/goblin_king.h"
#include "../../CooldownEnums/goblin_king_cooldowns.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::goblin_king
{
class SummonGoblin : public State
{
    static constexpr float kAnimBlendSpeed = 3.0f;
    static constexpr float kSummonPositionOffset = 8.0f;

    
    std::weak_ptr<GoblinKing> m_owner_;
    std::shared_ptr<EnemyManager> m_enemy_manager_;
    std::shared_ptr<engine::Transform> m_owner_transform_;
    std::shared_ptr<Animator> m_animator_;
    std::unordered_set<std::shared_ptr<Goblin>> m_goblins_;
    CooldownManager<kGoblinKingCooldowns> *m_cooldown_manager_;

    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:

    SummonGoblin(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, std::shared_ptr<GoblinKing> owner, const std::shared_ptr<EnemyManager> &enemy_manager, std::shared_ptr<engine::Transform> owner_transform, const std::shared_ptr<Animator> &animator);
};
}