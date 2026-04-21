#pragma once
#include "attack_base.h"

namespace spring_bloom
{
class AttackNormal : public AttackBase
{
    std::string m_anim_name_;
    
public:

    std::string GetAnimName() override;
    
    void OnInspectorGui() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<AttackBase>(this),
            CEREAL_NVP(m_anim_name_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::AttackNormal, 1)