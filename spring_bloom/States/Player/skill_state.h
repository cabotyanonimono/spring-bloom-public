#pragma once
#include "../../cooldown_manager.h"
#include "../../../Components/Character/Attack/Player/Skill/skill_base.h"
#include "../../CooldownEnums/player_cooldowns.h"
#include "../../StateMachine/state.h"

namespace spring_bloom
{
class EnemyBase;
class Status;
class Animator;
}

namespace spring_bloom::player::state
{
class Skill : public State
{
    static constexpr float kAnimBlendSpeed = 3.0f;

    bool m_is_sound_played_ = false;
    float m_timer_ = 0.0f;
    CooldownManager<kPlayerCooldowns> *m_player_cooldown_;
    std::shared_ptr<SkillBase> m_skill_;
    std::shared_ptr<Animator> m_animator_;
    
    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:
    
    Skill(CooldownManager<kPlayerCooldowns> *player_cooldown, const std::shared_ptr<SkillBase>& skill, const std::shared_ptr<Animator> &animator);
};
}