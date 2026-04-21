#pragma once
#include "skill_base.h"
#include "../../../../spring_bloom/BattleSystem/attack_instance.h"
#include "Physics/capsule_collider.h"

namespace spring_bloom
{
class DamageArea;
class Status;
}

namespace spring_bloom::player
{
class SkillOne : public SkillBase
{
    static constexpr float kToEnemyRotationTime = 0.4f;
    float m_timer_ = 0.0f;
    float m_cooldown_ = 8.0f;
    std::shared_ptr<Player> m_player_;
    
public:

    std::string GetAnimName() override;
    float GetCooldown() override;
    
    void OnInspectorGui() override;
    void OnUpdate() override;

    void OnEnabled() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<SkillBase>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::SkillOne, 1)