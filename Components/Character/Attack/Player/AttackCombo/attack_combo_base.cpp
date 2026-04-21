#include "pch.h"
#include "attack_combo_base.h"

#include "gui.h"

namespace spring_bloom::player
{
void AttackComboBase::OnInspectorGui()
{
    AttackBase::OnInspectorGui();
    engine::Gui::PropertyField("Combo Start Time", m_combo_start_time_);
    engine::Gui::PropertyField("Combo Input Start Time", m_combo_input_start_time_);
}

float AttackComboBase::GetComboStartTime()
{
    return m_combo_start_time_;
}

float AttackComboBase::GetComboInputStartTime()
{
    return m_combo_input_start_time_;
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::AttackComboBase)