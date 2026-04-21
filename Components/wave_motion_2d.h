#pragma once
#include "Components/component.h"
#include "Components/rect_transform.h"

namespace spring_bloom
{
class WaveMotion2D : public engine::Component
{
    std::shared_ptr<engine::RectTransform> m_rect_transform_;
    float m_amplitude_ = 1.0f;
    float m_speed_ = 1.0f;
    float m_base_y_;

    float CalcYPosition();

public:

    void OnInspectorGui() override;
    void OnAwake() override;
    void OnFixedUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this));

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_amplitude_),
                CEREAL_NVP(m_speed_)
                );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::WaveMotion2D, 2)