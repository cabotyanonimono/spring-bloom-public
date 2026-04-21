#include "pch.h"
#include "Dead.h"

namespace spring_bloom::player::state
{
void Dead::OnEnter()
{
    on_dead.Invoke();
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_animator_->BlendAnim(current_anim_name, "Dead", kAnimBlendSpeed);
}

void Dead::Update()
{
}

Dead::Dead(const std::shared_ptr<Animator> &animator)
{
    m_animator_ = animator;
}
}