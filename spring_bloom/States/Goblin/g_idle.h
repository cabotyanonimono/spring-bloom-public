#pragma once
#include "../../../Components/animator.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::goblin_king
{
class GIdle : public State
{
    static constexpr float kAnimBlendSpeed = 3.0f;
    std::shared_ptr<Animator> m_animator_;
    
    void OnEnter() override;
    void Update() override;
    
public:

    GIdle(const std::shared_ptr<Animator> &animator);
};
}