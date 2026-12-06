#pragma once
#include "Effects.h"

class StatusBlockAbility : public IEffects
{
	bool block_ability_ = false;
public:
	virtual bool is_ended_status();
	virtual void end_turn();
	virtual void add_status(int val);
	virtual int appliy_status(int val);
	virtual int get_code_status();
	virtual std::string get_description();
};

