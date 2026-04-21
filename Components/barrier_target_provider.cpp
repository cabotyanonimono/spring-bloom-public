#include "pch.h"
#include "barrier_target_provider.h"

namespace spring_bloom
{
void BarrierTargetProvider::OnInspectorGui()
{
    engine::Gui::PropertyField("Barrier Mash Renderer", m_barrier_mesh_renderer_);
}

void BarrierTargetProvider::OnAwake()
{
    m_player_ = Player::Get();
    m_cooldown_manager_.AddCooldown(1,0.1f);
}

void BarrierTargetProvider::OnUpdate()
{
    m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());

    if (m_cooldown_manager_.TryConsume(1))
    {
        m_barrier_mesh_renderer_.CastedLock()->shared_materials[0].CastedLock()->p_shared_material_block->SetMaterialData("Player Position", m_player_->GameObject()->Transform()->Position());
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::BarrierTargetProvider)