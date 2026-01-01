#ifndef LESSON_DAL_H
#define LESSON_DAL_H

#include <mysql.h>
#include <string>
#include <vector>

struct SubLessonSimple {
    int id;
    std::string name;
    std::string status; 
};

struct TestSimple {
    int id;
    std::string name;
    std::string status; 
};

struct LessonObj {
    int id;
    std::string name;
    std::string level;
    std::vector<SubLessonSimple> subLessons;
    std::vector<TestSimple> tests;
};

struct SubLessonObj {
    int id;
    std::string name;
    std::string audio, word, grammar, passage;
    std::string status; // Cần thiết để ẩn nút hoàn thành ở Client
};

// CẬP NHẬT: Thêm tham số userId vào cả 2 hàm
std::vector<LessonObj> getLessonsByLevel(MYSQL* conn, std::string level, int userId);
SubLessonObj getSubLessonDetails(MYSQL* conn, int lessonId, int userId); 

#endif