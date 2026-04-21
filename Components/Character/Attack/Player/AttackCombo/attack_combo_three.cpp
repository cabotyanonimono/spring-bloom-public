#include "pch.h"
#include "attack_combo_three.h"
#include "../../Components/damage_area.h"
#include "../../../Player/player.h"

namespace spring_bloom::player
{
std::string AttackComboThree::GetAnimName()
{
    return "AttackThree";
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::AttackComboThree)