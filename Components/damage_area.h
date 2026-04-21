#pragma once
#include "../spring_bloom/BattleSystem/attack_instance.h"
#include "../spring_bloom/BattleSystem/damage_info.h"
#include "Components/component.h"

namespace spring_bloom
{
class DamageArea: public engine::Component
{
    friend class DamageAreaPool;
    
    int m_damage_area_index_;
    AttackInstance *m_attack_instance_;

    void SetAttackInstance(AttackInstance *attack_instance);
    void ReleaseAttackInstance();
    
public:

    void SetPosition(Vector3 position) const;
    void SetRadius(float radius) const;
    
    void OnTriggerStay(const std::shared_ptr<engine::GameObject> &other) override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this));

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_damage_area_index_));
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::DamageArea, 2)