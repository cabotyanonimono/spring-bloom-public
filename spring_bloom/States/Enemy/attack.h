#pragma once
#include "../../../Components/animator.h"
#include "../../../Components/Character/Attack/attack_base.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::enemy::state
{
//これを使うと強制的に次のStateはattack_exitを使ってEvaluateすることになります
class Attack : public State
{
    float m_animation_blend_speed_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<AttackBase> m_attack_; //FIXME: ここなんでも入るの終わってるからどうにかするべきかもしれん 

protected:
    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:
    
    Attack(float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
    
};
}