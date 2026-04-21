#include "pch.h"
#include "skill_state.h"

#include "game_object.h"
#include "../../../Components/audio_manager.h"
#include "../../../Components/effect_manager.h"
#include "../../Components/animator.h"
#include "../../StateMachine/state_machine.h"
#include "../../Components/Character/Player/player.h"

namespace spring_bloom
{
class DamageArea;
}

namespace spring_bloom::player::state
{
void Skill::OnEnter()
{
    m_timer_ = 0.0f;
    m_is_sound_played_ = false;
    
    m_skill_->GameObject()->SetActive(true);
    
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_state_machine_.lock()->SetParameter("skill_exit", false);
    m_animator_->BlendAnim(current_anim_name, "Skill", kAnimBlendSpeed);

    AudioManager::Play(kAudioId::kPlayerSkill);
    EffectManager::Play(kEffectId::kSkill);
}

void Skill::Update()
{
    m_timer_ += engine::Time::GetDeltaTime();
    
    auto state = m_animator_->GetState("Skill");
    if (state->HasEnded() || state->enabled == false)
    {
        m_state_machine_.lock()->SetParameter("skill_exit", true);
    }
}

void Skill::OnExit()
{
    m_player_cooldown_->ResetCooldown(kPlayerCooldowns::kSkill);
    m_skill_->GameObject()->SetActive(false);
}

Skill::Skill(CooldownManager<kPlayerCooldowns> *player_cooldown, const std::shared_ptr<SkillBase> &skill, const std::shared_ptr<Animator> &animator)
{
    m_player_cooldown_ = player_cooldown;
    m_skill_ = skill;
    m_animator_ = animator;
}
}