#pragma once
#include "../../../Components/Character/Player/player.h"
#include "../../Components/animator.h"
#include "../../Components/rotator.h"
#include "../../StateMachine/state.h"
#include "../../Character/character_status.h"
#include "Components/transform.h"
#include "Physics/rigidbody_component.h"

namespace spring_bloom
{
class Status;
}

namespace spring_bloom::player::state
{
class Avoid : public State
{
    Vector3 m_avoid_direction_;
    CooldownManager<kPlayerCooldowns> *m_player_cooldown_;
    std::shared_ptr<Animator> m_animator_;
    std::shared_ptr<Status> m_player_status_;
    std::shared_ptr<engine::Transform> m_player_transform_;
    std::shared_ptr<engine::Transform> m_camera_transform_;
    
    void OnEnter() override;
    void Update() override;
    void OnExit() override;
    
public:
    Avoid(CooldownManager<kPlayerCooldowns> *player_cooldown, const std::shared_ptr<engine::Transform> &player_transform,const std::shared_ptr<engine::Transform> &camera_transform, const std::shared_ptr<Animator> &animator, const std::shared_ptr<Status> &status);
    
};
}