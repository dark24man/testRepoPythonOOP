#pragma once
#include "Robot.h"
#include "Factory.h"
#include <vector>

class Board; // forward declaration

class Cell {
	int x_;
	int y_;
	bool impenetrable_;
	int speed_reduction_;
	bool was_visable_;
	Board* board_;
	std::vector<int> status_codes_;

public:
	Cell(Board* board, int x, int y);
	void set_impenetrable(bool val);
	bool get_impenetrable();
	int get_speed_reduction();
	Robot* get_robot();
	Factory* get_factory();
	bool get_is_empty();
	bool get_was_visable();
	void set_was_visable(bool val);
	bool is_speed_redaction();
	void set_speed_redaction(int slow_par);
	void add_status(int code);
	void del_status(int code);
	int get_random_status();
	void clear_all_status();
};