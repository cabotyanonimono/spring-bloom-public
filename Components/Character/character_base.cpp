#include "pch.h"
#include "character_base.h"
#include "gui.h"

void spring_bloom::CharacterBase::Initialize()
{
    m_is_alive_ = true;
    status->Initialize();
}

void spring_bloom::CharacterBase::OnDead()
{
    m_is_alive_ = false;
    on_dead.Invoke();
}

void spring_bloom::CharacterBase::OnDamage(const float damage)
{
    on_damage.Invoke(damage);
    on_hp_changed.Invoke();
}

void spring_bloom::CharacterBase::OnImmune(float damage)
{
}

float spring_bloom::CharacterBase::CalcDamage(const float damage)
{
    return damage;
}

void spring_bloom::CharacterBase::OnAwake()
{
    status->StartCoroutine();
}
void spring_bloom::CharacterBase::OnInspectorGui()
{
    engine::Gui::PropertyField("power", status->attack_power);
    engine::Gui::PropertyField("speed", status->move_speed);
    engine::Gui::PropertyField("max health", status->max_health);
    engine::Gui::PropertyField("health", status->health);
}

void spring_bloom::CharacterBase::OnUpdate()
{
}

bool spring_bloom::CharacterBase::IsAlive()
{
    return m_is_alive_;
}

void spring_bloom::CharacterBase::TakeDamage(const float attack_power)
{
    auto _damage = CalcDamage(attack_power);
    if (status->HasEffects(EffectType::kImmune))
    {
        OnImmune(_damage);
        return;
    }
    status->health -= _damage;
    OnDamage(_damage);
    
    if (!m_is_alive_)
    {
        return;
    }
    
    if (status->health <= 0.0f)
    {
        OnDead();
    }
}

void spring_bloom::CharacterBase::SetTag(const kCharacterTag tag)
{
    m_character_tag_ |= tag;
}

bool spring_bloom::CharacterBase::HasTag(const kCharacterTag tags) const
{
    return (m_character_tag_ & tags) != kCharacterTag::kNone;
}

bool spring_bloom::CharacterBase::HasAll(kCharacterTag tags) const
{
    return (m_character_tag_ & tags) == tags;
}

CEREAL_REGISTER_TYPE(spring_bloom::CharacterBase);