#pragma once
#include "Abilities.h"

class HealAbility: public IAbilities
{
	int cost_ = 2;
	int heal_power_ = 2;
public:
	virtual int get_power();
	virtual int get_cost();
	virtual void do_abil(Robot& robot);
	virtual char ability_code();
	virtual void upgrade();
	virtual std::string get_description();
};

