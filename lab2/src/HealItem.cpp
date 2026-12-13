#include "HealItem.h"
#include "Robot.h"

char HealItem::invenory_code()
{
    return 1;
}

void HealItem::use_item(Robot& robot)
{
    if (count_items_ > 0) {
        robot.healing(heal_power_);
        count_items_--;
    }
}

std::string HealItem::get_description()
{
    return std::string(" Item: Heal 5hp");
}

void HealItem::add_item()
{
    count_items_++;
}

int HealItem::get_count()
{
    return count_items_;
}
