#pragma once

#include <string>
using namespace std;

// Strategy Pattern
class GradeStrategyInterface {
public:
	virtual string get_grade(int point) = 0;
	virtual int get_point(int* week_list) = 0;
	virtual bool is_removed_palyer(int* week_count, string grade) = 0;
};