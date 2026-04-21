#include "pch.h"
#include "g_idle.h"

namespace spring_bloom::goblin_king
{
void GIdle::OnEnter()
{
    auto current_anim_name = m_animator_->GetCurrentAnimName();
    current_anim_name.empty() ? m_animator_->PlayAnim("Idle") : m_animator_->BlendAnim(current_anim_name, "Idle", kAnimBlendSpeed);
}

void GIdle::Update()
{
}

GIdle::GIdle(const std::shared_ptr<Animator> &animator)
{
    m_animator_ = animator;
}
}