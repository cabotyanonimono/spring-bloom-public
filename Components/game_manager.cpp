#include "pch.h"
#include "game_manager.h"

#include "audio_manager.h"
#include "engine_time.h"
#include "input.h"
#include "Character/Player/player.h"

spring_bloom::GameState spring_bloom::GameManager::GameState() const
{
    return m_game_state_;
}

bool spring_bloom::GameManager::IsGameOver() const
{
    return m_game_state_ == kWin || m_game_state_ == kLose;
}

void spring_bloom::GameManager::OnAwake()
{
    engine::Input::SetMouseMode(engine::kMouseMode::kLocked);
    engine::Input::SetCursorVisible(false);
    
    m_game_state_ = kPlay;
    Player::Get()->on_dead.AddListener([this](){m_game_state_ = kLose;});
    m_kill_target_.CastedLock()->on_dead.AddListener([this](){m_game_state_ = kWin;});
    AudioManager::Play(kAudioId::kBattleBgm);
}

void spring_bloom::GameManager::OnInspectorGui()
{
    engine::Gui::PropertyField("Kill Target", m_kill_target_);
}

void spring_bloom::GameManager::OnUpdate()
{
    coroutine.Update(engine::Time::GetDeltaTime());
}

CEREAL_REGISTER_TYPE(spring_bloom::GameManager)