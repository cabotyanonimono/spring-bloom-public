#pragma once
#include "../play_animation.h"

namespace spring_bloom::goblin_king
{
class GAngry : public PlayAnimation
{
    void OnEnter() override;
    
public:

    GAngry(float anim_blend_speed, const std::string &anim_name, const std::shared_ptr<Animator> &animator, float animation_time = 0);
};
}