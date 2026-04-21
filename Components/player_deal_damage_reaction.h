#pragma once
#include "camera_shake_component.h"
#include "Asset/asset_ptr.h"
#include "Character/Player/player.h"
#include "Components/component.h"
#include "Components/effekseer_renderer.h"
#include "ThirdParty/Effekseer/include/EffekseerRendererDX11/EffekseerRendererDX11.h"

namespace spring_bloom::player
{
class PlayerDealDamageReaction : public engine::Component
{
    engine::AssetPtr<Player> m_player_;
    engine::AssetPtr<engine::EffekseerRenderer> m_effekseer_renderer_;
    engine::AssetPtr<engine::Transform> m_player_left_hand_;
    engine::AssetPtr<engine::Transform> m_player_right_hand_;

    void PlayDamageEffect(const std::shared_ptr<CharacterBase> &character_base);

public:

    void OnAwake() override;
    void OnInspectorGui() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_player_)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_effekseer_renderer_),
                CEREAL_NVP(m_player_left_hand_),
                CEREAL_NVP(m_player_right_hand_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::PlayerDealDamageReaction, 2)