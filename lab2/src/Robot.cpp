#include "Robot.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "RangeAttackAbility.h"
#include "AreaAttackAbility.h"
#include <iostream>
#include "StatusBlockDam.h"
#include "StatusBlockAbility.h"
#include "StatusFire.h"
#include "StatusStopMovement.h"
#include "HealItem.h"
#include "ManaItem.h"
#include "DamageUpItem.h"
#include <random>

void Robot::upgrade_ability(int code)
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == code) {
			item->upgrade();
			return;
		}
	}

	switch (code) {
	case 1:
		abilities_.push_back(std::make_unique<HealAbility>());
		break;
	case 2:
		abilities_.push_back(std::make_unique<TeleportAbility>());
		break;
	case 3:
		abilities_.push_back(std::make_unique<RangeAttackAbility>());
		break;
	case 4:
		abilities_.push_back(std::make_unique<AreaAttackAbility>());
		break;
	default:
		break;
	}
	return;
}

Robot::Robot(int hp, int dmg, bool is_player, int mana, int speed, int expForNextRang, int vision_range, char ability, int x, int y)
{
	is_player_ = is_player;
	cur_hp_ = hp;
	max_hp_ = hp;
	dmg_ = dmg;
	cur_mana_ = mana;
	max_mana_ = mana;
	speed_ = speed;
	max_speed_ = speed;
	EXP_ = 0;
	EXP_for_next_rang_ = expForNextRang;
	vision_range_ = vision_range;
	x_ = x;
	y_ = y;
	cur_dam_up_ = 0;
	switch (ability) {
	case 'H':
		abilities_.push_back(std::make_unique<HealAbility>());
		break;
	case 'T':
		abilities_.push_back(std::make_unique<TeleportAbility>());
		break;
	case 'R':
		abilities_.push_back(std::make_unique<RangeAttackAbility>());
		break;
	case 'A':
		abilities_.push_back(std::make_unique<AreaAttackAbility>());
		break;
	default:
		break;
	}
}

bool Robot::get_is_player()
{
	return is_player_;
}

int Robot::get_x()
{
	return x_;
}

int Robot::get_y()
{
	return y_;
}

int Robot::get_hp()
{
	return cur_hp_;
}

int Robot::get_mana()
{
	return cur_mana_;
}


void Robot::inc_exp()
{
	EXP_++;
	if (EXP_ == EXP_for_next_rang_) {
		EXP_ = 0;
		max_hp_ += 10;
		cur_hp_ = max_hp_;
		if (get_is_player() == true) {
			char c;
			std::cout << "Choose upgrade ability\nH - heal, T - teleport, R - range attack, A - area attack\n(H/T/R/A)\n";
			std::cin >> c;
			while (c != 'H' && c != 'T' && c != 'R' && c != 'A') {
				std::cin >> c;
			}
			int ab_code;
			switch (c) {
			case 'H':
				ab_code = 1;
				break;
			case 'T':
				ab_code = 2;
				break;
			case 'R':
				ab_code = 3;
				break;
			case 'A':
				ab_code = 4;
				break;
			default:
				break;
			}

			upgrade_ability(ab_code);
		}
	}
}

int Robot::get_speed()
{
	return speed_;
}

int Robot::get_vision_range()
{
	return vision_range_;
}

int Robot::get_damage()
{
	return dmg_ + cur_dam_up_;
}

void Robot::reduce_speed(int val)
{
	speed_ -= val;
}

void Robot::reduce_mana(int val)
{
	cur_mana_ -= val;
}

void Robot::end_turn()
{
	speed_ = max_speed_;

	if (cur_mana_ < max_mana_)
		cur_mana_++;

	cur_dam_up_ = 0;

	for (const auto& item2 : statuses_) {
		if (item2->get_code_status() == 3) {
			if (item2->is_ended_status() != true) {
				damaging(item2->appliy_status(0));
			}
		}
		item2->end_turn();
	}
	del_ended_statuses();
}

bool Robot::is_turn_ended()
{
	return speed_ == 0;
}

void Robot::healing(int heal) {
	if (cur_hp_ + heal > max_hp_) {
		int shield = cur_hp_ + heal - max_hp_;
		cur_hp_ = max_hp_;
		for (const auto& item : statuses_) {
			if (item->get_code_status() == 1) {
				item->add_status(shield);
				return;
			}
		}
		statuses_.push_back(std::make_unique<StatusBlockDam>());
		statuses_[statuses_.size() - 1]->add_status(shield);
		return;
	}
	else
		cur_hp_ += heal;
}

void Robot::damaging(int dam) {
	for (const auto& item : statuses_) {
		if (item->get_code_status() == 1) {
			dam = item->appliy_status(dam);
		}
	}

	if (cur_hp_ - dam < 0)
		cur_hp_ = 0;
	else
		cur_hp_ -= dam;
}

void Robot::interaction(Robot* other)
{
	if (is_player_ ^ other->get_is_player())
		other->damaging(get_damage());
	else
		other->healing(dmg_);
}

void Robot::move(int new_x, int new_y)
{
	x_ = new_x;
	y_ = new_y;
}

bool Robot::ability_can_used(int ab)
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == ab && cur_mana_ >= item->get_cost()) {
			for (const auto& item2 : statuses_) {
				if (item2->get_code_status() == 2) {
					if (item2->is_ended_status() != true) {
						reduce_mana(item->get_cost());
						item2->appliy_status(0);
						return false;
					}
				}
			}
			return true;
		}
	}
	return false;
}

int Robot::get_range_attack()
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 3) {
			return item->get_power();
		}
	}
	return 0;
}

int Robot::get_cost_area_attack()
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 4) {
			return item->get_cost();
		}
	}
	return 0;
}

int Robot::get_radius_attack()
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 4) {
			return item->get_power();
		}
	}
	return 0;
}

int Robot::get_cost_range_attack()
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 3) {
			return item->get_cost();
		}
	}
	return 0;
}

void Robot::heal_self() 
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 1 && cur_mana_ >= item->get_cost()) {
			item->do_abil(*this);
		}
	}
}

void Robot::teleport(int x, int y) 
{
	for (const auto& item : abilities_) {
		if (item->ability_code() == 2 && cur_mana_ >= item->get_cost()) {
			move(x, y);
			item->do_abil(*this);
		}
	}
}

void Robot::add_status(int code)
{
	if (code == 5) {
		if (get_is_player() == false)
			return;
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist(1, 3);
		int z = dist(gen);
		for (const auto& item : items_) {
			if (item->invenory_code() == z) {
				item->add_item();
				return;
			}
		}
		switch (z) {
		case 1:
			items_.push_back(std::make_unique<HealItem>());
			break;
		case 2:
			items_.push_back(std::make_unique<ManaItem>());
			break;
		case 3:
			items_.push_back(std::make_unique<DamageUpItem>());
			break;
		}
		items_[items_.size() - 1]->add_item();
		return;
	}
	for (const auto& item : statuses_) {
		if (item->get_code_status() == code) {
			item->add_status(0);
			return;
		}
	}
	switch (code) {
	case 1:
		statuses_.push_back(std::make_unique<StatusBlockDam>());
		break;
	case 2:
		statuses_.push_back(std::make_unique<StatusBlockAbility>());
		break;
	case 3:
		statuses_.push_back(std::make_unique<StatusFire>());
		break;
	case 4:
		statuses_.push_back(std::make_unique<StatusStopMovement>());
		break;
	default:
		return;
	}
	statuses_[statuses_.size() - 1]->add_status(0);
	return;
}

void Robot::del_ended_statuses()

{
	int f;
	do {
		f = 0;
		for (auto it = statuses_.begin(); it != statuses_.end();++it)
		{
			if ((*it)->is_ended_status())
			{
				statuses_.erase(it);
				f = 1;
				break;
			}
		}
	} while (f == 1);
}

bool Robot::is_move_blocked()
{
	for (const auto& item : statuses_) {
		if (item->get_code_status() == 4 && item->is_ended_status() == false) {
			return true;
		}
	}
	return false;
}

void Robot::use_item(int code_item)
{
	for (const auto& item : items_) {
		if (item->invenory_code() == code_item) {
			item->use_item(*this);
		}
	}
	
	for (auto it = items_.begin(); it != items_.end();++it)
	{
		if ((*it)->get_count() == 0)
		{
			items_.erase(it);
			break;
		}
	}
}

void Robot::add_mana(int val)
{
	if (cur_mana_ + val > max_mana_)
		cur_mana_ = max_mana_;
	else
		cur_mana_ += val;
}

void Robot::damage_up(int val)
{
	cur_dam_up_ += val;
}

std::vector<std::string> Robot::get_stat_desc()
{
	std::vector<std::string> ret;
	for (const auto& item2 : statuses_) {
		ret.push_back(item2->get_description());
	}
	return ret;
}

std::vector<std::string> Robot::get_item_desc()
{
	std::vector<std::string> ret;
	for (const auto& item2 : items_) {
		ret.push_back(item2->get_description());
	}
	return ret;
}

std::vector<std::string> Robot::get_abil_desc()
{
	std::vector<std::string> ret;
	for (const auto& item2 : abilities_) {
		ret.push_back(item2->get_description());
	}
	return ret;
}
