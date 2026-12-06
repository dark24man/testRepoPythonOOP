#include "GameRule.h"
#include <iostream>
#include "windows.h"
#include <random>

void Game_rule::init()
{
	vision_range_ = 10;
	size_x_ = 10;
	size_y_ = 10;
	hp_ = 20;
	player_dmg_ = 10;
	enemy_dmg_ = 1;
	speed_ = 4;
	mana_ = 10;
	exp_for_rang_ = 5;
	cycle_for_create_robot_ = 6;


	std::cout << "Do you want use standart board 10x10?\n(Y/N)\n";
	char c;
	std::cin >> c;
	while (c != 'Y' && c != 'N') {
		std::cin >> c;
	}
	int m, n;
	if (c == 'N') {
		std::cin >> m >> n;
		set_size_x(m);
		set_size_y(n);
	}
	std::cout << "Board " << size_x_ << "x" << size_y_ << " created\n";
	//Sleep(1000); // press any key to continie
	std::cout << "Choose the start ability\nH - heal, T - teleport, R - range attack, A - area attack\n(H/T/R/A)\n";
	std::cin >> c;
	while (c != 'H' && c != 'T' && c != 'R' && c != 'A') {
		std::cin >> c;
	}
	start_ability_ = c;
}

int Game_rule::get_size_x() 
{
	return size_x_;
}

int Game_rule::get_size_y()
{
	return size_y_;
}

int Game_rule::get_hp()
{
	return hp_;
}

int Game_rule::get_player_dmg()
{
	return player_dmg_;
}

int Game_rule::get_enemy_dmg()
{
	return enemy_dmg_;
}

int Game_rule::get_speed()
{
	return speed_;
}

int Game_rule::get_mana()
{
	return mana_;
}

int Game_rule::get_exp_for_rang()
{
	return exp_for_rang_;
}

int Game_rule::get_vision_range()
{
	return vision_range_;
}

int Game_rule::get_cycle_for_create_robot()
{
	return cycle_for_create_robot_;
}

void Game_rule::set_size_x(int x)
{
	size_x_ = x;
	if (x < 5)
		size_x_ = 5;
	if (x > 20)
		size_x_ = 20;
}

void Game_rule::set_size_y(int y)
{
	size_y_ = y;
	if (y < 5)
		size_y_ = 5;
	if (y > 20)
		size_y_ = 20;
}

char Game_rule::get_start_ability()
{
	return start_ability_;
}

char Game_rule::get_bot_ability()
{
	char ability;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(1, 2);
	ability = 'T';
	if (dist(gen) == 1)
		ability = 'H';
	return ability;
}
