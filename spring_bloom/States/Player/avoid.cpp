#include "pch.h"
#include "avoid.h"
#include "input.h"
#include "../../../Components/effect_manager.h"
#include "../../StateMachine/state_machine.h"

namespace spring_bloom::player::state
{
void Avoid::OnEnter()
{
    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_animator_->BlendAnim(current_anim_name, "Avoid", 3.0f);
    
    m_player_status_->AddEffects(EffectType::kImmune, m_animator_->GetState("Avoid")->time);
    m_state_machine_.lock()->SetParameter("avoid_exit", false);

    EffectManager::Play(kEffectId::kAvoid);
    
    Vector3 avoid_direction = Vector3::Zero;
    
    if (engine::Input::GetKey(DirectX::Keyboard::W))
        avoid_direction.z -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::S))
        avoid_direction.z += 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::A))
        avoid_direction.x -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::D))
        avoid_direction.x += 1.0f;

    if (avoid_direction.Length() == 0)
        return;
    
    auto target_dir = Vector3::Transform(avoid_direction, m_camera_transform_->Rotation());
    target_dir.y = 0.0f;
    target_dir.Normalize();

    Quaternion rot;
    Quaternion::LookRotation(target_dir, Vector3::Up, rot);
    m_player_transform_->SetRotation(rot);
}

void Avoid::Update()
{
    if (const auto state = m_animator_->GetState("Avoid");
        state->HasEnded() || state->enabled == false)
    {
        m_state_machine_.lock()->SetParameter("avoid_exit", true);
    }
}

void Avoid::OnExit()
{
    m_player_cooldown_->ResetCooldown(kPlayerCooldowns::kAvoid);
}

Avoid::Avoid(CooldownManager<kPlayerCooldowns> *player_cooldown, const std::shared_ptr<engine::Transform> &player_transform,const std::shared_ptr<engine::Transform> &camera_transform, const std::shared_ptr<Animator> &animator, const std::shared_ptr<Status> &status)
{
    m_player_cooldown_ = player_cooldown;
    m_player_transform_ = player_transform;
    m_camera_transform_ = camera_transform;
    m_animator_ = animator;
    m_player_status_ = status;
}
}