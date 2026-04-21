#include "pch.h"
#include "character_status.h"

#include "engine_time.h"
#include "../../Components/game_manager.h"

namespace spring_bloom
{
engine::Task Status::UpdateEffects()
{
    while (true)
    {
        if (!m_effects_.empty())
        {
            for (auto it = m_effects_.begin(); it != m_effects_.end();)
            {
                auto &[effect_type, time] = *it;
                time -= engine::Time::GetDeltaTime();
                if (time <= 0.0f)
                {
                    engine::Logger::Log("effect erase success");
                    it = m_effects_.erase(it);
                }
                else
                {
                    ++it;
                }
            }
        }
        co_await engine::WaitForNextFrame();
    }
}

void Status::StartCoroutine()
{
    GameManager::coroutine.Start(UpdateEffects());
}

void Status::Initialize()
{
    health = max_health;
    m_effects_.erase(m_effects_.begin(), m_effects_.end());
}

void Status::AddEffects(EffectType effect_type, float time)
{
    auto it = m_effects_.find(effect_type);
    if (it == m_effects_.end())
    {
        m_effects_.try_emplace(effect_type, time);
        return;
    }

    auto &effect_time = it->second;
    effect_time = std::max(time, effect_time);
}

bool Status::HasEffects(const EffectType effect_type)
{
    auto it = m_effects_.find(effect_type);
    return it != m_effects_.end();
}

void Status::RemoveEffects(const EffectType effect_type)
{
    m_effects_.erase(effect_type);
}


}