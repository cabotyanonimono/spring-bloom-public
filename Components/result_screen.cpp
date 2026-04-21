#include "pch.h"
#include "result_screen.h"

#include "audio_manager.h"
#include "input.h"

void spring_bloom::ResultScreen::OnInspectorGui()
{
    engine::Gui::PropertyField("Fade", m_fade_);
    engine::Gui::PropertyField("Title Button", m_title_button_);
    engine::Gui::PropertyField("Retry Button", m_retry_button_);
}

void spring_bloom::ResultScreen::OnEnabled()
{
    engine::Input::SetMouseMode(engine::kMouseMode::kNormal);
    engine::Input::SetCursorVisible(true);
    if (const auto fade = m_fade_.CastedLock())
    {
        fade->StartFadeOut();
    }

    AudioManager::Play(m_is_win_ ? kAudioId::kWin : kAudioId::kLose);
}

void spring_bloom::ResultScreen::SetIsWin(const bool is_win)
{
    m_is_win_ = is_win;
}

void spring_bloom::ResultScreen::SetOnTitle(const std::function<void()> &callback)
{
    m_title_button_.CastedLock()->events.AddListener(callback);
}

void spring_bloom::ResultScreen::SetOnRetry(const std::function<void()> &callback)
{
    m_retry_button_.CastedLock()->events.AddListener(callback);
}

CEREAL_REGISTER_TYPE(spring_bloom::ResultScreen)