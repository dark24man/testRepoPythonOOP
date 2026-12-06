#pragma once
#include "Board.h"
#include "Render.h"

class Turner
{
	Render& render_;
	Board& board_;

public:
	Turner(Render& render, Board& board): render_(render), board_(board) {

	}
	int make_player_turn();
	int make_bot_turn();
	void game_cycle();
};

