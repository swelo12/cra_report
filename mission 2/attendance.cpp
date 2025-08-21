#include "attendance.h"


void AttendanceManager::run(std::list<std::pair<std::string, std::string>> attend_list) {
	attend_players(attend_list);

	update_players_grade();

	print_point_and_grade();
	print_remove_name();
}

void AttendanceManager::attend_players(std::list<std::pair<std::string, std::string>> attend_list) {
	for (auto item = attend_list.begin(); item != attend_list.end(); ++item) {
		if (id_does_not_exist(item->first)) {
			make_id(item->first);
		}
		player_list[id_list[item->first]]->attend(WEEK_MAP[item->second]);
	}
}

const bool AttendanceManager::id_does_not_exist(const string name) {
	return  id_list.count(name) == 0;
}

void AttendanceManager::make_id(const string name) {
	id_list.insert({ name, id_cnt });
	player_list.push_back(new Player(name, id_cnt, grade_strategy));
	id_cnt++;
}

void AttendanceManager::update_players_grade() {
	for (Player* player : player_list) {
		player->updateGrade();
	}
}

const void AttendanceManager::print_point_and_grade() {
	for (Player* player : player_list) {
		player->print_info();
	}
}

const void AttendanceManager::print_remove_name() {
	std::cout << "\n";
	std::cout << "Removed player\n";
	std::cout << "==============\n";

	for (Player* player : player_list) {
		if (player->is_removed_palyer()) {
			std::cout << player->name << "\n";
		}
	}
}
