#pragma once
class Factory {
	int x_;
	int y_;
	int turns_for_new_robot_;
	int len_cycle_;
public:
	Factory(int x, int y, int len_cycle);
	void end_turn();
	bool ready_to_create_robot();
	void reset_cycle();
	bool check_factory(int x, int y);
	int get_x();
	int get_y();
};
