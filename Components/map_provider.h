#pragma once
#include "Asset/asset_ptr.h"
#include "Character/GoblinKing/goblin_king.h"
#include "Components/component.h"
#include "Components/mesh_renderer.h"

namespace spring_bloom
{
class MapProvider : public engine::Component
{
    static constexpr float kVisualRadiusOffset = 1.0f;
    engine::AssetPtr<GoblinKing> m_goblin_king_;
    engine::AssetPtr<engine::MeshRenderer> m_map_mesh_renderer_;
    CooldownManager<int> m_cooldown_manager_;

public:
    
    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_map_mesh_renderer_),
           CEREAL_NVP(m_goblin_king_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::MapProvider, 1)