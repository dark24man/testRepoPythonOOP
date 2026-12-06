#include "StatusFire.h"

bool StatusFire::is_ended_status()
{
	if (fire_turn_ == 0)
		return true;
	return false;
}

void StatusFire::end_turn()
{
	if (fire_turn_ > 0)
		fire_turn_--;
}

void StatusFire::add_status(int val)
{
	fire_turn_ += 3;
}

int StatusFire::appliy_status(int val)
{
	return fire_damage_;
}

int StatusFire::get_code_status()
{
	return 3;
}

std::string StatusFire::get_description()
{
	return std::string(" Status: You take 2 damage at the end of turn ");
}
