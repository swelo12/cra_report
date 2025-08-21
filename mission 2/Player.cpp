#include "Player.h"

void Player::attend(int today) {
	week_count[today]++;
}

void Player::updateGrade() {
	point = grade_strategy->get_point(week_count);
	grade = grade_strategy->get_grade(point);
}
bool Player::is_removed_palyer() {
	return grade_strategy->is_removed_palyer(week_count, grade);
}

void Player::print_info() {
	cout << "NAME : " << name << ", ";
	cout << "POINT : " << point << ", ";
	cout << "GRADE : " << grade << "\n";
}