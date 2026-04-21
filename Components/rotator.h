#pragma once
#include "Asset/asset_ptr.h"
#include "Components/component.h"
#include "Physics/rigidbody_component.h"

namespace spring_bloom
{
class Rotation : public engine::Component
{
    engine::AssetPtr<engine::Transform> m_target_transform_;
    
    void UpdateRotation();
    
public:
    float rotation_speed = 0;
    
    void OnInspectorGui() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this), CEREAL_NVP(rotation_speed));

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_target_transform_));
        }
    }
};
}


CEREAL_CLASS_VERSION(spring_bloom::Rotation, 2)