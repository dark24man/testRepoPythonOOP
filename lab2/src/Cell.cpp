#include "Cell.h"
#include "Board.h"
#include <random>

Cell::Cell(Board* board,int x, int y)
{
	speed_reduction_ = 1;
	impenetrable_ = false;
	board_ = board;
	was_visable_ = false;
	x_ = x;
	y_ = y;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(1, 1000);
	int z = dist(gen);
	if (z % 7 == 0)
		add_status(1);
	if (z % 11 == 0)
		add_status(3);
	if (z % 13 == 0)
		add_status(2);
	if (z % 17 == 0)
		add_status(4);
	if (z < 77 || z > 952)
		add_status(5);
}


void Cell::set_impenetrable(bool val)
{
	impenetrable_ = val;
}

bool Cell::get_impenetrable()
{
	return impenetrable_;
}

int Cell::get_speed_reduction()
{
	return speed_reduction_;
}

Robot* Cell::get_robot()
{
	if (board_ != nullptr)
		return board_->get_robot_by_coordinate(x_, y_);
	return nullptr;
}

Factory* Cell::get_factory()
{
	if (board_ != nullptr)
		return board_->get_factory_by_coordinate(x_, y_);
	return nullptr;
}

bool Cell::get_is_empty()
{
	return get_factory() == nullptr && get_robot() == nullptr && impenetrable_ == false;
}

bool Cell::get_was_visable()
{
	return was_visable_;
}

void Cell::set_was_visable(bool val)
{
	was_visable_ = val;
}

bool Cell::is_speed_redaction()
{
	return speed_reduction_ > 1;
}

void Cell::set_speed_redaction(int slow_par)
{
	speed_reduction_ = slow_par;
}

void Cell::add_status(int code)
{
	status_codes_.push_back(code);
}

void Cell::del_status(int code)
{
	std::erase(status_codes_, code);
}

int Cell::get_random_status()
{
	size_t size = status_codes_.size();
	if (size == 0)
		return -1;
	if (size == 1)
		return status_codes_[0];
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(0, 1);
	return status_codes_[dist(gen)];
}

void Cell::clear_all_status()
{
	status_codes_.clear();
}



