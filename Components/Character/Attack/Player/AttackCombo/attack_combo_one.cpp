#include "pch.h"
#include "attack_combo_one.h"
#include "../../Components/damage_area.h"
#include "../../../Player/player.h"

namespace spring_bloom::player
{
std::string AttackComboOne::GetAnimName()
{
    return "AttackOne";
}
}

CEREAL_REGISTER_TYPE(spring_bloom::player::AttackComboOne)