#include "StatusBlockAbility.h"

bool StatusBlockAbility::is_ended_status()
{
	return block_ability_ == false;
}

void StatusBlockAbility::end_turn(){}

void StatusBlockAbility::add_status(int val)
{
	block_ability_ = true;
}

int StatusBlockAbility::appliy_status(int val)
{
	block_ability_ = false;
	return 0;
}

int StatusBlockAbility::get_code_status()
{
	return 2;
}

std::string StatusBlockAbility::get_description()
{
	return std::string(" Status: Your abilities was blocked ");
}

