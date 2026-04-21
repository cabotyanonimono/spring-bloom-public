#include "pch.h"
#include "attack_combo_two.h"
#include "../../Components/damage_area.h"
#include "../../../Player/player.h"

namespace spring_bloom::player
{
std::string AttackComboTwo::GetAnimName()
{
    return "AttackTwo";
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::AttackComboTwo)