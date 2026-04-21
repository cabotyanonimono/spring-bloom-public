#include "pch.h"
#include "damage_area.h"

#include "Character/character_base.h"
#include "game_object.h"
#include "Physics/capsule_collider.h"

namespace spring_bloom
{
void DamageArea::SetAttackInstance(AttackInstance *attack_instance)
{
    m_attack_instance_ = attack_instance;
}

void DamageArea::ReleaseAttackInstance()
{
    const auto collider = GameObject()->GetComponent<engine::CapsuleCollider>();
    collider->SetOffset(Vector3::Zero);
    if (m_attack_instance_ != nullptr)
    {
        m_attack_instance_ = nullptr;
    }
}

void DamageArea::SetPosition(const Vector3 position) const
{
    const auto collider = GameObject()->GetComponent<engine::CapsuleCollider>();
    collider->SetOffset(position);
}

void DamageArea::SetRadius(const float radius) const
{
    const auto capsule_collider = GameObject()->GetComponent<engine::CapsuleCollider>();

    capsule_collider->SetRadius(radius);
}

void DamageArea::OnTriggerStay(const std::shared_ptr<engine::GameObject> &other)
{
    const auto character = other->GetComponent<CharacterBase>();
    if (character == nullptr)
        return;

    if (m_attack_instance_ != nullptr)
    {
        m_attack_instance_->OnHit(character);
    }
}
}

CEREAL_REGISTER_TYPE(spring_bloom::DamageArea);