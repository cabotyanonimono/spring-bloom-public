#include "pch.h"
#include "player.h"

#include <directxtk12/Keyboard.h>
#include "game_object.h"
#include "engine_time.h"
#include "gui.h"
#include "input.h"
#include "../../enemy_manager.h"
#include "../../../spring_bloom/States/play_animation.h"
#include "../../../spring_bloom/States/Player/attack_combo_state.h"
#include "../../../spring_bloom/States/Player/attack_one.h"
#include "../../../spring_bloom/States/Player/attack_three.h"
#include "../../../spring_bloom/States/Player/attack_two.h"
#include "../../spring_bloom/States/Player/idle.h"
#include "../../spring_bloom/States/Player/avoid.h"
#include "../../spring_bloom/States/Player/Dead.h"
#include "../../spring_bloom/States/Player/move.h"
#include "../../spring_bloom/States/Player/skill_state.h"
#include "../../spring_bloom/States/Player/ultimate_state.h"
#include "Components/camera_component.h"
#include "Physics/capsule_collider.h"
#include "Physics/physics.h"

namespace spring_bloom
{
namespace
{
bool IsMove()
{
    Vector2 direction = Vector2::Zero;
    if (engine::Input::GetKey(DirectX::Keyboard::W))
        direction.x -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::S))
        direction.x += 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::A))
        direction.y -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::D))
        direction.y += 1.0f;

    return direction.Length() > 0.0f;
}
}

void Player::SetupCooldowns()
{
    cooldown_manager.AddCooldown(kPlayerCooldowns::kAvoid, m_avoid_cool_down_);
    cooldown_manager.AddCooldown(kPlayerCooldowns::kEnemyFind, kEnemyFindCooldown);
    cooldown_manager.AddCooldown(kPlayerCooldowns::kSkill, m_skill_.CastedLock()->GetCooldown());
}

void Player::CreateStateMachine(std::shared_ptr<Animator> animator)
{
    const auto go = GameObject();
    auto rigidbody = go->GetComponent<engine::RigidbodyComponent>();
    auto camera_transform = m_player_camera_.CastedLock()->GameObject()->Transform();

    m_state_machine_->SetParameter("hit_enter", false);

    const auto idle_state = std::make_shared<player::Idle>(animator);
    const auto move_state = std::make_shared<player::state::Move>(camera_transform, rigidbody, animator, status);
    const auto avoid_state = std::make_shared<player::state::Avoid>(&cooldown_manager, go->Transform(), camera_transform, animator, status);
    const auto attack_one_state = std::make_shared<player::state::AttackOne>(m_attack_combo_one_.CastedLock(), m_animator_, m_target_enemy_, go->Transform(), "attack_two_enter");
    const auto attack_two_state = std::make_shared<player::state::AttackTwo>(m_attack_combo_two_.CastedLock(), m_animator_, m_target_enemy_, go->Transform(), "attack_three_enter");
    const auto attack_three_state = std::make_shared<player::state::AttackThree>(m_attack_combo_three_.CastedLock(), m_animator_, m_target_enemy_, go->Transform(), "attack_three_enter");
    const auto skill_state = std::make_shared<player::state::Skill>(&cooldown_manager, m_skill_.CastedLock(), animator);
    const auto ultimate_state = std::make_shared<player::state::Ultimate>(shared_from_base<Player>(), m_ultimate_.CastedLock(), animator);
    const auto dead_state = std::make_shared<player::state::Dead>(animator);
    const auto hit_state = std::make_shared<PlayAnimation>(3.0f, "Hit", m_animator_);

    m_state_machine_->SetDefaultState(idle_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("move_enter"), move_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("avoid_enter"), avoid_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("attack_one_enter"), attack_one_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("skill_enter"), skill_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("ultimate_enter"), ultimate_state);
    m_state_machine_->CreateTransition(idle_state, std::make_shared<Condition>("hit_enter"), hit_state);

    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("move_enter", true), idle_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("attack_one_enter"), attack_one_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("hit_enter"), hit_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("avoid_enter"), avoid_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("dead_enter"), dead_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("skill_enter"), skill_state);
    m_state_machine_->CreateTransition(move_state, std::make_shared<Condition>("ultimate_enter"), ultimate_state);

    m_state_machine_->CreateTransition(attack_one_state, std::make_shared<Condition>("attack_exit"), idle_state);
    m_state_machine_->CreateTransition(attack_one_state, std::make_shared<Condition>("attack_two_enter"), attack_two_state);
    m_state_machine_->CreateTransition(attack_one_state, std::make_shared<Condition>("hit_enter"), hit_state);
    m_state_machine_->CreateTransition(attack_one_state, std::make_shared<Condition>("avoid_enter"), avoid_state);

    m_state_machine_->CreateTransition(attack_two_state, std::make_shared<Condition>("attack_exit"), idle_state);
    m_state_machine_->CreateTransition(attack_two_state, std::make_shared<Condition>("attack_three_enter"), attack_three_state);
    m_state_machine_->CreateTransition(attack_two_state, std::make_shared<Condition>("hit_enter"), hit_state);
    m_state_machine_->CreateTransition(attack_two_state, std::make_shared<Condition>("avoid_enter"), avoid_state);

    m_state_machine_->CreateTransition(attack_three_state, std::make_shared<Condition>("attack_exit"), idle_state);
    m_state_machine_->CreateTransition(attack_three_state, std::make_shared<Condition>("hit_enter"), hit_state);
    m_state_machine_->CreateTransition(attack_three_state, std::make_shared<Condition>("avoid_enter"), avoid_state);

    m_state_machine_->CreateTransition(skill_state, std::make_shared<Condition>("skill_exit"), idle_state);
    m_state_machine_->CreateTransition(skill_state, std::make_shared<Condition>("hit_enter"), hit_state);

    m_state_machine_->CreateTransition(ultimate_state, std::make_shared<Condition>("ultimate_exit"), idle_state);

    m_state_machine_->CreateTransition(avoid_state, std::make_shared<Condition>("avoid_exit"), idle_state);

    m_state_machine_->CreateTransition(hit_state, std::make_shared<Condition>("animation_exit"), idle_state);
}

void Player::SetInputs()
{
    if (!m_game_manager_.CastedLock()->IsGameOver())
    {
        const bool is_move = IsMove();
        const bool move_enter = is_move;
        m_state_machine_->SetParameter("move_enter", move_enter);
    }

    const auto can_use_avoid = cooldown_manager.IsReady(kPlayerCooldowns::kAvoid);
    const bool avoid_enter = engine::Input::GetKey(DirectX::Keyboard::LeftShift) && can_use_avoid;
    m_state_machine_->SetParameter("avoid_enter", avoid_enter);

    const bool attack_enter = engine::Input::GetMouseLeft();
    m_state_machine_->SetParameter("attack_one_enter", attack_enter);

    const bool dead_enter = status->health <= 0.0f;
    m_state_machine_->SetParameter("dead_enter", dead_enter);

    const bool can_use_skill = cooldown_manager.IsReady(kPlayerCooldowns::kSkill);
    const bool skill_enter = engine::Input::GetKeyDown(DirectX::Keyboard::F) && can_use_skill;
    m_state_machine_->SetParameter("skill_enter", skill_enter);

    const bool can_use_ultimate = m_ultimate_.CastedLock()->GetEnergyCost() <= m_ultimate_energy_;
    const bool ultimate_enter = engine::Input::GetKeyDown(DirectX::Keyboard::Q) && can_use_ultimate;
    m_state_machine_->SetParameter("ultimate_enter", ultimate_enter);
}

void Player::OnDamage(const float damage)
{
    CharacterBase::OnDamage(damage);
    if (damage != 0)
        m_state_machine_->SetParameter("hit_enter", true);
}

void Player::RecoverPlayerPosition() const
{
    const auto rigidbody = GameObject()->GetComponent<engine::RigidbodyComponent>();
    const auto transform = GameObject()->Transform();
    const auto position = transform->Position();

    if (transform->Position().y <= -10.0f)
    {
        transform->SetPosition(Vector3(position.x, 10.0f, position.z));
        rigidbody->SetVelocity(Vector3::Zero);
    }
}

std::shared_ptr<Player> Player::Get()
{
    return m_player_.lock();
}

std::shared_ptr<EnemyBase> Player::GetTargetEnemy()
{
    return m_target_enemy_;
}

float Player::GetMaxUltimateEnergy()
{
    if (auto ultimate = m_ultimate_.CastedLock())
    {
        return m_ultimate_.CastedLock()->GetEnergyCost();
    }

    return 0.0f;
}

void Player::ConsumeUltimateEnergy()
{
    m_ultimate_energy_ = 0.0f;
}

void Player::AddUltimateEnergy(const float energy)
{
    m_ultimate_energy_ = std::min(m_ultimate_energy_ + energy, GetMaxUltimateEnergy());
}

float Player::GetUltimateEnergy()
{
    return m_ultimate_.CastedLock()->GetEnergyCost();
}

float Player::GetCurrentUltimateEnergy() const
{
    return m_ultimate_energy_;
}

void Player::OnConstructed()
{
    m_player_ = shared_from_base<Player>();
}

void Player::OnDeserialized()
{
    m_player_ = shared_from_base<Player>();
}

void Player::OnAwake()
{
    CharacterBase::OnAwake();
    m_state_machine_ = std::make_shared<StateMachine>();
    SetTag(kCharacterTag::kPlayer);

    if (const auto collider = GameObject()->GetComponent<engine::CapsuleCollider>();
        collider != nullptr)
        collider->SetOffset(Vector3(0.0f, 0.86f, 0.0f));
    engine::Physics::SetGravity(Vector3(0.0f, -9.8f, 0.0f));

    m_animator_ = GameObject()->GetComponentInChildren<Animator>();
    m_animation_ = GameObject()->GetComponentInChildren<engine::AnimationComponent>();

    SetupCooldowns();
    CreateStateMachine(m_animator_);

    on_hit.AddListener([this](std::shared_ptr<CharacterBase> character, const float damage) {
        AddUltimateEnergy(damage);
    });
    auto call_back = [this](const std::shared_ptr<CharacterBase> &character, const float damage) {
        on_hit.Invoke(character, damage);
    };

    m_attack_combo_one_.CastedLock()->SetOnHit(call_back);
    m_attack_combo_two_.CastedLock()->SetOnHit(call_back);
    m_attack_combo_three_.CastedLock()->SetOnHit(call_back);
}

void Player::OnInspectorGui()
{
    CharacterBase::OnInspectorGui();
    engine::Gui::PropertyField("Avoid Cooldown", m_avoid_cool_down_);
    engine::Gui::PropertyField("Game Manager", m_game_manager_);
    if (engine::Gui::PropertyField("Attack One", m_attack_combo_one_))
    {
        if (auto attack_combo_one = m_attack_combo_one_.CastedLock())
        {
            attack_combo_one->SetOwner(shared_from_base<Player>());
        }
    }

    if (engine::Gui::PropertyField("Attack Two", m_attack_combo_two_))
    {
        if (const auto attack_combo_two = m_attack_combo_two_.CastedLock())
        {
            attack_combo_two->SetOwner(shared_from_base<CharacterBase>());
        }
    }
    if (engine::Gui::PropertyField("Attack Three", m_attack_combo_three_))
    {
        if (const auto attack_combo_three = m_attack_combo_three_.CastedLock())
        {
            attack_combo_three->SetOwner(shared_from_base<CharacterBase>());
        }
    }
    if (engine::Gui::PropertyField("Skill", m_skill_))
    {
        if (const auto skill = m_skill_.CastedLock())
        {
            skill->SetOwner(shared_from_base<CharacterBase>());
        }
    }
    if (engine::Gui::PropertyField("Ultimate", m_ultimate_))
    {
        if (const auto ultimate = m_ultimate_.CastedLock())
        {
            ultimate->SetOwner(shared_from_base<CharacterBase>());
        }
    }
    engine::Gui::PropertyField("Player Camera", m_player_camera_);
    ImGui::SliderFloat("Energy", &m_ultimate_energy_, 0, player::UltimateBase::kMaxEnergyCost);
}

void Player::OnUpdate()
{
    cooldown_manager.UpdateTime(engine::Time::GetDeltaTime());
    SetInputs();
    RecoverPlayerPosition();

    if (cooldown_manager.TryConsume(kPlayerCooldowns::kEnemyFind))
        m_target_enemy_ = EnemyManager::Instance()->FindNearestEnemy(GameObject()->Transform()->Position());

    if (m_animator_ != nullptr)
        m_state_machine_->SetParameter("is_blending", m_animator_->Blending());

    m_state_machine_->Update();
    m_state_machine_->SetParameter("hit_enter", false);
}

void Player::OnFixedUpdate()
{
    m_state_machine_->FixedUpdate();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::Player);