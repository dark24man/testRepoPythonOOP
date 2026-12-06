#include "TeleportAbility.h"
#include "Robot.h"

int TeleportAbility::get_power()
{
    return 0;
}

int TeleportAbility::get_cost()
{
    return cost_;
}

void TeleportAbility::do_abil(Robot& robot)
{
    robot.reduce_mana(cost_);
}

char TeleportAbility::ability_code()
{
    return 2;
}

void TeleportAbility::upgrade()
{
    if (cost_-- < 1)
        cost_ = 1;
}

std::string TeleportAbility::get_description()
{
    return std::string(" Abylity: Teleport - You can move a up to 5 squares");
}
