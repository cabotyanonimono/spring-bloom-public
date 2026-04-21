#include "pch.h"
#include "summon_goblin.h"

#include "../../../Components/Character/Goblin/goblin.h"

void spring_bloom::goblin_king::SummonGoblin::OnEnter()
{
    m_state_machine_.lock()->SetParameter("summon_exit", false);
    
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    current_anim_name.empty() ? m_animator_->PlayAnim("Summon") : m_animator_->BlendAnim(current_anim_name, "Summon", kAnimBlendSpeed);

    auto owner = m_owner_.lock();
    auto goblin = m_enemy_manager_->SummonEnemy<Goblin>(m_owner_transform_->Position() + m_owner_transform_->Forward());
    if (goblin == nullptr)
    {
        m_state_machine_.lock()->SetParameter("summon_exit", true);

        return;
    }
    
    owner->PushGoblinCount();

    if (!m_goblins_.contains(goblin))
    {
        m_goblins_.emplace(goblin);
        goblin->on_dead.AddListener([owner](){owner->PopGoblinCount();});
    }
}
 
void spring_bloom::goblin_king::SummonGoblin::Update()
{
    auto state = m_animator_->GetState("Summon");
    if (state->HasEnded())
    {
        m_state_machine_.lock()->SetParameter("summon_exit", true);
    }
}

void spring_bloom::goblin_king::SummonGoblin::OnExit()
{
    m_cooldown_manager_->ResetCooldown(kSummon);
}

spring_bloom::goblin_king::SummonGoblin::SummonGoblin(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, std::shared_ptr<GoblinKing> owner, const std::shared_ptr<EnemyManager> &enemy_manager, std::shared_ptr<engine::Transform> owner_transform, const std::shared_ptr<Animator> &animator)
{
    m_cooldown_manager_ = cooldown_manager;
    m_owner_ = owner;
    m_enemy_manager_ = enemy_manager;
    m_owner_transform_ = owner_transform;
    m_animator_ = animator;
}