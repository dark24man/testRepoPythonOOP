#include <iostream>
#include "GameRule.h"
#include "Board.h"
#include "Render.h"
#include "turner.h"
using namespace std;


int main()
{
    Game_rule gameRule;
    gameRule.init();

    Board board(gameRule);
    if (board.add_robot(1, 0, true, gameRule.get_start_ability()) == false) {
        cout << "player do not created";
        exit(0);
    }
    for (int i = 0; i < board.get_size_x(); i++)
        board.add_robot(i, gameRule.get_size_y() - 1, false, gameRule.get_bot_ability());
    board.add_factory(gameRule.get_size_x() - 3, gameRule.get_size_y() - 3);

    Render render;
    render.init(&board);

    Turner game(render, board);
    game.game_cycle();
}
