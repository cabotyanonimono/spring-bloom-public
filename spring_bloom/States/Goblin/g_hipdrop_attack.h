#pragma once
#include "g_cooldown_attack.h"
#include "../../../Components/camera_shake_component.h"

namespace spring_bloom::goblin_king
{
class
GHipDropAttack : public GCooldownAttack
{
    static constexpr float kLandingDelayTime = 0.1f;
    
    std::shared_ptr<CameraShakeComponent> m_camera_shake_;
    float m_time_ = 0.0f;
    float &m_hip_drop_time_ratio_;
    
    void OnEnter() override;
    void Update() override;
    void OnExit() override;

public:
    GHipDropAttack(CooldownManager<kGoblinKingCooldowns> *cooldown_manager, float &hip_drop_time_ratio, const std::shared_ptr<CameraShakeComponent> &camera_shake, kGoblinKingCooldowns cooldown_type, float anim_blend_speed, const std::shared_ptr<AttackBase> &attack, const std::shared_ptr<Animator> &animator);
    
};
}