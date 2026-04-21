#pragma once
#include "../../StateMachine/state.h"

namespace spring_bloom
{
class Animator;
}

namespace spring_bloom::player
{
class Idle : public State
{
    static constexpr  float kAnimBlendSpeed = 2.0f;
    
    std::shared_ptr<Animator> m_animator_;

    void StartAnimation();
    
    void OnEnter() override;
    void Update() override;
    
public:
    Idle(const std::shared_ptr<Animator> &animator);
};
}