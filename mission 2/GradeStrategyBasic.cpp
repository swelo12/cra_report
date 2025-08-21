#include "GradeStrategyBasic.h"

int BasicGradeStrategy::get_point(int* week_list) {
	int point = 0;
	for (int today = 0; today < WEEK_COUNT; today++) {
		point += week_list[today] * WEEK_POINT_MAP[today];
	}

	if (week_list[THURSDAY] >= THURSDAY_SPECIAL_POINT_ATTEND_COUNT) {
		point += THURSDAY_SPECIAL_POINT;
	}

	if ((week_list[SATURDAY] + week_list[SUNDAY]) >= WEEKEND_SPECIAL_POINT_ATTEND_COUNT) {
		point += WEEKEND_SPECIAL_POINT;
	}

	return point;
}

string BasicGradeStrategy::get_grade(int point) {
	if (point >= GRADE_POINT_MAP[GOLD])
		return GRADE_NAME_MAP[GOLD];
	else if (point >= GRADE_POINT_MAP[SILVER])
		return GRADE_NAME_MAP[SILVER];
	return  GRADE_NAME_MAP[NORMAL];
};

bool BasicGradeStrategy::is_removed_palyer(int* week_count, string grade){
	return (grade == GRADE_NAME_MAP[NORMAL])
		&& (week_count[WENDESDAY] == 0)
		&& ((week_count[SATURDAY] + week_count[SUNDAY]) == 0);
}