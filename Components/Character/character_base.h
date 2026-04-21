#pragma once
#include "event.h"
#include "Components/component.h"
#include "../../spring_bloom/Character/character_status.h"
#include "../../spring_bloom/character_tag.h"

namespace spring_bloom
{
class CharacterBase : public engine::Component 
{
    kCharacterTag m_character_tag_ = {};
    
protected:
    bool m_is_alive_ = true;
    
    virtual void Initialize();
    virtual void OnDead();
    virtual void OnDamage(float damage);
    virtual void OnImmune(float damage);
    virtual float CalcDamage(float damage);

    void SetTag(kCharacterTag tag);
    
public:
    engine::Event<float> on_damage;
    engine::Event<> on_dead;
    engine::Event<> on_hp_changed;
    
    std::shared_ptr<Status> status = std::make_shared<Status>();

    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    bool IsAlive();
    
    void TakeDamage(float attack_power);
    [[nodiscard]] bool HasTag(kCharacterTag tags) const;
    [[nodiscard]] bool HasAll(kCharacterTag tags) const;

    virtual ~CharacterBase() = default;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(status)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::CharacterBase, 1)