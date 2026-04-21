#pragma once
#include "../../spring_bloom/cooldown_manager.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"
#include "Components/image.h"

namespace spring_bloom
{
class Fade : public engine::Component
{

    CooldownManager<int> m_cooldown_manager_;
    engine::AssetPtr<engine::Image> m_image_;
    bool m_is_fade_out_ = false;
    bool m_is_enabled_ = false;
    bool m_is_first_update_ = true;
    float m_fade_speed_ = 0.1f;
    float m_fade_radius_ = 1.0f;

public:
    void StartFadeIn();
    void StartFadeOut();

    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;

    [[nodiscard]] bool IsFading() const;
    [[nodiscard]] bool HasFadeInEnded() const;
    [[nodiscard]] bool HasFadeOutEnded() const;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_fade_speed_),
            CEREAL_NVP(m_image_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::Fade, 1)