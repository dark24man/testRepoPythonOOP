#include "AreaAttackAbility.h"
#include "Robot.h"


int AreaAttackAbility::get_cost()
{
    return cost_;
}

int AreaAttackAbility::get_power()
{
    return radius_attack_;
}

void AreaAttackAbility::do_abil(Robot& robot)
{
    robot.reduce_mana(cost_);
}

char AreaAttackAbility::ability_code()
{
    return 4;
}

void AreaAttackAbility::upgrade()
{
    radius_attack_++;
}

std::string AreaAttackAbility::get_description()
{
    return " Ability: attack around";
}
