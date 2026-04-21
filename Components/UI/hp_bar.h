#pragma once
#include "../character_base.h"
#include "../../Math/box.h"
#include "Asset/asset_ptr.h"
#include "../Character/character_base.h"
#include "Components/component.h"
#include "Components/image.h"

namespace spring_bloom
{
class HpBar : public engine::Component
{
    static constexpr float kLerpSpeed = 1.0f;
    engine::AssetPtr<CharacterBase> m_character_base_;
    float m_delay_hp_ratio_;

    Box m_box_;
    engine::AssetPtr<engine::Image> m_bar_image_;
    engine::AssetPtr<engine::Image> m_delay_bar_image_;
    engine::AssetPtr<engine::Image> m_bar_frame_image_;

    void ApplyImageSize();
    void ApplyHpRatio();

public:
    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;

    HpBar();

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_character_base_),
           CEREAL_NVP(m_box_),
           CEREAL_NVP(m_bar_image_),
           CEREAL_NVP(m_bar_frame_image_)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_delay_bar_image_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::HpBar, 2)