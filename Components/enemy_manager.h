#pragma once
#include "game_object.h"
#include "Asset/asset_ptr.h"
#include "Character/enemy_base.h"
#include "Components/component.h"
#include "Physics/rigidbody_component.h"

namespace spring_bloom
{
class EnemyManager : public engine::Component
{
    inline static std::vector<engine::AssetPtr<EnemyBase>> m_enemies_;
    
public:
    
    static EnemyManager *Instance();

    std::shared_ptr<EnemyBase> FindNearestEnemy(Vector3 pos);
    void RegisterEnemy(const std::shared_ptr<EnemyBase> &enemy_base);
    void UnRegisterEnemy(const std::shared_ptr<EnemyBase> &enemy_base);
    
    template <typename T>
    requires std::is_base_of_v<EnemyBase, T>
    static std::shared_ptr<T> SummonEnemy(Vector3 pos);
    void OnInspectorGui() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_enemies_)
        );
    }
};

template <typename T>
requires std::is_base_of_v<EnemyBase, T>
std::shared_ptr<T> EnemyManager::SummonEnemy(const Vector3 pos)
{
    for (auto enemy_asset : Instance()->m_enemies_)
    {
        auto enemy = enemy_asset.CastedLock();
        const auto enemy_go = enemy->GameObject();
        auto casted_enemy = std::dynamic_pointer_cast<T>(enemy);
        if (!enemy_go->IsActiveInHierarchy() && casted_enemy == nullptr)
        {
            engine::Logger::Warn("Failed to summon goblin");
            continue;
        }
        
        enemy_go->SetActive(true);
        enemy_go->Transform()->SetPosition(pos);
        
        if (const auto enemy_rigid = enemy_go->GetComponent<engine::RigidbodyComponent>())
            enemy_rigid->SetVelocity(Vector3::Zero);

        enemy->Initialize();

        return casted_enemy;
    }
    return nullptr;
}
}

CEREAL_CLASS_VERSION(spring_bloom::EnemyManager, 1)