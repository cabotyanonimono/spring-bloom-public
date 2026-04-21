#include "pch.h"
#include "map_provider.h"

namespace spring_bloom
{
void MapProvider::OnInspectorGui()
{
    engine::Gui::PropertyField("Map Mash Renderer", m_map_mesh_renderer_);
    engine::Gui::PropertyField("Goblin King", m_goblin_king_);
}

void MapProvider::OnAwake()
{
    m_cooldown_manager_.AddCooldown(1,0.1f);
}

void MapProvider::OnUpdate()
{
    m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());

    if (m_cooldown_manager_.TryConsume(1))
    {
        const auto material_block = m_map_mesh_renderer_.CastedLock()->shared_materials[0].CastedLock()->p_shared_material_block;
        auto goblin_king = m_goblin_king_.CastedLock();
        
        material_block->SetMaterialData("Goblin Position", goblin_king->GameObject()->Transform()->Position());
        material_block->SetMaterialData("Time Ratio", goblin_king->hip_drop_time_ratio);
        material_block->SetMaterialData("Hip Drop Distance", goblin_king->GetHipDropAttackDistance() + kVisualRadiusOffset);
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::MapProvider)