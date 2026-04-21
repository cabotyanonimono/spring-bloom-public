#pragma once
#include "Character/Player/player.h"
#include "Components/component.h"
#include "Components/mesh_renderer.h"

namespace spring_bloom
{
class BarrierTargetProvider : public engine::Component
{
    std::shared_ptr<Player> m_player_;
    engine::AssetPtr<engine::MeshRenderer> m_barrier_mesh_renderer_;
    CooldownManager<int> m_cooldown_manager_;

public:
    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_barrier_mesh_renderer_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::BarrierTargetProvider, 1)