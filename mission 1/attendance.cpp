#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;


#define MAX_ID_COUNT (100)
#define THURSDAY_SPECIAL_POINT_ATTEND_COUNT (10)
#define THURSDAY_SPECIAL_POINT (10)

#define WEEKEND_SPECIAL_POINT_ATTEND_COUNT (10)
#define WEEKEND_SPECIAL_POINT (10)

enum Week {
	MONDAY = 0,
	TUESDAY = 1,
	WENDESDAY = 2,
	THURSDAY = 3,
	FRIDAY = 4,
	SATURDAY = 5,
	SUNDAY = 6,
	WEEK_COUNT
};

enum Grade {
	NORMAL = 0,
	SILVER = 1,
	GOLD = 2,
};

map<string, int> WEEK_MAP = {
	{"monday" , MONDAY},
	{"tuesday" , TUESDAY},
	{"wednesday" , WENDESDAY},
	{"thursday" , THURSDAY},
	{"friday" , FRIDAY},
	{"saturday" , SATURDAY},
	{"sunday" , SUNDAY},
};

map<int, int> WEEK_POINT_MAP = {
	{MONDAY, 1},
	{TUESDAY, 1},
	{WENDESDAY, 3},
	{THURSDAY, 1},
	{FRIDAY, 1},
	{SATURDAY, 2},
	{SUNDAY, 2},
};

map<int, int> GRADE_POINT_MAP = {
	{NORMAL, 0},
	{SILVER, 30},
	{GOLD, 50},
};

map<int, string> GRADE_NAME_MAP = {
	{NORMAL, "NORMAL"},
	{SILVER, "SILVER"},
	{GOLD, "GOLD"},
};

map<string, int> id_list;
int id_cnt = 0;

int week_count[MAX_ID_COUNT][WEEK_COUNT];
int points[MAX_ID_COUNT];
int grade[MAX_ID_COUNT];
string names[MAX_ID_COUNT];

void make_id(const string name) {
	id_list.insert({ name, id_cnt });
	names[id_cnt] = name;
	id_cnt++;
}

const bool id_does_not_exist(const string name) {
	return  id_list.count(name) == 0;
}

int get_id(const string name) {
	if (id_does_not_exist(name)) {
		make_id(name);
	}

	return id_list[name];
}

const int get_point(const int week) {
	return WEEK_POINT_MAP[week];
}

void update_week_count(const int id, const int week) {
	week_count[id][week] += 1;
}

void attend_player(const string name, const string today_string) {
	int id = get_id(name);
	int today = WEEK_MAP[today_string];

	update_week_count(id, today);
	
	points[id] += get_point(today);
}

void update_normal_point() {
	ifstream fin{ "attendance_weekday_500.txt" }; //500개 데이터 입력

	for (int index = 0; index < 500; index++) {
		string name, today;
		fin >> name >> today;
		attend_player(name, today);
	}
}

void update_bouns_point() {
	for (int id = 0; id < id_cnt; id++) {
		if (week_count[id][THURSDAY] >= THURSDAY_SPECIAL_POINT_ATTEND_COUNT) {
			points[id] += THURSDAY_SPECIAL_POINT;
		}

		if ((week_count[id][SATURDAY] + week_count[id][SUNDAY]) >= WEEKEND_SPECIAL_POINT_ATTEND_COUNT) {
			points[id] += WEEKEND_SPECIAL_POINT;
		}
	}
}

void update_grade() {
	for (int id = 0; id < id_cnt; id++) {
		if (points[id] >= GRADE_POINT_MAP[GOLD]) {
			grade[id] = GOLD;
		}
		else if (points[id] >= GRADE_POINT_MAP[SILVER]) {
			grade[id] = SILVER;
		}
		else {
			grade[id] = NORMAL;
		}
	}
}

const void print_point_and_grade() {
	for (int di = 0; di < id_cnt; di++) {
		cout << "NAME : " << names[di] << ", ";
		cout << "POINT : " << points[di] << ", ";
		cout << "GRADE : " << GRADE_NAME_MAP[grade[di]] << "\n";
	}
}

const bool _is_removed_palyer(const int id) {
	return (grade[id] == NORMAL)
			&&  (week_count[id][WENDESDAY] == 0)
			&& ((week_count[id][SATURDAY] + week_count[id][SUNDAY]) == 0);
}

const void print_remove_name() {
	std::cout << "\n";
	std::cout << "Removed player\n";
	std::cout << "==============\n";

	for (int id = 0; id < id_cnt; id++) {

		if (_is_removed_palyer(id)) {
			std::cout << names[id] << "\n";
		}
	}
}

void run_attendance_manager() {
	update_normal_point();
	update_bouns_point();
	update_grade();

	print_point_and_grade();
	print_remove_name();
}

int main() {
	run_attendance_manager();
}