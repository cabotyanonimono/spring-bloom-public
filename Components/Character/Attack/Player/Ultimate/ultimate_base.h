#pragma once
#include "../../attack_base.h"
#include "Components/component.h"

namespace spring_bloom
{
class Player;
}

namespace spring_bloom::player
{
class UltimateBase : public AttackBase
{
protected:
    std::weak_ptr<Player> m_oner_;

public:
    static constexpr float kMaxEnergyCost = 100.0f;

    virtual float GetEnergyCost() = 0;
    
    virtual ~UltimateBase() = default;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<AttackBase>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::UltimateBase, 1)