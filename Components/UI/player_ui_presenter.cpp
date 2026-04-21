#include "pch.h"
#include "player_ui_presenter.h"

#include "engine_time.h"

namespace spring_bloom
{
void PlayerUiPresenter::ApplyRatio()
{
    auto player_cooldown_ = m_player_->cooldown_manager;
    auto skill_cooldown_ratio = 1 - player_cooldown_.GetCurrentCooldown(kPlayerCooldowns::kSkill) / player_cooldown_.GetCooldown(kPlayerCooldowns::kSkill);
    auto skill_cooldown_gauge = m_skill_cooldown_gauge_.CastedLock();

    skill_cooldown_gauge->SetRatio(skill_cooldown_ratio);
    skill_cooldown_gauge->SetAlpha(skill_cooldown_ratio >= 1.0f ? kCooldownChargedAlpha : kCooldownChargingAlpha);
    if (!m_is_skill_ready_up_ && skill_cooldown_ratio >= 1.0f)
    {
        OnReadyUpSkill();
    }
    m_is_skill_ready_up_ = skill_cooldown_ratio >= 1.0f;

    auto ultimate_energy_ratio = m_player_->GetCurrentUltimateEnergy() / m_player_->GetUltimateEnergy();
    auto ultimate_cooldown_gauge = m_ultimate_cooldown_gauge_.CastedLock();

    ultimate_cooldown_gauge->SetRatio(ultimate_energy_ratio);
    ultimate_cooldown_gauge->SetAlpha(ultimate_energy_ratio >= 1.0f ? kCooldownChargedAlpha : kCooldownChargingAlpha);
    if (!m_is_ultimate_ready_up_ && ultimate_energy_ratio >= 1.0f)
    {
        OnReadyUpUltimate();
    }
    m_is_ultimate_ready_up_ = ultimate_energy_ratio >= 1.0f;
}

void PlayerUiPresenter::OnReadyUpSkill()
{
    m_skill_cooldown_pop_.CastedLock()->PlayPop();
}

void PlayerUiPresenter::OnReadyUpUltimate()
{
    m_ultimate_cooldown_pop_.CastedLock()->PlayPop();
}

void PlayerUiPresenter::OnInspectorGui()
{
    engine::Gui::PropertyField("Skill Cooldown Gauge", m_skill_cooldown_gauge_);
    engine::Gui::PropertyField("Ultimate Energy Gauge", m_ultimate_cooldown_gauge_);
    engine::Gui::PropertyField("Skill Cooldown Pop", m_skill_cooldown_pop_);
    engine::Gui::PropertyField("Ultimate Cooldown Pop", m_ultimate_cooldown_pop_);
}

void PlayerUiPresenter::OnAwake()
{
    m_player_ = Player::Get();
    m_cooldown_manager_.AddCooldown(1,0.1f);
}

void PlayerUiPresenter::OnUpdate()
{
    m_cooldown_manager_.UpdateTime(engine::Time::GetDeltaTime());

    if (m_cooldown_manager_.TryConsume(1))
    {
        ApplyRatio();
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::PlayerUiPresenter)