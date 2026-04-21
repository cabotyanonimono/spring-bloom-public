#include "pch.h"
#include "camera_director.h"

#include "gui.h"

void spring_bloom::CameraDirector::OnInspectorGui()
{
    engine::Gui::PropertyField("CinemaBrain", m_cinema_brain_);

    if (ImGui::CollapsingHeader("CinemaCameras"))
    {
        ImGui::Indent();
        for (int i = 0; i < m_cinema_cameras_.size(); ++i)
        {
            ImGui::PushID(i);
            auto &[duration, cinema_camera] = m_cinema_cameras_[i];
            engine::Gui::PropertyField("duration", duration);
            engine::Gui::PropertyField("CinemaCamera", cinema_camera);
            ImGui::PopID();
        }
        
        if (ImGui::Button("Add"))
        {
            m_cinema_cameras_.emplace_back();
        }
        if (ImGui::Button("Remove"))
        {
            m_cinema_cameras_.erase(--m_cinema_cameras_.end());
        }
        ImGui::Unindent();
    }

    if (ImGui::Button("Test"))
    {
        Execute();
    }
}

void spring_bloom::CameraDirector::OnUpdate()
{
    auto cinema_brain = m_cinema_brain_.CastedLock();
    if (!m_executing_ || cinema_brain->Blending())
        return;

    ++m_current_camera_index_;
    if (m_cinema_cameras_.size() == m_current_camera_index_)
    {
        m_current_camera_index_ = 0;
        m_executing_ = false;
        return;
    }
    
    auto from_camera = m_cinema_cameras_[m_current_camera_index_ - 1].second;
    auto to_camera = m_cinema_cameras_[m_current_camera_index_].second;
    auto duration = m_cinema_cameras_[m_current_camera_index_].first;

    cinema_brain->Blend(from_camera.CastedLock(), to_camera.CastedLock(), duration);
}

void spring_bloom::CameraDirector::Execute()
{
    if (m_cinema_cameras_.empty())
        return;
    
    m_executing_ = true;
}

void spring_bloom::CameraDirector::AddTransition(float duration, engine::AssetPtr<engine::CinemaCameraComponent> cinema_camera)
{
    m_cinema_cameras_.emplace_back(duration, cinema_camera);
}

CEREAL_REGISTER_TYPE(spring_bloom::CameraDirector)