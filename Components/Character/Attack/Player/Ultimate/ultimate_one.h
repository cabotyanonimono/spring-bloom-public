#pragma once
#include "ultimate_base.h"
#include "../../spring_bloom/camera_director.h"
#include "Asset/asset_ptr.h"

namespace spring_bloom
{
class DamageArea;
}

namespace spring_bloom::player
{
class UltimateOne : public UltimateBase
{
    float m_energy_cost_ = 100.0f;
    
    engine::AssetPtr<CameraDirector> m_camera_director_;
    std::shared_ptr<Player> m_player_;

public:

    std::string GetAnimName() override;
    float GetEnergyCost() override;

    void OnInspectorGui() override;
    void OnUpdate() override;
    
    void OnEnabled() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<UltimateBase>(this),
            CEREAL_NVP(m_camera_director_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::UltimateOne, 1)