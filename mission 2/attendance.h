#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <list>

#include "Common.h"
#include "GradeStrategyBasic.h"
#include "Player.h"
using namespace std;


#define MAX_ID_COUNT (100)


class AttendanceManager {
public:
	AttendanceManager(GradeStrategyInterface* grade_strategy_) : grade_strategy(grade_strategy_) {};

	void run(std::list<std::pair<std::string, std::string>> attend_list);
	
private:
	GradeStrategyInterface* grade_strategy;

	map<string, int> WEEK_MAP = {
		{"monday" , MONDAY},
		{"tuesday" , TUESDAY},
		{"wednesday" , WENDESDAY},
		{"thursday" , THURSDAY},
		{"friday" , FRIDAY},
		{"saturday" , SATURDAY},
		{"sunday" , SUNDAY},
	};

	map<string, int> id_list;
	int id_cnt = 0;

	std::vector<Player*> player_list;

	void make_id(const string name);
	const bool id_does_not_exist(const string name);
	void update_week_count(const int id, const int week);
	void attend_players(std::list<std::pair<std::string, std::string>> my_list);
	void attend_player(const string name, const string today_string);
	void update_players_grade();
	const void print_point_and_grade();
	const bool _is_removed_palyer(const int id);
	const void print_remove_name();
};

