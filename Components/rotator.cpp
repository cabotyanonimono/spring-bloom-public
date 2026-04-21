#include "pch.h"
#include "game_object.h"
#include "rotator.h"

#include "engine_time.h"
#include "gui.h"
#include "../math_utils.h"

namespace spring_bloom
{

void Rotation::UpdateRotation()
{
    auto transform = m_target_transform_.CastedLock();
    if (transform == nullptr)
        return;

    auto look_dir = transform->Position();
    look_dir.y = 0;

    if (look_dir.LengthSquared() < 0.1f)
        return;

    look_dir.Normalize();
    GameObject()->Transform()->SetRotation(MathUtils::LookRotationSmooth(look_dir, Vector3::Up, GameObject()->Transform()->LocalRotation(), rotation_speed, engine::Time::GetDeltaTime()));
}

void Rotation::OnInspectorGui()
{
    engine::Gui::PropertyField("TargetTransform", m_target_transform_);
    engine::Gui::PropertyField("RotationSpeed", rotation_speed);
}

void Rotation::OnUpdate()
{
    UpdateRotation();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::Rotation);