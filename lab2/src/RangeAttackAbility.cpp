#include "RangeAttackAbility.h"
#include "Robot.h"

int RangeAttackAbility::get_power()
{
	return range_attack_power_;
}

int RangeAttackAbility::get_cost()
{
	return cost_;
}

void RangeAttackAbility::do_abil(Robot& robot)
{
	robot.reduce_mana(cost_);
}

char RangeAttackAbility::ability_code()
{
	return 3;
}

void RangeAttackAbility::upgrade()
{
	range_attack_power_ += 3;
}

std::string RangeAttackAbility::get_description()
{
	return std::string(" Ability: Range attack ");
}
