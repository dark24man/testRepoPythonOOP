#include "StatusBlockDam.h"

bool StatusBlockDam::is_ended_status()
{
	if (shield_ == 0)
		return true;
	return false;
}

void StatusBlockDam::end_turn()
{
}

void StatusBlockDam::add_status(int val)
{
	if (val != 0)
		shield_ += val;
	else
		shield_ += 5;
}

int StatusBlockDam::appliy_status(int val)
{
	shield_ -= val;
	if (shield_ < 0) {
		int cur = -shield_;
		shield_ = 0;
		return cur;
	}
	return 0;
}

int StatusBlockDam::get_code_status()
{
	return 1;
}

std::string StatusBlockDam::get_description()
{
	return " You can block " + std::to_string(shield_) + " damage\n";
}
