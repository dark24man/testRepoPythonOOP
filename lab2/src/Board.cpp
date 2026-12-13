#include "Board.h"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <random>

Board::Board(Game_rule& game_rule) : rules_(game_rule)
{
	size_x_ = game_rule.get_size_x();
	size_y_ = game_rule.get_size_y();
	for (int i = 0; i < size_y_; i++) {
		for (int j = 0; j < size_x_; j++) {
			vec_cells.push_back(Cell(this, j, i));
			if ((j % 6 == 3) && (i % 4 == 1) || (j % 6 == 0) && (i % 4 == 3))
				vec_cells[calc_pos(j, i)].set_impenetrable(true);
			if (abs(i - j) % 7 == 3)
				vec_cells[calc_pos(j, i)].set_speed_redaction(2);
		}
	}
	
	current_turn_ = 0;
}

Cell& Board::get_cell(int x, int y)
{
	return vec_cells[calc_pos(x, y)];
}

int Board::get_size_x()
{
	return size_x_;
}

int Board::get_size_y()
{
	return size_y_;
}

int Board::get_current_turn()
{
	return current_turn_;
}

bool Board::add_robot(int x, int y, bool is_player, char ability)
{
	if (x < 0 || x >= size_x_ || y < 0 || y >= size_y_)
		return false;
	Cell& cell = get_cell(x, y);
	if (cell.get_is_empty() == false)
		return false;
	cell.clear_all_status();
	int cur_dam;
	if (is_player == true) {
		cur_dam = rules_.get_player_dmg();
	}
	else {
		cur_dam = rules_.get_enemy_dmg();
	}
	vec_units.push_back(Robot(rules_.get_hp(), cur_dam, is_player, rules_.get_mana(), rules_.get_speed(), rules_.get_exp_for_rang(), rules_.get_vision_range(), ability, x, y));
	return true;
}

bool Board::add_factory	(int x, int y)
{
	if (x < 0 || x >= size_x_ - 1 || y < 0 || y >= size_y_ - 1)
		return false;
	for (int i = x; i < x + 2; i++) {
		for (int j = y; j < y + 2; j++) {
			Cell& cell = get_cell(i, j);
			if (cell.get_is_empty() == false)
				return false;
		}
	}
	vec_facts.push_back(Factory(x, y, rules_.get_cycle_for_create_robot()));
	return true;
}

bool Board::move_robot(Robot& robot, int new_x, int new_y)
{
	if (new_x >= size_x_ || new_y >= size_y_ || new_x < 0 || new_y < 0)
		return false;
	if (robot.is_move_blocked() == true){
		robot.reduce_speed(robot.get_speed());
		return true;
	}
	int old_x = robot.get_x();
	int old_y = robot.get_y();
	if ((std::abs(old_x - new_x)) + (std::abs(old_y - new_y)) != 1)
		return false;
	Cell& new_cell = vec_cells[calc_pos(new_x, new_y)];
	Cell& old_cell = vec_cells[calc_pos(old_x, old_y)];
	if (new_cell.get_robot() == nullptr) {
		if (new_cell.get_impenetrable() == true)
			return false;
		if (new_cell.get_factory() != nullptr)
			return false;

		int cost_of_move = new_cell.get_speed_reduction();	
		if (cost_of_move <= robot.get_speed())
		{
			robot.move(new_x, new_y);
			robot.reduce_speed(cost_of_move);
			int status = new_cell.get_random_status();
			if (status != -1) {
				robot.add_status(status);
				new_cell.del_status(status);
			}
		}
		else
		{
			robot.reduce_speed(robot.get_speed());
		}
	}
	else
	{
		robot.interaction(new_cell.get_robot());
		robot.reduce_speed(1);
		if (new_cell.get_robot()->get_hp() == 0) {
			robot.inc_exp();
			for(auto it = vec_units.begin(); it!= vec_units.end() ;++it)
			{
				if ((*it).get_hp() == 0)
				{
					vec_units.erase(it);
					break;
				}
			}
		}
	}

	return true;
}

Robot* Board::get_next_unmoved_robot()
{
	for (int i = 0; i < vec_units.size(); i++) {
		if (vec_units[i].is_turn_ended() == false)
			return &vec_units[i];
	}
	return nullptr;
}

Robot* Board::get_robot_by_coordinate(int x, int y)
{
	for (int i = 0; i < vec_units.size(); i++) {
		if (vec_units[i].get_x() == x && vec_units[i].get_y() == y)
			return &vec_units[i];
	}
	return nullptr;
}

Factory* Board::get_factory_by_coordinate(int x, int y)
{
	for (int i = 0; i < vec_facts.size(); i++) {
		if (vec_facts[i].check_factory(x, y) == true)
			return &vec_facts[i];
	}
	return nullptr;
}

Robot* Board::get_player_robot()
{
	for (int i = 0; i < vec_units.size(); i++) {
		if (vec_units[i].get_is_player() == true)
			return &vec_units[i];
	}
	return nullptr;
}

bool Board::is_player_win()
{
	for (int i = 0; i < vec_units.size(); i++) {
		if (vec_units[i].get_is_player() == false)
			return false;
	}
	return true;
}

bool Board::is_bot_win()
{
	for (int i = 0; i < vec_units.size(); i++) {
		if (vec_units[i].get_is_player() == true)
			return false;
	}
	return true;
}

void Board::end_turn()
{
	for (int i = 0; i < vec_units.size(); i++) {
		vec_units[i].end_turn();
	}
	for (int i = 0; i < vec_facts.size(); i++) {
		vec_facts[i].end_turn();
		if (vec_facts[i].ready_to_create_robot() == true) {
			int x = vec_facts[i].get_x() - 1;
			int y = vec_facts[i].get_y() - 1;
			while (x < vec_facts[i].get_x() + 3) {
				if (add_robot(x, y++, false, rules_.get_bot_ability()) == true) {
					vec_facts[i].reset_cycle();
					break;
				}
				if (y == vec_facts[i].get_y() + 3) {
					x++;
					y = vec_facts[i].get_y() - 1;
				}
			}
		}
	}
	current_turn_++;
}

void Board::area_attack(Robot* player)
{
	int cost = player->get_cost_area_attack();
	if (cost > player->get_mana())
		return;
	player->reduce_mana(cost);
	int radius = player->get_radius_attack();
	int x = player->get_x();
	int y = player->get_y();
	for (int i = x - radius; i < x + radius + 1; i++) {
		for (int j = y - radius; j < y + radius + 1; j++) {
			if (i >= size_x_ || j >= size_y_ || i < 0 || j < 0 || (i == x && j == y)) {
				continue;
			}
			Robot* bot = get_robot_by_coordinate(i, j);
			if (bot == nullptr)
				continue;
			bot->damaging(player->get_damage());
			bot->add_status(2);
			if (bot->get_hp() == 0) 
				player->inc_exp();
		}
	}
	int f;
	do {
		f = 0;
		for (auto it = vec_units.begin(); it != vec_units.end();++it)
		{
			if ((*it).get_hp() == 0)
			{
				vec_units.erase(it);
				f = 1;
				break;
			}
		}
	} while (f == 1);
}

void Board::range_attack(Robot* player, Robot* enemy)
{	
	int cost = player->get_cost_range_attack();
	if (cost <= player->get_mana()) {
		enemy->damaging(player->get_range_attack());
		enemy->add_status(3);
		player->reduce_mana(cost);
		if (enemy->get_hp() == 0) {
			player->inc_exp();
			for (auto it = vec_units.begin(); it != vec_units.end();++it)
			{
				if ((*it).get_hp() == 0)
				{
					vec_units.erase(it);
					break;
				}
			}
		}
	}
}

int Board::calc_pos(int x, int y)
{
	return y * size_x_ + x;
}
