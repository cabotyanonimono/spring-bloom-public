#pragma once
#include "attack_combo_base.h"

namespace spring_bloom::player
{
class AttackComboThree : public AttackComboBase
{
public:
    
    std::string GetAnimName() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<AttackComboBase>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::AttackComboThree, 1)