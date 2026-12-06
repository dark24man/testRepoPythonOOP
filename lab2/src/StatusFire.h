#pragma once
#include "Effects.h"

class StatusFire : public IEffects
{
	int fire_damage_ = 2;
	int fire_turn_ = 3;
public:
	virtual bool is_ended_status();
	virtual void end_turn();
	virtual void add_status(int val);
	virtual int appliy_status(int val);
	virtual int get_code_status();
	virtual std::string get_description();
};

