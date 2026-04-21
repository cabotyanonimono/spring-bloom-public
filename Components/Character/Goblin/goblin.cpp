#include "pch.h"
#include "goblin.h"
#include "engine_time.h"
#include "../../game_manager.h"
#include "../../../math_utils.h"
#include "../../../utils.h"
#include "../../../spring_bloom/States/play_animation.h"
#include "../../../spring_bloom/States/Enemy/chase.h"
#include "../../../spring_bloom/States/Goblin/g_cooldown_attack.h"
#include "../../../spring_bloom/States/Goblin/g_punch_attack.h"
#include "../../../spring_bloom/States/Goblin/rolling_attack.h"
#include "../../../spring_bloom/States/Player/Dead.h"
#include "../../spring_bloom/States/Goblin/g_idle.h"

namespace spring_bloom
{
void Goblin::SetupCooldowns()
{
    m_cooldown_manager_.AddCooldown(kAttack, m_attack_cooldown_);
}

void Goblin::UpdateStateFlags()
{
    const auto this_transform = GameObject()->Transform();
    const auto player_transform = m_player_->GameObject()->Transform();
    const auto this_to_player = player_transform->Position() - this_transform->Position();

    const auto distance = this_to_player.Length();
    const auto yaw_angle = MathUtils::YawAngle(m_rotation_transform_.CastedLock()->Forward(), this_to_player);
    
    const auto is_find = distance <= m_search_distance_;
    m_state_machine_->SetParameter("chase_enter", is_find);
    m_state_machine_->SetParameter("chase_exit", !is_find);

    const auto is_stop = distance <= m_stopping_distance_ && yaw_angle <= kAttackYawThresholdDeg;
    m_state_machine_->SetParameter("stop_enter", is_stop);
    m_state_machine_->SetParameter("stop_exit", !is_stop);

    const auto can_attack = m_cooldown_manager_.IsReady(kAttack);
    const auto is_attack = distance <= m_attack_distance_ && yaw_angle <= kAttackYawThresholdDeg && can_attack;
    m_state_machine_->SetParameter("attack_normal_enter", is_attack);
}

void Goblin::CreateStateMachine()
{
    const auto this_go = GameObject();
    const auto player_go = m_player_->GameObject();
    const auto rigidbody = this_go->GetComponent<engine::RigidbodyComponent>();
    const auto rotation_transform = m_rotation_transform_.CastedLock();

    const auto idle_state = std::make_shared<goblin_king::GIdle>(m_animator_);
    const auto chase_state = std::make_shared<enemy::state::Chase>(this_go->Transform(), rotation_transform, rigidbody, player_go->Transform(), status, m_animator_);
    const auto stop_state = std::make_shared<goblin_king::GIdle>(m_animator_);
    const auto attack_normal_state = std::make_shared<goblin_king::GPunchAttack>(&m_cooldown_manager_, kAttack, 1.0f, m_attack_normal_.CastedLock(), m_animator_);
    const auto dead_state = std::make_shared<player::state::Dead>(m_animator_);
    const auto tired_state = std::make_shared<PlayAnimation>(3.0f, "Tired", m_animator_);

    m_state_machine_->SetDefaultState(idle_state);

    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("chase_enter"), chase_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("stop_enter"), stop_state);

    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("attack_normal_enter"), attack_normal_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("stop_enter"), stop_state);
    m_state_machine_->CreateTransition(chase_state, std::make_shared<Condition>("chase_exit"), idle_state);

    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("attack_normal_enter"), attack_normal_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(stop_state, std::make_shared<Condition>("stop_exit"), chase_state);

    m_state_machine_->CreateTransition(attack_normal_state, std::make_shared<Condition>("attack_exit"), chase_state);
    m_state_machine_->CreateTransition(attack_normal_state, std::make_shared<Condition>("dead_enter"), dead_state);
}

void Goblin::Initialize()
{
    EnemyBase::Initialize();
    m_state_machine_->ResetState();
    m_state_machine_->SetParameter("dead_enter", false);
}

void Goblin::OnDead()
{
    EnemyBase::OnDead();
    m_state_machine_->SetParameter("dead_enter", true);
}

void Goblin::OnAwake()
{
    EnemyBase::OnAwake();
    m_state_machine_ = std::make_shared<StateMachine>();

    m_player_ = Player::Get();
    if (m_player_ == nullptr)
    {
        engine::Logger::Warn<Goblin>("Player not found in GameManager!");
        GameObject()->SetActive(false);
    }

    m_animator_ = GameObject()->GetComponentInChildren<Animator>();

    m_state_machine_->SetParameter("dead_enter", false);

    SetupCooldowns();
    if (m_animator_ != nullptr && m_player_ != nullptr)
        CreateStateMachine();
}

void Goblin::OnInspectorGui()
{
    EnemyBase::OnInspectorGui();
    engine::Gui::PropertyField("Search Distance", m_search_distance_);
    engine::Gui::PropertyField("Attack Distance", m_attack_distance_);
    engine::Gui::PropertyField("Attack Cooldown", m_attack_cooldown_);
    engine::Gui::PropertyField("Stopping Distance", m_stopping_distance_);
    engine::Gui::PropertyField("Rotation", m_rotation_transform_);

    if (engine::Gui::PropertyField("Attack Normal", m_attack_normal_))
    {
        if (const auto attack_normal = m_attack_normal_.CastedLock())
        {
            attack_normal->SetOwner(shared_from_base<CharacterBase>());
        }
    }
}

void Goblin::OnUpdate()
{
    const auto delta_time = engine::Time::GetDeltaTime();
    m_cooldown_manager_.UpdateTime(delta_time);
    UpdateStateFlags();

    m_state_machine_->Update();
    m_state_machine_->SetParameter("stagger_enter", false);
}

void Goblin::OnFixedUpdate()
{
    m_state_machine_->FixedUpdate();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::Goblin)