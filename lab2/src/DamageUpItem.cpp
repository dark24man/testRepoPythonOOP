#include "DamageUpItem.h"
#include "Robot.h"

char DamageUpItem::invenory_code()
{
    return 3;
}

void DamageUpItem::use_item(Robot& robot)
{
    if (count_items_ > 0) {
        robot.damage_up(power_up_);
        count_items_--;
    }
}

std::string DamageUpItem::get_description()
{
    return std::string(" Item: inc damage");
}

void DamageUpItem::add_item()
{
    count_items_++;
}

int DamageUpItem::get_count()
{
    return count_items_;
}
