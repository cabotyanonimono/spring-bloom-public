#include "pch.h"
#include "camera_shake_component.h"

#include "engine_time.h"
#include "gui.h"
#include "../utils.h"

namespace spring_bloom
{
void CameraShakeComponent::OnInspectorGui()
{
    engine::Gui::PropertyField("Camera", m_camera_component_);
    if (ImGui::Button("Test"))
    {
        Play(ShakeParam());
    }
}

void CameraShakeComponent::OnUpdate()
{
    const auto camera_component = m_camera_component_.CastedLock();
    const auto camera_transform = camera_component->GameObject()->Transform();
    
    camera_transform->SetLocalPosition(camera_transform->LocalPosition() - m_total_offset_);
    Vector3 current_frame_total_offset = Vector3::Zero;

    auto delta_time = engine::Time::GetDeltaTime();

    for (auto it = m_shake_params_.begin(); it != m_shake_params_.end(); )
    {
        it->second += delta_time;
        
        const auto &t = it->second;
        const auto &p = it->first;

        if (t >= p.duration)
        {
            it = m_shake_params_.erase(it);
            continue;
        }

        float intensity = p.amplitude * std::exp(-p.decay * t);
        float noise = std::sin(t * p.frequency * DirectX::XM_2PI + Utils::Random(3.14f));

        current_frame_total_offset += noise * intensity * p.axis_mask;

        ++it;
    }

    m_total_offset_ = current_frame_total_offset;
    camera_transform->SetLocalPosition(camera_transform->LocalPosition() + m_total_offset_);
}

void CameraShakeComponent::Play(const ShakeParam &shake_param)
{
    m_shake_params_.emplace_back(shake_param, 0.0f);
}
}

CEREAL_REGISTER_TYPE(spring_bloom::CameraShakeComponent)