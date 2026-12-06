#include "Factory.h"

Factory::Factory(int x, int y, int len_cycle)
{
	x_ = x;
	y_ = y;
	turns_for_new_robot_ = 0;
	len_cycle_ = len_cycle;
}

void Factory::end_turn()
{
	turns_for_new_robot_++;
	if (turns_for_new_robot_ > len_cycle_)
		turns_for_new_robot_ = len_cycle_;
}

bool Factory::ready_to_create_robot()
{
	return turns_for_new_robot_ == len_cycle_;
}

void Factory::reset_cycle()
{
	turns_for_new_robot_ = 0;
}

bool Factory::check_factory(int x, int y)
{
	return ((x_ == x || x_ + 1 == x) && (y_ == y || y_ + 1 == y));
}

int Factory::get_x()
{
	return x_;
}

int Factory::get_y()
{
	return y_;
}
