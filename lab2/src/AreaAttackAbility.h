#pragma once
#include "Abilities.h"
class AreaAttackAbility : public IAbilities
{
	int cost_ = 3;
	int radius_attack_ = 1;
public:
	virtual int get_cost();
	virtual int get_power();
	virtual void do_abil(Robot& robot);
	virtual char ability_code();
	virtual void upgrade();
	virtual std::string get_description();

};

