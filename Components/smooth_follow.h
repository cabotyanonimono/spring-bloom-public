#pragma once
#include "Asset/asset_ptr.h"
#include "Components/transform.h"

namespace spring_bloom
{
class SmoothFollow : public engine::Component
{
    engine::AssetPtr<engine::Transform> m_target_;
    float m_speed_ = 5.0f;
    
public:
    void OnInspectorGui() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this), CEREAL_NVP(m_target_), CEREAL_NVP(m_speed_));
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::SmoothFollow, 1)