#pragma once
#include "../../attack_base.h"
#include "Components/component.h"

namespace spring_bloom
{
class Player;
}

namespace spring_bloom::player
{
namespace state
{
class Skill;
}

class SkillBase : public AttackBase
{
    friend Player;
    
public:
    static constexpr float kMaxSkillCooldown = 100.0f;
    
    virtual float GetCooldown() = 0;
    
    virtual ~SkillBase() = default;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<AttackBase>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::SkillBase, 1)