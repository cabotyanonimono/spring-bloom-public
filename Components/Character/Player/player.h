#pragma once
#include "../../animator.h"
#include "../character_base.h"
#include "event.h"
#include "../enemy_base.h"
#include "../../rotator.h"
#include "../../game_manager.h"
#include "../../../spring_bloom/cooldown_manager.h"
#include "../../../spring_bloom/CooldownEnums/player_cooldowns.h"
#include "../Attack/Player/Ultimate/ultimate_base.h"
#include "../Attack/Player/Skill/skill_base.h"
#include "../Attack/Player/AttackCombo/attack_combo_base.h"
#include "../../spring_bloom/StateMachine/state_machine.h"
#include "Components/camera_component.h"

namespace spring_bloom
{
class StateMachine;
class Player : public CharacterBase
{
    inline static std::weak_ptr<Player> m_player_;

    static constexpr float kEnemyFindCooldown = 0.1f;
    
    float m_ultimate_energy_ = 0.0f;
    float m_avoid_cool_down_ = 0.8f;

    std::shared_ptr<EnemyBase> m_target_enemy_ = nullptr;
    engine::AssetPtr<GameManager> m_game_manager_;
    engine::AssetPtr<engine::CameraComponent> m_player_camera_;
    engine::AssetPtr<player::AttackComboBase> m_attack_combo_one_;
    engine::AssetPtr<player::AttackComboBase> m_attack_combo_two_;
    engine::AssetPtr<player::AttackComboBase> m_attack_combo_three_;
    engine::AssetPtr<player::SkillBase> m_skill_;
    engine::AssetPtr<player::UltimateBase> m_ultimate_;

    std::shared_ptr<StateMachine> m_state_machine_;

    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<engine::AnimationComponent> m_animation_;
    
    void SetupCooldowns();
    void CreateStateMachine(std::shared_ptr<Animator> animator);
    void SetInputs();
    void OnDamage(float damage) override;
    void RecoverPlayerPosition() const;

public:
    engine::Event<std::shared_ptr<CharacterBase>, float> on_hit;
    engine::Event<> on_skill;
    CooldownManager<kPlayerCooldowns> cooldown_manager;

    static std::shared_ptr<Player> Get();

    std::shared_ptr<EnemyBase> GetTargetEnemy();
    
    float GetMaxUltimateEnergy();
    void ConsumeUltimateEnergy();
    void AddUltimateEnergy(float energy);
    
    [[nodiscard]] float GetUltimateEnergy();
    [[nodiscard]] float GetCurrentUltimateEnergy() const;
    
    void OnConstructed() override;
    void OnDeserialized() override;
    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    void OnFixedUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<CharacterBase>(this),
           CEREAL_NVP(m_ultimate_energy_),
           CEREAL_NVP(m_skill_),
           CEREAL_NVP(m_ultimate_),
           CEREAL_NVP(m_attack_combo_one_),
           CEREAL_NVP(m_attack_combo_two_),
           CEREAL_NVP(m_attack_combo_three_)
        );

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_avoid_cool_down_));
        }
        if (version >= 3)
        {
            ar(CEREAL_NVP(m_player_camera_));
        }
        if (version >= 4)
        {
            ar(CEREAL_NVP(m_game_manager_));
        }
        m_player_ = shared_from_base<Player>();
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::Player, 4)