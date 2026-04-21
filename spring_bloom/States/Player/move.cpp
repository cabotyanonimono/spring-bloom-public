#include "pch.h"
#include "move.h"

#include "engine_time.h"
#include "../../Character/character_status.h"
#include "input.h"
#include "../../../math_utils.h"
#include "../../../Components/audio_manager.h"

namespace spring_bloom::player::state
{
void Move::OnEnter()
{
    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_animator_->BlendAnim(current_anim_name, "Move", 2.0f);
}

void Move::Update()
{
    if (!AudioManager::Playing(kAudioId::kPlayerWalk))
        AudioManager::Play(kAudioId::kPlayerWalk);

    m_move_direction_ = Vector3::Zero;
    if (engine::Input::GetKey(DirectX::Keyboard::W))
        m_move_direction_.z -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::S))
        m_move_direction_.z += 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::A))
        m_move_direction_.x -= 1.0f;
    if (engine::Input::GetKey(DirectX::Keyboard::D))
        m_move_direction_.x += 1.0f;
}

void Move::FixedUpdate()
{
    if (m_move_direction_.Length() == 0)
        return;

    m_move_direction_.Normalize();
    auto target_dir = Vector3::Transform(m_move_direction_, m_camera_transform_->Rotation());
    target_dir.y = 0;
    target_dir.Normalize();

    m_rigidbody_->GameObject()->Transform()->SetRotation(MathUtils::LookRotationSmooth(target_dir, Vector3::Up, m_rigidbody_->GameObject()->Transform()->LocalRotation(), kRotationSpeed, engine::Time::GetDeltaTime()));

    auto current_dir = m_rigidbody_->GameObject()->Transform()->Forward();

    const auto dot = target_dir.Dot(current_dir);
    const auto angle_normalized = (dot + 1.0f) * 0.5f;

    m_animator_->blend_weight = angle_normalized;
}

void Move::OnExit()
{
    AudioManager::Stop(kAudioId::kPlayerWalk);
}

Move::Move(const std::shared_ptr<engine::Transform> &transform, const std::shared_ptr<engine::RigidbodyComponent> &rigidbody, const std::shared_ptr<Animator> &animation, const std::shared_ptr<Status> &status)
{
    m_camera_transform_ = transform;
    m_rigidbody_ = rigidbody;
    m_animator_ = animation;
    m_status_ = status;
}
}