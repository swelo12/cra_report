#pragma once
#include "GradeStrategyInterface.h"
#include "Common.h"
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <list>
using namespace std;

enum Grade {
	NORMAL = 0,
	SILVER = 1,
	GOLD = 2,
};

class BasicGradeStrategy : public GradeStrategyInterface {
public:
	string get_grade(int point);
	int get_point(int* week_list);
	bool is_removed_palyer(int* week_count, string grade);

private:
	map<int, string> GRADE_NAME_MAP = {
	{NORMAL, "NORMAL"},
	{SILVER, "SILVER"},
	{GOLD, "GOLD"},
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

	int THURSDAY_SPECIAL_POINT_ATTEND_COUNT = 10;
	int THURSDAY_SPECIAL_POINT = 10;

	int WEEKEND_SPECIAL_POINT_ATTEND_COUNT = 10;
	int WEEKEND_SPECIAL_POINT = 10;
};