#include "ManaItem.h"
#include "Robot.h"

char ManaItem::invenory_code()
{
    return 2;
}

void ManaItem::use_item(Robot& robot)
{
    if (count_items_ > 0) {
        robot.add_mana(mana_power_);
        count_items_--;
    }
}

std::string ManaItem::get_description()
{
    return std::string(" Item: Rest 5 mana");
}

void ManaItem::add_item()
{
    count_items_++;
}

int ManaItem::get_count()
{
    return count_items_;
}
