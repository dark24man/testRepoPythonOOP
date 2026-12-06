#pragma once
#include "Effects.h"

class StatusStopMovement : public IEffects
{
	int turns_for_next_move_ = 0;
public:
	virtual bool is_ended_status();
	virtual void end_turn();
	virtual void add_status(int val);
	virtual int appliy_status(int val);
	virtual int get_code_status();
	virtual std::string get_description();
};

