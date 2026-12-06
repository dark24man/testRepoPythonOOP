#include "StatusStopMovement.h"

bool StatusStopMovement::is_ended_status()
{
    return turns_for_next_move_ == 0;
}

void StatusStopMovement::end_turn()
{
    if (turns_for_next_move_ > 0)
        turns_for_next_move_--;
}

void StatusStopMovement::add_status(int val)
{
    turns_for_next_move_++;
}

int StatusStopMovement::appliy_status(int val)
{
    return 0;
}

int StatusStopMovement::get_code_status()
{
    return 4;
}

std::string StatusStopMovement::get_description()
{
    return std::string(" Status: You can not move ");
}
