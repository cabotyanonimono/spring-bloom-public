#pragma once

#pragma once

#include "../boss_base.h"
#include "../../animator.h"
#include "../../../spring_bloom/CooldownEnums/goblin_king_cooldowns.h"
#include "../../spring_bloom/StateMachine/state_machine.h"
#include "../Player/player.h"

namespace spring_bloom
{
class Goblin : public EnemyBase
{
    static constexpr float kAttackYawThresholdDeg = 15.0f;
    
    float m_search_distance_ = 20.0f;
    float m_attack_distance_ = 5.0f;
    float m_attack_cooldown_ = 1.0f;
    float m_stopping_distance_ = 1.5f;
    CooldownManager<kGoblinKingCooldowns> m_cooldown_manager_;
    
    std::shared_ptr<Player> m_player_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<StateMachine> m_state_machine_;
    std::shared_ptr<engine::AnimationComponent> m_animation_;

    engine::AssetPtr<engine::Transform> m_rotation_transform_;
    engine::AssetPtr<AttackBase> m_attack_normal_;
    
    void SetupCooldowns();
    void UpdateStateFlags();
    void CreateStateMachine();

    void Initialize() override;
    
    void OnDead() override;

public:
    
    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    void OnFixedUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<CharacterBase>(this),
            CEREAL_NVP(m_attack_cooldown_),
            CEREAL_NVP(m_attack_distance_),
            CEREAL_NVP(m_search_distance_),
            CEREAL_NVP(m_stopping_distance_),
            CEREAL_NVP(m_attack_normal_));

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_rotation_transform_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::Goblin, 2)