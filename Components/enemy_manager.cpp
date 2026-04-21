#include "pch.h"
#include "enemy_manager.h"

#include "gui.h"
#include "Character/Goblin/goblin.h"

spring_bloom::EnemyManager *spring_bloom::EnemyManager::Instance()
{
    static EnemyManager enemy_manager;
    return &enemy_manager;
}

std::shared_ptr<spring_bloom::EnemyBase> spring_bloom::EnemyManager::FindNearestEnemy(const Vector3 pos)
{
    std::shared_ptr<EnemyBase> nearest_enemy;
    float distance = FLT_MAX;

    for (auto &enemy : m_enemies_)
    {
        auto casted_enemy = enemy.CastedLock();
        if (const auto to_enemy = (pos  - casted_enemy->GameObject()->Transform()->Position()).Length();
            to_enemy < distance && casted_enemy->GameObject()->IsActiveInHierarchy())
        {
            distance = to_enemy;
            nearest_enemy = casted_enemy;
        }
    }

    if (nearest_enemy == nullptr)
        engine::Logger::Warn<EnemyManager>("Nearest enemy is not found");

    return nearest_enemy;
}

void spring_bloom::EnemyManager::RegisterEnemy(const std::shared_ptr<EnemyBase> &enemy_base)
{
    m_enemies_.emplace_back(engine::AssetPtr<EnemyBase>::FromManaged(enemy_base));
}

void spring_bloom::EnemyManager::UnRegisterEnemy(const std::shared_ptr<EnemyBase> &enemy_base)
{
    std::erase_if(m_enemies_, [enemy_base](auto &a){return enemy_base == a.CastedLock();});
}

void spring_bloom::EnemyManager::OnInspectorGui()
{
    for (int i = 0; i < m_enemies_.size(); ++i)
    {
        ImGui::PushID(i);
        const std::string label = "Enemy " + std::to_string(i);
        engine::Gui::PropertyField(label.c_str(), m_enemies_[i]);
        ImGui::PopID();
    }

    if (ImGui::Button("Add"))
    {
        m_enemies_.emplace_back();
    }
    if (ImGui::Button("Summon Goblin"))
    {
        SummonEnemy<Goblin>(Vector3(0,0,0));
    }
}

CEREAL_REGISTER_TYPE(spring_bloom::EnemyManager)