#pragma once
#include "../../../Components/Character/Player/player.h"
#include "../../StateMachine/state.h"

namespace spring_bloom::enemy::state
{
class Chase : public State
{
    static constexpr float kAnimBlendSpeed = 2.0f;
    static constexpr float kRotationSpeed = 15.0f;
    
    std::shared_ptr<Animator> m_animator_;
    
    Vector3 m_target_for_direction_;
    std::shared_ptr<Status> m_owner_status_;
    std::shared_ptr<engine::Transform> m_owner_transform_;
    std::shared_ptr<engine::Transform> m_rotation_transform_;
    
    std::shared_ptr<engine::RigidbodyComponent> m_owner_rigidbody_;
    std::shared_ptr<engine::Transform> m_target_transform_;

    void OnEnter() override;
    void Update() override;
    void FixedUpdate() override;
    
public:

    Chase(const std::shared_ptr<engine::Transform> &owner_transform, const std::shared_ptr<engine::Transform> &rotation_transform, const std::shared_ptr<engine::RigidbodyComponent> &owner_rigidbody, const std::shared_ptr<engine::Transform> &target_transform, const std::shared_ptr<Status> &status, const std::shared_ptr<Animator> &animator);
};
}