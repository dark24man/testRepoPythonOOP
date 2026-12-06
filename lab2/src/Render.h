#pragma once
#include "board.h"

class Render
{
	int mode_ = 0;	
	Board* board;
	void goto_xy(int x, int y);
	
	void hide_cursor(); 
	void show_cursor();
	void draw_footer();
	void draw_enemy();
	void draw_impentrable();
	void draw_status_cell(char c);
	void draw_player();
public:
	void init(Board* brd);
	void render_frame();
	void render_frame2();
	void clear_screen();
	void change_mode();
};