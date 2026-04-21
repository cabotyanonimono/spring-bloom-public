#pragma once
#include "event.h"
#include "../../Components/animator.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::player::state
{
class Dead : public State
{
    static constexpr float kAnimBlendSpeed = 1.5f;
    std::shared_ptr<Animator> m_animator_;
    void OnEnter() override;
    void Update() override;
public:
    inline static engine::Event<> on_dead;

    Dead(const std::shared_ptr<Animator> &animator);
};
}