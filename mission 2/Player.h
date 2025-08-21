#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <list>

#include "Common.h"
#include "GradeStrategyInterface.h"
using namespace std;


#define MAX_ID_COUNT (100)


class Player {
public:
	Player(string name_, int id_, GradeStrategyInterface* grade_strategy_) : name(name_), id(id_), grade_strategy(grade_strategy_) {
		this->point = 0;
		this->grade = "";
		for (int index = 0; index < WEEK_COUNT; index++) {
			week_count[index] = 0;
		}
	};

	string name;
	void attend(int today);
	void updateGrade();
	bool is_removed_palyer();
	void print_info();

private:
	GradeStrategyInterface* grade_strategy;
	int id;
	int week_count[WEEK_COUNT];
	int point;
	string grade;

};