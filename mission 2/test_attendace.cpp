#include <gmock/gmock.h>
#include "attendance.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <utility>
using namespace std;

class AttendaceTest : public ::testing::Test {
protected:
	std::streambuf* originBuffer;
	std::ostringstream oss;


	std::list<std::pair<std::string, std::string>> attendance_weekday_500_list;
	std::stringstream actual;

	BasicGradeStrategy basic_grade_strategy;
	AttendanceManager attendance_manager = AttendanceManager(&basic_grade_strategy);

	void SetUp() override {
		originBuffer = std::cout.rdbuf();
		std::cout.rdbuf(oss.rdbuf());

		ifstream fin{ "attendance_weekday_500.txt" };

		for (int index = 0; index < 500; index++) {
			string name, today;
			fin >> name >> today;
			attendance_weekday_500_list.emplace_back(name, today);
		}

		string filename = "actual.txt";

		std::ifstream ifs(filename);
		
		actual << ifs.rdbuf();
	}


	void TearDown() override {
		std::cout.rdbuf(originBuffer);
	}

};

TEST_F(AttendaceTest, BasicTest) {
	attendance_manager.run(attendance_weekday_500_list);

	EXPECT_EQ(oss.str(), actual.str());
}

int main() {
	::testing::InitGoogleMock();
	return RUN_ALL_TESTS();
}