#include "pch.h"
#include "attack_base.h"
#include "../Player/player.h"
#include "../../Components/damage_area.h"
#include "../../Components/damage_area_pool.h"

namespace spring_bloom
{
void AttackBase::ApplyDamageAreaRadius() const
{
    m_damage_area_->SetRadius(m_radius_damage_area_);
}

void AttackBase::ApplyDamageAreaPosition()
{
    if (m_damage_area_ == nullptr)
        return;

    if (const auto character = m_owner_.lock())
    {
        const auto character_transform = character->GameObject()->Transform();
        const auto position = character_transform->Position();

        auto rotation_transform = m_rotation_transform_.CastedLock();
        const auto character_rotation = rotation_transform == nullptr ? character_transform->Rotation() : rotation_transform->Rotation();
        const auto rotate_offset = Vector3::Transform(m_offset_damage_area_, character_rotation);
        m_damage_area_->SetPosition(position + rotate_offset);
    }
}

void AttackBase::SetRadiusDamageArea(const float radius)
{
    m_radius_damage_area_ = radius;
}

void AttackBase::SetOnHit(const std::function<void(std::shared_ptr<CharacterBase>, float)> &call_back)
{
    m_attack_instance_.on_hit.AddListener(call_back);
}

void AttackBase::OnInspectorGui()
{
    m_attack_instance_.OnInspectorGui();
    ImGui::Checkbox("Follow Character", &m_follow_character_damage_area_);
    engine::Gui::PropertyField("Offset Damage Area", m_offset_damage_area_);
    engine::Gui::PropertyField("Radius Damage Area", m_radius_damage_area_);
    engine::Gui::PropertyField("Rotation Transform", m_rotation_transform_);
}

void AttackBase::OnUpdate()
{
    if (!GameObject()->IsActiveSelf())
    {
        return;
    }

    if (!m_attack_instance_.HasEnded())
    {
        m_attack_instance_.Update();
    }

    if (m_attack_instance_.HasEnded())
    {
        if (m_damage_area_ != nullptr)
        {
            DamageAreaPool::ReleaseDamageArea(m_damage_area_);
            m_damage_area_ = nullptr;
        }
    }

    if (m_follow_character_damage_area_)
    {
        ApplyDamageAreaPosition();
    }
}

void AttackBase::OnEnabled()
{
    const auto character = m_owner_.lock();
    if (character == nullptr)
        return;

    m_attack_instance_.Activate();

    DamageInfo damage_info;
    damage_info.attacker = character;
    damage_info.damage = character->status->attack_power;

    m_attack_instance_.SetDamageInfo(damage_info);
    m_damage_area_ = DamageAreaPool::CreateDamageArea(&m_attack_instance_);

    if (m_damage_area_ == nullptr)
    {
        GameObject()->SetActive(false);
        return;
    }
    
    ApplyDamageAreaRadius();
    ApplyDamageAreaPosition();
}

void AttackBase::OnDisabled()
{
    if (m_damage_area_ != nullptr)
    {
        DamageAreaPool::ReleaseDamageArea(m_damage_area_);
        m_damage_area_ = nullptr;
    }
}

void AttackBase::SetOwner(const std::shared_ptr<CharacterBase> &owner)
{
    m_owner_ = owner;
}
}

CEREAL_REGISTER_TYPE(spring_bloom::AttackBase)