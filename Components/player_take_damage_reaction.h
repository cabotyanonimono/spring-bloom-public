#pragma once
#include "camera_shake_component.h"
#include "Asset/asset_ptr.h"
#include "Character/Player/player.h"
#include "Components/component.h"

namespace spring_bloom::player
{
class PlayerTakeDamageReaction : public engine::Component
{
    engine::AssetPtr<Player> m_player_;
    engine::AssetPtr<CameraShakeComponent> m_camera_shake_;

public:

    void OnAwake() override;
    void OnInspectorGui() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_player_),
            CEREAL_NVP(m_camera_shake_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::PlayerTakeDamageReaction, 1)