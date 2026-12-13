#include "HealAbility.h"
#include "Robot.h"

int HealAbility::get_power()
{
	return heal_power_;
}

int HealAbility::get_cost()
{
	return cost_;
}

void HealAbility::do_abil(Robot& robot)
{
	robot.healing(heal_power_);
	robot.reduce_mana(cost_);
}

char HealAbility::ability_code()
{
	return 1;
}

void HealAbility::upgrade()
{
	heal_power_ += 2;
}

std::string HealAbility::get_description()
{
	return std::string(" Ability: Heal ") + std::to_string(heal_power_) + " hp";
}
