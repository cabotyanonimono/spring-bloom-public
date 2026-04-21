#pragma once

template <typename T>
class CooldownManager
{
    std::unordered_map<T, float> m_cooldowns_;
    std::unordered_map<T, float> m_cooldown_timers_;
    
public:

    void AddCooldown(T key, float time);
    float GetCooldown(T key);
    float GetCurrentCooldown(T key);
    void UpdateTime(float dt);
    bool IsReady(T key);
    void ResetCooldown(T key);
    void AddCooldownTime(T key, float time);
    bool TryConsume(T key);
    
};

template <typename T>
void CooldownManager<T>::AddCooldown(T key, float time)
{
    m_cooldowns_[key] = time;
    m_cooldown_timers_[key] = time;
}

template <typename T>
float CooldownManager<T>::GetCooldown(T key)
{
    return m_cooldowns_[key];
}

template <typename T>
float CooldownManager<T>::GetCurrentCooldown(T key)
{
    return m_cooldown_timers_[key];
}

template <typename T>
void CooldownManager<T>::UpdateTime(float dt)
{
    for (auto &time : m_cooldown_timers_ | std::ranges::views::values)
    {
        time = std::max(0.0f, time - dt);
    }
}

template <typename T>
bool CooldownManager<T>::IsReady(T key)
{
    auto it = m_cooldown_timers_.find(key);
    return it != m_cooldown_timers_.end() && it->second <= 0.0f;
}

template <typename T>
void CooldownManager<T>::ResetCooldown(T key)
{
    m_cooldown_timers_[key] = m_cooldowns_[key];
}

template <typename T>
void CooldownManager<T>::AddCooldownTime(T key, float time)
{
    m_cooldown_timers_[key] += time;
}

template <typename T>
bool CooldownManager<T>::TryConsume(T key)
{
    if (!IsReady(key))
        return false;

    ResetCooldown(key);
    return true;
}
