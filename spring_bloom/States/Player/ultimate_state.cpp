#include "pch.h"
#include "ultimate_state.h"
#include "game_object.h"
#include "../../../Components/audio_manager.h"
#include "../../../Components/effect_manager.h"
#include "../../../Components/Character/Player/player.h"
#include "../../Components/animator.h"
#include "../../spring_bloom/StateMachine/state_machine.h"

namespace spring_bloom::player::state
{
void Ultimate::OnEnter()
{
    m_ultimate_->GameObject()->SetActive(true);
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_state_machine_.lock()->SetParameter("ultimate_exit", false);
    m_animator_->BlendAnim(current_anim_name, "Ultimate", kAnimBlendSpeed);
    
    AudioManager::Play(kAudioId::kPlayerUltimate);
    EffectManager::Play(kEffectId::kUltimate);
}

void Ultimate::Update()
{
    auto state = m_animator_->GetState("Ultimate");
    if (state->HasEnded() || state->enabled == false)
    {
        m_state_machine_.lock()->SetParameter("ultimate_exit", true);
    }
}

void Ultimate::OnExit()
{
    m_player_->ConsumeUltimateEnergy();
    m_ultimate_->GameObject()->SetActive(false);
}

Ultimate::Ultimate(const std::shared_ptr<Player> &player, const std::shared_ptr<UltimateBase> &ultimate, std::shared_ptr<Animator> animator)
{
    m_player_ = player;
    m_ultimate_ = ultimate;
    m_animator_ = animator;
}
}