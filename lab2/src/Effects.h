#pragma once
#include <string>
class IEffects {
public:
	virtual bool is_ended_status() = 0;
	virtual void end_turn() = 0;
	virtual void add_status(int val) = 0;
	virtual int appliy_status(int val) = 0;
	virtual int get_code_status() = 0;
	virtual std::string get_description() = 0;

};