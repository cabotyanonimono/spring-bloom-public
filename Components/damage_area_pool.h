#pragma once
#include "damage_area.h"
#include "../spring_bloom/BattleSystem/attack_instance.h"
#include "Asset/asset_ptr.h"
#include "Components/transform.h"

namespace spring_bloom
{
class DamageAreaPool : public engine::Component
{
    static constexpr int kNumDamageAreas = 10;//適当に決めたダメージエリアのプールの数
    inline static std::set<int> m_free_damage_area_index_;
    inline static std::array<engine::AssetPtr<DamageArea>, kNumDamageAreas> m_damage_areas_;

public:
    void OnAwake() override;
    void OnInspectorGui() override;

    static DamageAreaPool *Instance();
    static std::shared_ptr<DamageArea> CreateDamageArea(AttackInstance *attack_instance);
    static void ReleaseDamageArea(const std::shared_ptr<DamageArea> &damage_area);
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this), CEREAL_NVP(m_damage_areas_));
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::DamageAreaPool, 1)