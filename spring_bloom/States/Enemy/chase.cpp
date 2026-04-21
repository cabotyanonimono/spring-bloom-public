#include "pch.h"
#include "chase.h"
#include "engine_time.h"
#include "../../../math_utils.h"

namespace spring_bloom::enemy::state
{
void Chase::OnEnter()
{
    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_animator_->BlendAnim(current_anim_name, "Move", kAnimBlendSpeed);
}

void Chase::Update()
{
    m_target_for_direction_ = m_target_transform_->Position() - m_owner_transform_->Position();
}

void Chase::FixedUpdate()
{
    m_target_for_direction_.y = 0;
    m_target_for_direction_.Normalize();

    m_rotation_transform_->SetLocalRotation(MathUtils::LookRotationSmooth(m_target_for_direction_, Vector3::Up, m_rotation_transform_->Rotation(), kRotationSpeed, engine::Time::GetDeltaTime()));
    
    const auto velocity =  m_target_for_direction_ * m_owner_status_->move_speed;
    
    m_owner_transform_->SetPosition(m_owner_transform_->Position() + velocity);
}

Chase::Chase(const std::shared_ptr<engine::Transform> &owner_transform, const std::shared_ptr<engine::Transform> &rotation_transform, const std::shared_ptr<engine::RigidbodyComponent> &owner_rigidbody, const std::shared_ptr<engine::Transform> &target_transform, const std::shared_ptr<Status> &status, const std::shared_ptr<Animator> &animator)
{
    m_target_transform_ = target_transform;
    m_owner_transform_ = owner_transform;
    m_rotation_transform_ = rotation_transform;
    m_owner_rigidbody_ = owner_rigidbody;
    m_owner_status_ = status;
    m_animator_ = animator;
}
}