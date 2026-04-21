#pragma once
#include "../../spring_bloom/cooldown_manager.h"
#include "../Character/character_base.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"
#include "Components/image.h"

namespace spring_bloom
{
class DamagePostEffect : public engine::Component
{
    static constexpr float kIntensity = 1.0f;
    std::shared_ptr<CharacterBase> m_player_;
    CooldownManager<int> m_cooldown_manager_;
    engine::AssetPtr<engine::Image> m_image_;
    float m_fade_speed_ = 0.1f;
    float m_intensity_ = 1.0f;
    float m_time_ = 0.0f;
    
public:

    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
            CEREAL_NVP(m_image_),
            CEREAL_NVP(m_fade_speed_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::DamagePostEffect, 1)