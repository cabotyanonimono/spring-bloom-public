#include "pch.h"
#include "skill_one.h"
#include "../../../Player/player.h"
#include "../../../Components/damage_area_pool.h"
#include "game_object.h"
#include "../../../../effect_manager.h"
#include "../../../../../math_utils.h"

namespace spring_bloom::player
{
std::string SkillOne::GetAnimName()
{
    return "Skill";
}

float SkillOne::GetCooldown()
{
    return m_cooldown_;
}

void SkillOne::OnInspectorGui()
{
    SkillBase::OnInspectorGui();
    ImGui::SliderFloat("EnergyCost", &m_cooldown_, 0, kMaxSkillCooldown);
}

void SkillOne::OnUpdate()
{
    SkillBase::OnUpdate();
    if (m_player_ == nullptr)
    {
        m_player_ = std::dynamic_pointer_cast<Player>(m_owner_.lock());
    }

    if (m_player_ == nullptr)
        return;

    m_timer_ += engine::Time::GetDeltaTime();
    
    if (const auto target_enemy = m_player_->GetTargetEnemy(); m_timer_ <= kToEnemyRotationTime && target_enemy != nullptr)
    {
        const auto player_transform = m_player_->GameObject()->Transform();
        
        const auto enemy_transform = target_enemy->GameObject()->Transform();
        auto forward = enemy_transform->Position() - player_transform->Position();
        forward.y = 0;
        player_transform->SetRotation(MathUtils::LookRotationSmooth(forward, Vector3::Up, player_transform->Rotation(), 15.0f, engine::Time::GetDeltaTime()));
    }
}

void SkillOne::OnEnabled()
{
    SkillBase::OnEnabled();
    m_timer_ = 0.0f;
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::SkillOne)