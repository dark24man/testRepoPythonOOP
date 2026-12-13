#pragma once
#include "Inventory.h"

class DamageUpItem : public IInventory
{
	int count_items_ = 0;
	int power_up_ = 5;
public:
	virtual char invenory_code();
	virtual void use_item(Robot& robot);
	virtual std::string get_description();
	virtual void add_item();
	virtual int get_count();

};

