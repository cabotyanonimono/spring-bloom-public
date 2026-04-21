#include "pch.h"
#include "game_scene_controller.h"

#include "audio_manager.h"

namespace spring_bloom
{
void GameSceneController::OnInspectorGui()
{
    engine::Gui::PropertyField("Game Manager", m_game_manager_);
    engine::Gui::PropertyField("Scene Transition Controller", m_scene_transition_controller_);
    engine::Gui::PropertyField("Result Screen", m_result_screen_);
    engine::Gui::PropertyField("Fade", m_fade_);
}

void GameSceneController::OnAwake()
{
    m_cooldown_manager_.AddCooldown(1, kDeadDelayTime);
    if (auto fade = m_fade_.CastedLock())
    {
        fade->StartFadeIn();
    }

    auto result_screen = m_result_screen_.CastedLock();
    result_screen->SetOnTitle(
        [this]() {
            auto scene_transition = m_scene_transition_controller_.CastedLock();
            scene_transition->SetScenePath("Resources/Scene/Title.scene");
            scene_transition->Execute();
        });

    result_screen->SetOnRetry(
        [this]() {
            auto scene_transition = m_scene_transition_controller_.CastedLock();
            scene_transition->SetScenePath("Resources/Scene/Retry.scene");
            scene_transition->Execute();
        });
}

void GameSceneController::OnUpdate()
{
    auto game_state = m_game_manager_.CastedLock()->GameState();
    if (game_state == kWin || game_state == kLose)
    {
        m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());
        if (m_cooldown_manager_.TryConsume(1))
        {
            auto result_screen = m_result_screen_.CastedLock();
            result_screen->SetIsWin(game_state == kWin);
            result_screen->GameObject()->SetActive(true);
        }
        AudioManager::Stop(kAudioId::kBattleBgm);
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::GameSceneController)