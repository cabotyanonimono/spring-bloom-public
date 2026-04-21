#pragma once
#include "../play_animation.h"
#include "../../cooldown_manager.h"

namespace spring_bloom
{
class GHipDropWarning : public PlayAnimation
{
    static constexpr float kBlinkTime = 0.6f;
    static constexpr auto kWarningColor = Color(1.0f,0.1f,0.0f);
    bool m_is_warning_color_;
    float m_timer_;
    float m_wait_time_;
    float &m_hip_drop_time_ratio_;
    CooldownManager<int> m_cooldown_manager_;

    void OnEnter() override;
    void Update() override;
    
public:

    GHipDropWarning(float &hip_drop_time_ratio, float wait_time, const std::shared_ptr<Animator> &animator);
    
};
}