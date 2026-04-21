#include "pch.h"
#include "ultimate_one.h"
#include "gui.h"
#include "../../../../effect_manager.h"
#include "../../../../../math_utils.h"
#include "../../../Player/player.h"
#include "../../Components/damage_area_pool.h"

namespace spring_bloom::player
{
std::string UltimateOne::GetAnimName()
{
    return "Ultimate";
}

float UltimateOne::GetEnergyCost()
{
    return m_energy_cost_;
}

void UltimateOne::OnInspectorGui()
{
    UltimateBase::OnInspectorGui();
    engine::Gui::PropertyField("CameraDirector", m_camera_director_);
    ImGui::SliderFloat("EnergyCost", &m_energy_cost_, 0, kMaxEnergyCost);
}

void UltimateOne::OnUpdate()
{
    UltimateBase::OnUpdate();
    if (m_player_ == nullptr)
    {
        m_player_ = std::dynamic_pointer_cast<Player>(m_owner_.lock());
    }

    if (m_player_ == nullptr)
        return;

    if (const auto target_enemy = m_player_->GetTargetEnemy();
        target_enemy != nullptr)
    {
        auto player_transform = m_player_->GameObject()->Transform();
        
        const auto enemy_transform = target_enemy->GameObject()->Transform();
        auto forward = enemy_transform->Position() - player_transform->Position();
        forward.y = 0;
        player_transform->SetRotation(MathUtils::LookRotationSmooth(forward, Vector3::Up, player_transform->Rotation(), 15.0f, engine::Time::GetDeltaTime()));
    }
}

void UltimateOne::OnEnabled()
{
    UltimateBase::OnEnabled();

    if (const auto camera_director = m_camera_director_.CastedLock())
        camera_director->Execute();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::UltimateOne)