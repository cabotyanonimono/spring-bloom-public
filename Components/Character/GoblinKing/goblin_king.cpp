#include "pch.h"
#include "goblin_king.h"

#include "engine_time.h"
#include "../../../math_utils.h"
#include "../../../utils.h"
#include "../../../spring_bloom/States/play_animation.h"
#include "../../../spring_bloom/States/Enemy/attack.h"
#include "../../../spring_bloom/States/Enemy/chase.h"
#include "../../../spring_bloom/States/Goblin/g_angry.h"
#include "../../../spring_bloom/States/Goblin/g_cooldown_attack.h"
#include "../../../spring_bloom/States/Goblin/g_hipdrop_attack.h"
#include "../../../spring_bloom/States/Goblin/g_hip_drop_warning.h"
#include "../../../spring_bloom/States/Goblin/g_king_puch_attack.h"
#include "../../../spring_bloom/States/Goblin/rolling_attack.h"
#include "../../../spring_bloom/States/Goblin/summon_goblin.h"
#include "../../../spring_bloom/States/Player/Dead.h"
#include "../../spring_bloom/States/Goblin/g_idle.h"

namespace spring_bloom
{
void GoblinKing::SetupCooldowns()
{
    m_cooldown_manager_.AddCooldown(kAttack, m_attack_cooldown_);
    m_cooldown_manager_.AddCooldown(kRolling, m_rolling_cooldown_);
    m_cooldown_manager_.AddCooldown(kRollingDecision, 1.0f);
    m_cooldown_manager_.AddCooldown(kHipDrop, m_hip_drop_cooldown_);
    m_cooldown_manager_.AddCooldown(kSummon, m_summon_cooldown_);
    m_cooldown_manager_.AddCooldown(kSummonDecision, 1.0f);
}

void GoblinKing::UpdateStateFlags()
{
    const auto this_transform = GameObject()->Transform();
    const auto player_transform = m_player_->GameObject()->Transform();
    const auto this_to_player = player_transform->Position() - this_transform->Position();
    const auto yaw_angle = MathUtils::YawAngle(m_rotation_transform_.CastedLock()->Forward(), this_to_player);

    const auto distance = this_to_player.Length();
    const auto is_find = distance <= m_search_distance_;
    m_state_machine_->SetParameter("chase_enter", is_find);
    m_state_machine_->SetParameter("chase_exit", !is_find);

    const auto is_stop = distance <= m_stopping_distance_ && yaw_angle <= kAttackYawThresholdDeg;
    m_state_machine_->SetParameter("stop_enter", is_stop);
    m_state_machine_->SetParameter("stop_exit", !is_stop);

    auto hp_ratio = status->health / status->max_health;

    const auto is_attack = distance <= m_hip_drop_distance_ && m_cooldown_manager_.IsReady(kAttack) && yaw_angle <= kAttackYawThresholdDeg;
    m_state_machine_->SetParameter("attack_normal_enter", is_attack);
    
    const auto is_hip_drop = distance <= m_attack_distance_ && m_cooldown_manager_.IsReady(kHipDrop) && hp_ratio <= 1.0f / 3.0f;
    m_state_machine_->SetParameter("hip_drop_enter", is_hip_drop);

    auto is_roll = false;
    if (m_cooldown_manager_.TryConsume(kRollingDecision))
    {
        is_roll = m_cooldown_manager_.IsReady(kRolling) && Utils::CheckPercent(m_roll_attack_chance_per_second_) && hp_ratio <= 2.0f / 3.0f;
    }
    m_state_machine_->SetParameter("roll_enter", is_roll);

    auto is_summon = false;
    if (m_cooldown_manager_.TryConsume(kSummonDecision))
    {
        is_summon = m_cooldown_manager_.IsReady(kSummon) && Utils::CheckPercent(m_summon_chance_per_second_) && m_max_goblin_count_ > m_current_goblin_count_;
    }
    m_state_machine_->SetParameter("summon_enter", is_summon);
}

void GoblinKing::CreateStateMachine()
{
    const auto this_go = GameObject();
    const auto player_go = m_player_->GameObject();
    const auto rigidbody = this_go->GetComponent<engine::RigidbodyComponent>();
    const auto rotation_transform = m_rotation_transform_.CastedLock();

    const auto idle_state = std::make_shared<goblin_king::GIdle>(m_animator_);
    const auto chase_state = std::make_shared<enemy::state::Chase>(this_go->Transform(), rotation_transform, rigidbody, player_go->Transform(), status, m_animator_);
    const auto stop_state = std::make_shared<goblin_king::GIdle>(m_animator_);
    const auto dead_state = std::make_shared<player::state::Dead>(m_animator_);
    const auto attack_state = std::make_shared<GKingPunchAttack>(&m_cooldown_manager_, kAttack, 1.0f, m_attack_normal_.CastedLock(), m_animator_);
    const auto angry_state = std::make_shared<goblin_king::GAngry>(1.0f, "Angry", m_animator_);
    const auto rolling_enter_state = std::make_shared<PlayAnimation>(1.0f, "RollingEnter", m_animator_);
    const auto rolling_wait_state = std::make_shared<PlayAnimation>(1.0f, "Idle", m_animator_, 0.3f);
    const auto rolling_state = std::make_shared<goblin_king::RollingAttack>(&m_cooldown_manager_, this_go->Transform(), rotation_transform, m_attack_rolling_.CastedLock(), m_animator_);
    const auto hip_drop_warning_state = std::make_shared<GHipDropWarning>(hip_drop_time_ratio, 3, m_animator_);
    const auto hip_drop_enter_state = std::make_shared<PlayAnimation>(5.0f, "HipDropEnter", m_animator_);
    const auto hip_drop_state = std::make_shared<goblin_king::GHipDropAttack>(&m_cooldown_manager_, hip_drop_time_ratio, m_camera_shake_.CastedLock(), kHipDrop, 5.0f, m_attack_hip_drop_.CastedLock(), m_animator_);
    const auto tired_state = std::make_shared<PlayAnimation>(10.0f, "Tired", m_animator_, 4.0f);
    const auto summon_enter_state = std::make_shared<PlayAnimation>(3.0f, "SummonEnter", m_animator_, 3.0f);
    const auto summon_state = std::make_shared<goblin_king::SummonGoblin>(&m_cooldown_manager_, shared_from_base<GoblinKing>(), m_enemy_manager_.CastedLock(), this_go->Transform(), m_animator_);

    m_state_machine_->SetDefaultState(idle_state);

    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("chase_enter"), chase_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("stop_enter"), stop_state);

    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("roll_enter"), angry_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("hip_drop_enter"), hip_drop_warning_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("stop_enter"), stop_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("chase_exit"), idle_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("summon_enter"), summon_enter_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("attack_normal_enter"), attack_state);

    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("roll_enter"), angry_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("stop_exit"), chase_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("hip_drop_enter"), hip_drop_warning_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("attack_normal_enter"), attack_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("summon_enter"), summon_enter_state);

    m_state_machine_->CreateTransition(attack_state, std::make_shared<Condition>("attack_exit"), tired_state);
    m_state_machine_->CreateTransition(attack_state, std::make_shared<Condition>("dead_enter"), dead_state);

    m_state_machine_->CreateTransition(angry_state, std::make_shared<Condition>("animation_exit"), rolling_wait_state);
    m_state_machine_->CreateTransition(angry_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(rolling_wait_state, std::make_shared<Condition>("animation_exit"), rolling_enter_state);
    m_state_machine_->CreateTransition(rolling_wait_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(rolling_enter_state, std::make_shared<Condition>("animation_exit"), rolling_state);
    m_state_machine_->CreateTransition(rolling_enter_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(rolling_state, std::make_shared<Condition>("roll_exit"), tired_state);
    m_state_machine_->CreateTransition(rolling_state, std::make_shared<Condition>("dead_enter"), dead_state);

    m_state_machine_->CreateTransition(hip_drop_warning_state, std::make_shared<Condition>("animation_exit"), hip_drop_enter_state);
    m_state_machine_->CreateTransition(hip_drop_warning_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(hip_drop_enter_state, std::make_shared<Condition>("animation_exit"), hip_drop_state);
    m_state_machine_->CreateTransition(hip_drop_enter_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(hip_drop_state, std::make_shared<Condition>("attack_exit"), tired_state);
    m_state_machine_->CreateTransition(hip_drop_state, std::make_shared<Condition>("dead_enter"), dead_state);

    m_state_machine_->CreateTransition(summon_enter_state, std::make_shared<Condition>("animation_exit"), summon_state);
    m_state_machine_->CreateTransition(summon_enter_state, std::make_shared<Condition>("dead_enter"), dead_state);

    m_state_machine_->CreateTransition(summon_state, std::make_shared<Condition>("summon_exit"), chase_state);
    m_state_machine_->CreateTransition(summon_state, std::make_shared<Condition>("dead_enter"), dead_state);

    m_state_machine_->CreateTransition(tired_state, std::make_shared<Condition>("animation_exit"), chase_state);
    m_state_machine_->CreateTransition(tired_state, std::make_shared<Condition>("dead_enter"), dead_state);
}

float GoblinKing::GetHipDropAttackDistance()
{
    return m_hip_drop_attack_distance_;
}

void GoblinKing::PushGoblinCount()
{
    ++m_current_goblin_count_;
}

void GoblinKing::PopGoblinCount()
{
    --m_current_goblin_count_;
}

void GoblinKing::OnDead()
{
    BossBase::OnDead();
    m_state_machine_->SetParameter("dead_enter", true);
}

void GoblinKing::OnAwake()
{
    CharacterBase::OnAwake();
    m_state_machine_ = std::make_shared<StateMachine>();
    m_attack_hip_drop_.CastedLock()->SetRadiusDamageArea(m_hip_drop_attack_distance_);
    
    m_player_ = Player::Get();
    if (m_player_ == nullptr)
    {
        engine::Logger::Warn<GoblinKing>("Player not found in GameManager!");
        GameObject()->SetActive(false);
    }

    m_animator_ = GameObject()->GetComponentInChildren<Animator>();

    m_state_machine_->SetParameter("dead_enter", false);

    SetupCooldowns();
    if (m_animator_ != nullptr && m_player_ != nullptr)
        CreateStateMachine();
}

void GoblinKing::OnInspectorGui()
{
    CharacterBase::OnInspectorGui();
    engine::Gui::PropertyField("Hip Drop Distance", m_hip_drop_distance_);
    engine::Gui::PropertyField("Search Distance", m_search_distance_);
    engine::Gui::PropertyField("Attack Distance", m_attack_distance_);
    engine::Gui::PropertyField("Attack Cooldown", m_attack_cooldown_);
    engine::Gui::PropertyField("Tired Time", m_tired_time_);
    engine::Gui::PropertyField("Roll Attack Chance", m_roll_attack_chance_per_second_);
    engine::Gui::PropertyField("Summon Chance", m_summon_chance_per_second_);
    engine::Gui::PropertyField("Hip Drop Cooldown", m_hip_drop_cooldown_);
    engine::Gui::PropertyField("HipDrop Attack Distance", m_hip_drop_attack_distance_);
    engine::Gui::PropertyField("Rolling Cooldown", m_rolling_cooldown_);
    engine::Gui::PropertyField("Summon Cooldown", m_summon_cooldown_);
    engine::Gui::PropertyField("Stopping Distance", m_stopping_distance_);
    engine::Gui::PropertyField("Max Summon Goblin Count", m_max_goblin_count_);
    engine::Gui::PropertyField("Enemy Manager", m_enemy_manager_);
    engine::Gui::PropertyField("Rotation", m_rotation_transform_);
    engine::Gui::PropertyField("Camera Shake", m_camera_shake_);

    if (engine::Gui::PropertyField("Attack Normal", m_attack_normal_))
    {
        if (const auto attack_normal = m_attack_normal_.CastedLock())
        {
            attack_normal->SetOwner(shared_from_base<CharacterBase>());
        }
    }
    
    if (engine::Gui::PropertyField("Attack Roll", m_attack_rolling_))
    {
        if (const auto attack_rolling = m_attack_rolling_.CastedLock())
        {
            attack_rolling->SetOwner(shared_from_base<CharacterBase>());
        }
    }

    if (engine::Gui::PropertyField("Attack Hip Drop", m_attack_hip_drop_))
    {
        if (const auto attack_hip_drop = m_attack_hip_drop_.CastedLock())
        {
            attack_hip_drop->SetOwner(shared_from_base<CharacterBase>());
        }
    }
}

void GoblinKing::OnUpdate()
{
    auto delta_time = engine::Time::GetDeltaTime();
    m_stagger_accumulated_ = std::max(0.0f, m_stagger_accumulated_ - m_stagger_recovery_per_second_ * delta_time);
    m_cooldown_manager_.UpdateTime(delta_time);
    UpdateStateFlags();

    m_state_machine_->Update();
    m_state_machine_->SetParameter("stagger_enter", false);
}

void GoblinKing::OnFixedUpdate()
{
    m_state_machine_->FixedUpdate();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::GoblinKing)