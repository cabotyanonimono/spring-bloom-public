#include "pch.h"
#include "title_scene_controller.h"
#include "scene_manager.h"
#include "input.h"

void spring_bloom::TitleSceneController::OnAwake()
{
    if (const auto fade = m_fade_.CastedLock())
    {
        fade->StartFadeIn();
    }
    m_bgm_.CastedLock()->Play();
}

void spring_bloom::TitleSceneController::OnInspectorGui()
{
    engine::Gui::PropertyField("Fade", m_fade_);
    engine::Gui::PropertyField("Title Bgm", m_bgm_);
    engine::Gui::PropertyField("Game Start", m_game_start_sound_);
    engine::Gui::PropertyField("Scene Transition Controller", m_scene_transition_controller_);
    if (ImGui::Button("Play"))
    {
        m_scene_transition_controller_.CastedLock()->GameObject()->SetActive(true);
    }
}

void spring_bloom::TitleSceneController::OnUpdate()
{
    if (engine::Input::GetKeyDown(DirectX::Keyboard::Space))
    {
        m_game_start_sound_.CastedLock()->Play();
        m_bgm_.CastedLock()->Stop();
        const auto scene_transition = m_scene_transition_controller_.CastedLock();
        scene_transition->Execute();
    }
}

CEREAL_REGISTER_TYPE(spring_bloom::TitleSceneController)