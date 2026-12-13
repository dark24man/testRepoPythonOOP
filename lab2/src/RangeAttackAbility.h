#pragma once
#include "Abilities.h"


class RangeAttackAbility : public IAbilities
{
	int cost_ = 5;
	int range_attack_power_ = 5;
public:
	virtual int get_power();
	virtual int get_cost();
	virtual void do_abil(Robot& robot);
	virtual char ability_code();
	virtual void upgrade();
	virtual std::string get_description();

};

