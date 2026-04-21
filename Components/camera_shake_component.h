#pragma once
#include "Asset/asset_ptr.h"
#include "Components/camera_component.h"
#include "Components/component.h"

namespace spring_bloom
{
struct ShakeParam
{
    float amplitude = 0.5f;
    float frequency = 0.5f;
    float duration = 1.0f;
    float decay = 1.0f;
    Vector3 axis_mask = Vector3::One;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(CEREAL_NVP(amplitude),
           CEREAL_NVP(frequency),
           CEREAL_NVP(duration),
           CEREAL_NVP(decay),
           CEREAL_NVP(axis_mask)
        );
    }
};

class CameraShakeComponent : public engine::Component
{
    engine::AssetPtr<engine::CameraComponent> m_camera_component_;
    std::vector<std::pair<ShakeParam, float>> m_shake_params_;
    Vector3 m_total_offset_;

public:

    void OnInspectorGui() override;
    void OnUpdate() override;
    
    void Play(const ShakeParam &shake_param);

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this), CEREAL_NVP(m_camera_component_));
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::ShakeParam, 1)
CEREAL_CLASS_VERSION(spring_bloom::CameraShakeComponent, 1)