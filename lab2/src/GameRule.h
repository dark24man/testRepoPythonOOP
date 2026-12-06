#pragma once
class Game_rule {
	int vision_range_;
	int size_x_;
	int size_y_;
	int hp_;
	int player_dmg_;
	int enemy_dmg_;
	int speed_;
	int mana_;
	int exp_for_rang_;
	int cycle_for_create_robot_;
	char start_ability_;
public:
	void init();
	int get_size_x();
	int get_size_y();
	int get_hp();
	int get_player_dmg();
	int get_enemy_dmg();
	int get_speed();
	int get_mana();
	int get_exp_for_rang();
	int get_vision_range();
	int get_cycle_for_create_robot();
	void set_size_x(int x);
	void set_size_y(int y);
	char get_start_ability();
	char get_bot_ability();
};

