#pragma once
//#include "Robot.h"
#include <string>

class Robot;

class IAbilities {
public:
	virtual int get_cost() = 0;
	virtual int get_power() = 0;
	virtual void do_abil(Robot& robot) = 0;
	virtual char ability_code() = 0;
	virtual void upgrade() = 0;
	virtual std::string get_description() = 0;


};