#pragma once
#include "../../../Components/Character/Attack/Player/Ultimate/ultimate_base.h"
#include "../../StateMachine/state.h"

namespace spring_bloom
{
class Animator;
}

namespace spring_bloom::player::state
{
class Ultimate : public State
{
    static constexpr float kAnimBlendSpeed = 3.0f;

    std::shared_ptr<UltimateBase> m_ultimate_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<Player> m_player_;

    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:

    Ultimate(const std::shared_ptr<Player> &player, const std::shared_ptr<UltimateBase> &ultimate, std::shared_ptr<Animator> animator);
};
}