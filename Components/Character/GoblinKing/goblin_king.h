#pragma once
#include "../boss_base.h"
#include "../../animator.h"
#include "../../camera_shake_component.h"
#include "../../../spring_bloom/CooldownEnums/goblin_king_cooldowns.h"
#include "../../spring_bloom/StateMachine/state_machine.h"
#include "../../Components/enemy_manager.h"
#include "../Player/player.h"
#include "Components/mesh_renderer.h"

namespace spring_bloom
{
class GoblinKing : public BossBase
{
    static constexpr float kAttackYawThresholdDeg = 15.0f;

    float m_tired_time_ = 5.0f;

    float m_stagger_threshold_ = 30.0f;
    float m_stagger_accumulated_ = 0.0f;
    float m_stagger_recovery_per_second_ = 1.0f;

    //TODO: Renameしろ
    float m_rolling_cooldown_ = 1.0f;
    float m_roll_attack_chance_per_second_ = 1.0f;

    float m_summon_cooldown_ = 1.0f;
    float m_summon_chance_per_second_ = 1.0f;
    int m_current_goblin_count_ = 0;
    int m_max_goblin_count_ = 0;

    float m_hip_drop_attack_distance_ = 10.0f;
    float m_hip_drop_distance_ = 2.0f;
    float m_search_distance_ = 20.0f;
    float m_attack_distance_ = 5.0f;
    float m_stopping_distance_ = 1.5f;

    float m_attack_cooldown_ = 1.0f;

    float m_hip_drop_cooldown_ = 1.0f;

    CooldownManager<kGoblinKingCooldowns> m_cooldown_manager_;

    std::shared_ptr<Player> m_player_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<StateMachine> m_state_machine_;
    std::shared_ptr<engine::AnimationComponent> m_animation_;

    engine::AssetPtr<CameraShakeComponent> m_camera_shake_;
    engine::AssetPtr<engine::Transform> m_rotation_transform_;
    engine::AssetPtr<EnemyManager> m_enemy_manager_;
    engine::AssetPtr<AttackBase> m_attack_normal_;
    engine::AssetPtr<AttackBase> m_attack_rolling_;
    engine::AssetPtr<AttackBase> m_attack_hip_drop_;

    void SetupCooldowns();
    void UpdateStateFlags();
    void CreateStateMachine();

    void OnDead() override;

public:

    float hip_drop_time_ratio;

    float GetHipDropAttackDistance();
    
    void PushGoblinCount();
    void PopGoblinCount();

    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    void OnFixedUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<CharacterBase>(this),
           CEREAL_NVP(m_attack_distance_),
           CEREAL_NVP(m_search_distance_)
        );

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_roll_attack_chance_per_second_),
               CEREAL_NVP(m_attack_rolling_)
            );
        }

        if (version >= 3)
        {
            ar(CEREAL_NVP(m_attack_cooldown_),
               CEREAL_NVP(m_rolling_cooldown_),
               CEREAL_NVP(m_stopping_distance_)
            );
        }

        if (version >= 4)
        {
            ar(CEREAL_NVP(m_hip_drop_cooldown_),
               CEREAL_NVP(m_hip_drop_distance_),
               CEREAL_NVP(m_attack_hip_drop_)
            );
        }

        if (version >= 5)
        {
            ar(CEREAL_NVP(m_summon_chance_per_second_),
               CEREAL_NVP(m_summon_cooldown_),
               CEREAL_NVP(m_max_goblin_count_),
               CEREAL_NVP(m_enemy_manager_)
            );
        }

        if (version >= 6)
        {
            ar(
                CEREAL_NVP(m_rotation_transform_)
            );
        }

        if (version >= 7)
        {
            ar(
                CEREAL_NVP(m_camera_shake_)
            );
        }

        if (version >= 8)
            ar(
                CEREAL_NVP(m_attack_normal_)
            );

        if (version >= 9)
            ar(
                CEREAL_NVP(m_hip_drop_attack_distance_)
            );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::GoblinKing, 9)