#pragma once
#include "../../attack_base.h"

namespace spring_bloom::player
{
class AttackComboBase : public AttackBase
{
    float m_combo_start_time_ = 0.0f;
    float m_combo_input_start_time_ = 0.0f;
    
public:

    void OnInspectorGui() override;
    
    virtual float GetComboStartTime();
    virtual float GetComboInputStartTime();

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<AttackBase>(this),
            CEREAL_NVP(m_combo_start_time_),
            CEREAL_NVP(m_combo_input_start_time_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::player::AttackComboBase, 1)