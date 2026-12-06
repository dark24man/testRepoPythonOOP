#pragma once
#include <string>

class Robot;

class IInventory
{
public:
	virtual char invenory_code() = 0;
	virtual void use_item(Robot& robot) = 0;
	virtual std::string get_description() = 0;
	virtual void add_item() = 0;
	virtual int get_count() = 0;
};

