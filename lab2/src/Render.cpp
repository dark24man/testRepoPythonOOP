#include "Render.h"
#include <iostream>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
void EnableVT() {
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(h, &mode);
	SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}
#endif

void Render::clear_screen()
{
	std::cout << "\033[2J\033[H";
	std::cout.flush();	
}

void Render::change_mode()
{
	mode_++;
	if (mode_ > 3)
		mode_ = 0;
}

void Render::draw_enemy() {
	if (mode_ == 1)
		std::cout << "\033[31mE\033[0m";
	else
		std::cout << "E";
}

void Render::draw_impentrable() {
	if (mode_ == 2)
		std::cout << "\033[33mX\033[0m";
	else
		std::cout << "X";
}

void Render::draw_status_cell(char c) {
	if (mode_ == 3) {
		std::cout << "\033[32m";
		std::cout << c;
		std::cout << "\033[0m";
	}
	else
		std::cout << c;
}

void Render::draw_player()
{
	if (mode_ != 0)
		std::cout << "\033[36mP\033[0m";
	else
		std::cout << "P";
}

// Позиция курсора: строки и столбцы в ANSI нумеруются с 1!
void  Render::goto_xy(int x, int y) {
	std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
	std::cout.flush();
}

// Скрыть / показать курсор
void Render::hide_cursor() { std::cout << "\033[?25l"; }
void Render::show_cursor() { std::cout << "\033[?25h"; }

void Render::draw_footer()
{
	int size_x = board->get_size_x();
	int size_y = board->get_size_y();
	Robot* robot = board->get_next_unmoved_robot();
	if (robot != nullptr)
	{
		goto_xy(size_x + 10, 0);
		std::cout << "| Current turn   = " << board->get_current_turn();
		goto_xy(size_x + 10, 1);
		std::cout << "| Current hp     = " << robot->get_hp();
		goto_xy(size_x + 10, 2);
		std::cout << "| Current mana   = " << robot->get_mana();
		goto_xy(size_x + 10, 3);
		std::cout << "| Subturns left  = " << robot->get_speed();
		goto_xy(size_x + 10, 4);
		std::cout << "| Current attack = " << robot->get_damage();
		std::vector<std::string> inv = robot->get_item_desc();
		int i = 5;
		goto_xy(size_x + 10, i++);
		std::cout << "----------------------------------------";
		for (int j = 0; j < inv.size(); j++) {
			goto_xy(size_x + 10, i++);
			std::cout << inv[j];
		}
		goto_xy(size_x + 10, i++);
		std::cout << "----------------------------------------";
		std::vector<std::string> abil = robot->get_abil_desc();
		for (int j = 0; j < abil.size(); j++) {
			goto_xy(size_x + 10, i++);
			std::cout << abil[j];
		}
		goto_xy(size_x + 10, i++);
		std::cout << "----------------------------------------";
		std::vector<std::string> statuses = robot->get_stat_desc();
		for (int j = 0; j < statuses.size(); j++) {
			goto_xy(size_x + 10, i++);
			std::cout << statuses[j];
		}
	}

	goto_xy(0, size_y + 2);
	std::cout << " wasd to move \n x to end turn \n q to quit the game\n 1 to use heal \n 2 to use teleport \n 3 to use range attack \n 4 to use area attack \n 5 to use item \n";
}

void Render::init(Board* brd)
{
	board = brd;

#ifdef _WIN32
	EnableVT();		// Turn VIRTUAL_TERMINAL
#endif

	clear_screen();
}

void Render::render_frame()
{
	clear_screen();
	int size_x = board->get_size_x();
	int size_y = board->get_size_y();
	for (int i = 0; i < size_y + 2; i++) {
		for (int j = 0; j < size_x + 2; j++) {
			if (i == 0 || i == size_y + 1) {
				std::cout << "-";
			} else {
				if (j == 0 || j == size_x + 1) {
					std::cout << "|";
				}
				else {
					Cell& cell = board->get_cell(i - 1, j - 1);
					if (cell.get_impenetrable() == true) {
						draw_impentrable();
					}
					else if (cell.get_robot() == nullptr && cell.get_factory() == nullptr) {
						if (cell.is_speed_redaction()) {
							std::cout << ".";
						}
						else {
							if (cell.get_random_status() == -1) {
								std::cout << " ";
							}
							else
							{
								std::cout << "^";
							}
						}
					}
					else if (cell.get_factory() != nullptr) {
						std::cout << "F";
					}
					else if (cell.get_robot()->get_is_player() == true)	{
						std::cout << "P";
					}
					else {
						std::cout << "E";
					}
				}
			}
		}
		std::cout << "\n";
	}
	draw_footer();
}

void Render::render_frame2()
{
	Robot* robot = board->get_player_robot();
	if (robot == nullptr)
		robot = board->get_next_unmoved_robot();
	int vision = robot->get_vision_range();
	int robot_pos_x = robot->get_x();
	int robot_pos_y = robot->get_y();
	clear_screen();
	int size_x = board->get_size_x();
	int size_y = board->get_size_y();
	for (int i = 0; i < size_y + 2; i++) {
		// строка
		for (int j = 0; j < size_x + 2; j++) {
			
			if (i == 0 || i == size_y + 1) {
				std::cout << "-";
			}
			else {
				if (j == 0 || j == size_x + 1) {
					std::cout << "|";
				}
				else {
					bool is_cell_visable = abs((j - 1) - robot_pos_x) + abs((i - 1) - robot_pos_y) <= vision;
					Cell& cell = board->get_cell(j - 1, i- 1);
					if (is_cell_visable) {
						if (cell.get_impenetrable() == true) {
							cell.set_was_visable(true);
							draw_impentrable();
						}
						else if (cell.get_robot() == nullptr && cell.get_factory() == nullptr) {
							if (cell.is_speed_redaction()) {
								cell.set_was_visable(true);
								std::cout << ".";
							}
							else {
								int effect = cell.get_random_status();
								switch (effect) {
								case 1:
									draw_status_cell('^');
									break;
								case 2:
									draw_status_cell('f');
									break;
								case 3:
									draw_status_cell('!');
									break;
								case 4:
									draw_status_cell('$');
									break;
								case 5:
									draw_status_cell('i');
									break;
								default:
									std::cout << " ";
								}
							}
						}
						else if (cell.get_factory() != nullptr) {
							cell.set_was_visable(true);
							std::cout << "F";
						}
						else if (cell.get_robot()->get_is_player() == true) {
							draw_player();
						}
						else {
							draw_enemy();
						}
					}
					else
					{
						if (cell.get_was_visable() == false)
							std::cout << "#";
						else if (cell.get_impenetrable() == true)
							std::cout << "X";
						else if (cell.get_factory() != nullptr)
							std::cout << "F";
						else if (cell.is_speed_redaction())
							std::cout << ".";
					}
				}
			}
		}
		std::cout << "\n";
	}
	draw_footer();
}
