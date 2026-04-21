#include "pch.h"
#include "idle.h"
#include "../../Components/animator.h"

namespace spring_bloom::player
{
void Idle::StartAnimation()
{
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    current_anim_name.empty() ? m_animator_->PlayAnim("Idle") : m_animator_->BlendAnim(current_anim_name, "Idle", kAnimBlendSpeed);
}

void Idle::OnEnter()
{
    StartAnimation();
}

void Idle::Update()
{}

Idle::Idle(const std::shared_ptr<Animator> &animator)
{
    m_animator_ = animator;
}
}