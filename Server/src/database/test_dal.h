#ifndef TEST_DAL_H
#define TEST_DAL_H

#include <mysql.h>
#include <string>
#include <vector>

struct TestObj {
    int id;
    std::string name;
};

struct QuestionObj {
    int id; // Thêm trường id để định danh câu hỏi trắc nghiệm
    std::string question;
    std::string ans1, ans2, ans3, ans4;
    std::string correct;
};

std::vector<TestObj> getTestsByLesson(MYSQL* conn, int lessonId);
std::vector<QuestionObj> getQuestionsByTest(MYSQL* conn, int testId);

#endif