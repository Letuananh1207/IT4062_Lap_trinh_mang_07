#ifndef EXERCISE_DAL_H
#define EXERCISE_DAL_H

#include <mysql.h>
#include <string>
#include <vector>

// 1. Định nghĩa cấu trúc bài nộp dành cho giao diện Giáo viên
struct StudentSubmission {
    int userId;
    int exerciseId;
    std::string studentName;
    std::string exerciseName;
    std::string content;
    float mark;
};

// 2. Định nghĩa cấu trúc bài tập dành cho giao diện Học sinh
struct ExerciseObj {
    int id;
    std::string name;
    std::string writingquestion;
    int essayLength;
    std::string level;
    std::string status; // "completed" hoặc "pending"
    std::string content;
    float mark;
};

/**
 * @brief Lấy danh sách bài tập kèm theo trạng thái và nội dung của User (Học sinh)
 */
std::vector<ExerciseObj> getExercisesByLevel(MYSQL* conn, std::string level, int userId);

/**
 * @brief Lấy chi tiết bài tập kèm nội dung bài làm của User cụ thể
 * Lưu ý: Đã thêm tham số userId để JOIN chính xác content/mark
 */
ExerciseObj getExerciseDetails(MYSQL* conn, int exerciseId, int userId);

/**
 * @brief Lấy danh sách tất cả bài tập đang chờ chấm điểm (mark = 0 hoặc NULL)
 * Hàm này phục vụ cho chức năng số 9 trên Menu Client
 */
std::vector<StudentSubmission> getAllSubmissions(MYSQL* conn);


bool updateExerciseMark(MYSQL* conn, int userId, int exerciseId, float mark);
#endif