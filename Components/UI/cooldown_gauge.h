#pragma once
#include "Asset/asset_ptr.h"
#include "../Character/Player/player.h"
#include "Components/component.h"
#include "Components/image.h"

namespace spring_bloom
{
class CooldownGauge : public engine::Component
{
    engine::AssetPtr<engine::Image> m_image_;

public:
    
    void SetAlpha(float alpha);
    void SetRatio(float ratio);

    void OnInspectorGui() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_image_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::CooldownGauge, 1)