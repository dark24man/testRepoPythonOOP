#pragma once
#include "Robot.h"
#include "GameRule.h"
#include "Factory.h"
#include "Cell.h"

#include <vector>
#include "Factory.h"

class Board {
	int size_x_;
	int size_y_;
	int current_turn_;
public:
	Board(Game_rule& game_rule);

	Cell& get_cell(int x, int y);
	int get_size_x();
	int get_size_y();
	int get_current_turn();
	bool add_robot(int x, int y, bool is_bot, char ability);
	bool add_factory(int x, int y);
	bool move_robot(Robot& robot, int new_x, int new_y);
	Robot* get_next_unmoved_robot();
	Robot* get_robot_by_coordinate(int x, int y);
	Factory* get_factory_by_coordinate(int x, int y);
	Robot* get_player_robot();
	bool is_player_win();
	bool is_bot_win();
	void end_turn();
	void area_attack(Robot* player);
	void range_attack(Robot* player, Robot* enemy);
private:
	std::vector <Cell> vec_cells;
	std::vector <Robot> vec_units;
	std::vector <Factory> vec_facts;
	int calc_pos(int x, int y);
	Game_rule& rules_;

};
