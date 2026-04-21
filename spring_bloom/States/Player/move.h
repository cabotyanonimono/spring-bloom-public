#pragma once
#include "../../Components/Character/Player/player.h"
#include "Components/transform.h"
#include "Physics/rigidbody_component.h"

namespace spring_bloom::player::state
{
class Move : public State
{
    static constexpr float kRotationSpeed = 10.0f;
    std::shared_ptr<Status> m_status_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<engine::RigidbodyComponent> m_rigidbody_;
    std::shared_ptr<engine::Transform> m_camera_transform_;
    Vector3 m_move_direction_ = Vector3::Zero;

    void OnEnter() override;
    void Update() override;
    void FixedUpdate() override;
    void OnExit() override;
    
public:
    Move(const std::shared_ptr<engine::Transform> &transform, const std::shared_ptr<engine::RigidbodyComponent> &rigidbody, const std::shared_ptr<Animator> &animation, const std::shared_ptr<Status> &status);
    
};
}