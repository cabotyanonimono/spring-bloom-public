#include "pch.h"
#include "smooth_follow.h"

#include "engine_time.h"
#include "gui.h"

namespace spring_bloom
{

void SmoothFollow::OnInspectorGui()
{
    engine::Gui::PropertyField("Target", m_target_);
    engine::Gui::PropertyField("Speed", m_speed_);
}
void SmoothFollow::OnUpdate()
{
    auto transform = GameObject()->Transform();
    auto target_transform = m_target_.CastedLock();

    if (target_transform == nullptr)
        return;

    auto pos = transform->Position();
    auto target_pos = target_transform->Position();
    pos += (target_pos - pos) * (1.0f - expf(-m_speed_ * engine::Time::GetDeltaTime()));

    transform->SetLocalPosition(pos);
}
}

CEREAL_REGISTER_TYPE(spring_bloom::SmoothFollow)