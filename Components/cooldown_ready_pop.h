#pragma once
#include "gui.h"
#include "Components/component.h"
#include "UI/cooldown_gauge.h"

namespace spring_bloom
{
class CooldownReadyPop : public engine::Component
{
    bool m_is_enable_ = false;
    float m_pop_time_ = 0.5f;
    float m_pop_timer_ = 0.0f;
    float m_pop_multiply_ = 1.1f;
    std::shared_ptr<engine::RectTransform> m_rect_transform_;
    Vector2 m_base_size_delta_;
    
public:
    
    void PlayPop();
    
    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_pop_time_),
           CEREAL_NVP(m_pop_multiply_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::CooldownReadyPop, 1)