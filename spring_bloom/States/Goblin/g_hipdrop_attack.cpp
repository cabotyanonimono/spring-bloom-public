#include "pch.h"
#include "g_hipdrop_attack.h"

#include "engine_time.h"
#include "../../../Components/audio_manager.h"
#include "../../../Components/effect_manager.h"

namespace spring_bloom::goblin_king
{
void GHipDropAttack::OnEnter()
{
    GCooldownAttack::OnEnter();
    AudioManager::Play(kAudioId::kGoblinHipDrop);

    m_time_ = 0.0f;
}

void GHipDropAttack::Update()
{
    GCooldownAttack::Update();

    const auto delta_time = engine::Time::GetDeltaTime();
    m_time_ += delta_time;

    if (m_time_ >= kLandingDelayTime && !(m_time_ - kLandingDelayTime > delta_time))
    {
        ShakeParam shake_param = {};
        shake_param.amplitude = 0.5f;
        shake_param.frequency = 0.5f;
        shake_param.duration = 0.5f;

        EffectManager::Play(kEffectId::kGoblinHipDrop);
        m_camera_shake_->Play(shake_param);
    }
}

void GHipDropAttack::OnExit()
{
    GCooldownAttack::OnExit();
    m_hip_drop_time_ratio_ = -1.0f;
    m_cooldown_manager_->ResetCooldown(kHipDrop);
}

GHipDropAttack::GHipDropAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, float &hip_drop_time_ratio, const std::shared_ptr<CameraShakeComponent> &camera_shake, const kGoblinKingCooldowns cooldown_type, const float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator) : GCooldownAttack(
    cooldown_manager, cooldown_type, anim_blend_speed, attack, animator), m_hip_drop_time_ratio_(hip_drop_time_ratio)
{
    m_camera_shake_ = camera_shake;
}
}