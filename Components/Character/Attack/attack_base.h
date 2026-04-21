#pragma once
#include "Components/component.h"
#include "../../spring_bloom/BattleSystem/attack_instance.h"
#include "Asset/asset_ptr.h"
#include "Components/transform.h"

namespace spring_bloom
{
class Player;
}

namespace spring_bloom
{
class AttackBase : public engine::Component
{
protected:
    bool m_follow_character_damage_area_ = false;
    float m_radius_damage_area_ = 1.0f;
    Vector3 m_offset_damage_area_;
    std::weak_ptr<CharacterBase> m_owner_;
    engine::AssetPtr<engine::Transform> m_rotation_transform_;
    AttackInstance m_attack_instance_;
    std::shared_ptr<DamageArea> m_damage_area_;

    void ApplyDamageAreaRadius() const;
    void ApplyDamageAreaPosition();

public:
    
    virtual std::string GetAnimName() = 0;

    void SetRadiusDamageArea(float radius);
    void SetOnHit(const std::function<void(std::shared_ptr<CharacterBase>, float)> &call_back);

    void OnInspectorGui() override;
    void OnUpdate() override;

    void OnEnabled() override;
    void OnDisabled() override;

    void SetOwner(const std::shared_ptr<CharacterBase> &owner);

    virtual ~AttackBase() = default;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_attack_instance_),
            CEREAL_NVP(m_owner_)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_follow_character_damage_area_),
                CEREAL_NVP(m_offset_damage_area_)
            );
        }

        if (version >= 3)
        {
            ar(
                CEREAL_NVP(m_radius_damage_area_)
            );
        }
        
        if (version >= 4)
        {
            ar(
                CEREAL_NVP(m_rotation_transform_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::AttackBase, 4)