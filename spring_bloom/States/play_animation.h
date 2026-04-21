#pragma once
#include "../../Components/animator.h"
#include "../StateMachine/state.h"

namespace spring_bloom
{
//これを使うと強制的に次のStateはanimation_exitを使ってEvaluateすることになります
class PlayAnimation : public State
{
protected:
    float m_animation_blend_speed_;
    float m_animation_time_;
    float m_total_animation_time_;
    std::string m_animation_name_;
    std::shared_ptr<Animator> m_animator_;

    void OnEnter() override;
    void Update() override;
    
public:

    PlayAnimation(float anim_blend_speed, const std::string &anim_name, const std::shared_ptr<Animator> &animator, float animation_time = 0);
};
}