#pragma once
#include "Abilities.h"
#include "Effects.h"
#include "Inventory.h"
#include <vector>
#include <memory>

class Robot{
	bool is_player_;
	int cur_hp_;
	int max_hp_;
	int dmg_;
	int cur_mana_;
	int max_mana_;
	int speed_;
	int max_speed_;
	int EXP_;
	int EXP_for_next_rang_;
	int vision_range_;
	int x_;
	int y_;
	int cur_dam_up_;
	std::vector<std::unique_ptr<IAbilities>> abilities_;
	std::vector<std::unique_ptr<IEffects>> statuses_;
	std::vector<std::unique_ptr<IInventory>> items_;
	void upgrade_ability(int code);
public:
	Robot(int hp, int dmg, bool is_player, int mana, int speed, int expForNextRang, int vision_range, char ability, int x, int y);
	bool get_is_player();
	int get_x();
	int get_y();
	int get_hp();
	int get_mana();
	void inc_exp();
	int get_speed();
	int get_vision_range();
	int get_damage();
	void reduce_speed(int val);
	void reduce_mana(int val);
	void end_turn();
	bool is_turn_ended();
	void healing(int heal);
	void damaging(int dam);
	void interaction(Robot* other);
	void move(int new_x, int new_y);
	bool ability_can_used(int ab);
	int get_radius_attack();
	int get_range_attack();
	int get_cost_area_attack();
	int get_cost_range_attack();
	void heal_self();
	void teleport(int x, int y);
	void add_status(int code);
	void del_ended_statuses();
	bool is_move_blocked();
	void use_item(int code_item);
	void add_mana(int val);
	void damage_up(int val);
	std::vector<std::string> get_stat_desc();
	std::vector<std::string> get_item_desc();
	std::vector<std::string> get_abil_desc();

};

