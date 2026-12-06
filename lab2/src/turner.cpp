#include "turner.h"
#include <iostream>
#include "windows.h"
#include <cmath>

void Turner::game_cycle()
{
	// 1 Ход игрока
	// 2 Ход ботов
	// 3 проверка выигрыша / проигрыша
	// 4 Восстановить роботам ходы - конец хода
	// Начать цикл заново

	do {
		//1 Ход игрока
		//Ходить пока есть запас очков или игрок явно завершил ход
		do {
			render_.render_frame2();
		} while (make_player_turn() != 0);

		// 2 Ход ботов
		while (board_.get_next_unmoved_robot() != nullptr) {
			do {
				render_.render_frame2();
				Sleep(500);
			} while (make_bot_turn() != 0);
		}

		// 3 проверка выигрыша / проигрыша
		if (board_.is_player_win() == true) {
			std::cout << "You win\n";
			exit(0);
		}

		// 4 Восстановить роботам ходы
		board_.end_turn();

	} while (true);
}

int Turner::make_player_turn()
{
	char c;
	std::cin >> c;
	Robot* player = board_.get_player_robot();
	if (player == nullptr)
		return 0;
	int old_x = player->get_x();
	int old_y = player->get_y();
	switch (c) {
		case 'w':
			board_.move_robot(*player, old_x, old_y - 1);
			break;
		case 'a':
			board_.move_robot(*player, old_x - 1, old_y);
			break;
		case 's':
			board_.move_robot(*player, old_x, old_y + 1);
			break;
		case 'd':
			board_.move_robot(*player, old_x + 1, old_y);
			break;
		case 'q':
			exit(0);
		case 'x':
			player->reduce_speed(player->get_speed());
			break;
		case '1': // лечение
			if (player->ability_can_used(1))
				player->heal_self();
			break;
		case '2': // телепорт
			if (player->ability_can_used(2)) {
				std::cout << "введите координаты для перемещения:\n";
				int x, y;
				std::cin >> x >> y;
				if (x >= board_.get_size_x() || y >= board_.get_size_y() || x < 0 || y < 0) {
					std::cout << "неверные координаты\n";
					break;
				}
				if (abs(x - old_x) + abs(y - old_y) <= 5)
					if (board_.get_cell(x, y).get_is_empty())
						player->teleport(x, y);
				else
				{
					std::cout << "неверные координаты\n";
				}
			}
			break;
		case '3': // дальняя атака
			if (player->ability_can_used(3)) {
				std::cout << "введите координаты для attack:\n";
				int x, y;
				std::cin >> x >> y;
				if (x >= board_.get_size_x() || y >= board_.get_size_y() || x < 0 || y < 0 || ( x == old_x && y == old_y)) {
					std::cout << "неверные координаты\n";
					break;
				}
				if (abs(x - old_x) + abs(y - old_y) <= 3) {
					Robot* bot = board_.get_robot_by_coordinate(x, y);
					if (bot != nullptr)
						board_.range_attack(player, bot);
				}
			}
			break;
		case '4': // атака по области
			if (player->ability_can_used(4)) {
				board_.area_attack(player);
			}
			break;
		case '5': // use item
			std::cout << "какую вещь хотите использовать (H/D/E):\n";
			char z;
			std::cin >> z;
			switch (z) {
			case 'H':
				player->use_item(1);
				break;
			case 'E':
				player->use_item(2);
				break;
			case 'D':
				player->use_item(3);
				break;
			default:
				break;
			}
			break;
		case 'm':
		case 'M':
			render_.change_mode();
			break;
		default:
			break;

	}
	if (board_.is_player_win() == true) {
		render_.render_frame2();
		std::cout << "You win\n";
		exit(0);
	}
	return player->get_speed();
}



int Turner::make_bot_turn()
{
	Robot* bot = board_.get_next_unmoved_robot();
	int pos_bot_x = bot->get_x();
	int pos_bot_y = bot->get_y();
	Robot* player = board_.get_player_robot();
	if (player == nullptr)
		return 0;
	int pos_player_x = player->get_x();
	int pos_player_y = player->get_y();
	bool go = true;
	if (pos_bot_x > pos_player_x && go == true) {
		if (board_.get_cell(pos_bot_x - 1, pos_bot_y).get_is_empty() == true || board_.get_cell(pos_bot_x - 1, pos_bot_y).get_robot() != nullptr)
			if (board_.move_robot(*bot, pos_bot_x - 1, pos_bot_y) != false)
				go = false;
	}
	if (pos_bot_x < pos_player_x && go == true) {
		if (board_.get_cell(pos_bot_x + 1, pos_bot_y).get_is_empty() == true || board_.get_cell(pos_bot_x + 1, pos_bot_y).get_robot() != nullptr)
			if (board_.move_robot(*bot, pos_bot_x + 1, pos_bot_y) != false)
				go = false;
	}
	if (pos_bot_y > pos_player_y && go == true) {
		if (board_.get_cell(pos_bot_x, pos_bot_y - 1).get_is_empty() == true || board_.get_cell(pos_bot_x, pos_bot_y - 1).get_robot() != nullptr)
			if (board_.move_robot(*bot, pos_bot_x, pos_bot_y - 1) != false)
				go = false;
	}
	if (pos_bot_y < pos_player_y && go == true) {
		if (board_.get_cell(pos_bot_x, pos_bot_y + 1).get_is_empty() == true || board_.get_cell(pos_bot_x, pos_bot_y + 1).get_robot() != nullptr)
			if (board_.move_robot(*bot, pos_bot_x, pos_bot_y + 1) != false)
				go = false;
	}
	if (go == true) {
		bot->reduce_speed(bot->get_speed());
	}

	if (board_.is_bot_win() == true) {
		render_.render_frame2();
		std::cout << "You lose\n";
		exit(0);
	}

	return bot->get_speed();
}


