#include "pch.h"
#include "attack_instance.h"

#include "engine_time.h"
#include "gui.h"
#include "../../Components/Character/character_base.h"

bool spring_bloom::AttackInstance::CanHit(const std::shared_ptr<CharacterBase> &character) const
{
    if (m_hit_map_.contains(character))
    {
        return false;
    }
    
    if (character == m_damage_info_.attacker)
    {
        return false;
    }

    if (character->HasTag(kCharacterTag::kEnemy) && m_damage_info_.attacker->HasTag(kCharacterTag::kEnemy))
    {
        return false;
    }

    return true;
}

void spring_bloom::AttackInstance::Activate()
{
    m_enabled_ = true;
    m_current_hit_index_ = 0;
    m_current_hit_timer_ = 0.0f;
    m_hit_map_.erase(m_hit_map_.begin(), m_hit_map_.end());
}

void spring_bloom::AttackInstance::OnHit(std::shared_ptr<CharacterBase> character)
{
    if (!CanHit(character))
        return;

    m_hit_map_.emplace(character);

    const auto damage = m_damage_info_.damage * m_hits_[m_current_hit_index_].second;
    on_hit.Invoke(character, damage);
    character->TakeDamage(damage);
}

void spring_bloom::AttackInstance::OnInspectorGui()
{
    if (ImGui::CollapsingHeader("Hits"))
    {
        for (auto i = 0; i < m_hits_.size(); ++i)
        {
            ImGui::PushID(i);
            engine::Gui::PropertyField("Duration", m_hits_[i].first);
            ImGui::SameLine();
            engine::Gui::PropertyField("Damage Multiply", m_hits_[i].second);
            ImGui::PopID();
        }

        if (ImGui::Button("Add"))
        {
            m_hits_.emplace_back();
        }
        ImGui::SameLine();
        if (ImGui::Button("Remove"))
        {
            m_hits_.erase(--m_hits_.end());
        }
    }
}

void spring_bloom::AttackInstance::Update()
{
    m_current_hit_timer_ += engine::Time::GetDeltaTime();

    if (m_current_hit_timer_ >= m_hits_[m_current_hit_index_].first)
    {
        ++m_current_hit_index_;
        m_hit_map_.erase(m_hit_map_.begin(), m_hit_map_.end());
    }

    if (m_current_hit_index_ >= m_hits_.size())
    {
        m_enabled_ = false;
    }
}

void spring_bloom::AttackInstance::Initialize()
{
    on_hit.Clear();
}

void spring_bloom::AttackInstance::SetDamageInfo(const DamageInfo &damage_info)
{
    m_damage_info_ = damage_info;
}

bool spring_bloom::AttackInstance::HasEnded() const
{
    return !m_enabled_;
}
