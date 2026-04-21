#include "pch.h"
#include "g_angry.h"

#include "../../../Components/audio_manager.h"
#include "../../../Components/effect_manager.h"

void spring_bloom::goblin_king::GAngry::OnEnter()
{
    PlayAnimation::OnEnter();
    AudioManager::Play(kAudioId::kGoblinAngry);
    EffectManager::Play(kEffectId::kGoblinAngry);
}

spring_bloom::goblin_king::GAngry::GAngry(const float anim_blend_speed, const std::string &anim_name, const std::shared_ptr<Animator> &animator, const float animation_time)
    :PlayAnimation(anim_blend_speed, anim_name, animator, animation_time)
{
}