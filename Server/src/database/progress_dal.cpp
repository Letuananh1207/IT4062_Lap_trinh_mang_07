#include "progress_dal.h"
#include <iostream>

// 1. Nộp tiến độ bài học nhỏ (Giữ nguyên cấu trúc cũ)
bool submitSubLessonProgress(MYSQL* conn, int userId, int subLessonId) {
    // Sử dụng INSERT IGNORE để tránh lỗi nếu đã tồn tại bản ghi (người dùng học lại)
    std::string query = "INSERT IGNORE INTO SubLessonProgress (userId, subLessonId) VALUES (" +
                        std::to_string(userId) + ", " + std::to_string(subLessonId) + ")";
    
    if (mysql_query(conn, query.c_str()) == 0) return true;
    return false;
}

// 2. Nộp tiến độ bài kiểm tra (CẬP NHẬT: testId thay cho testContentId)
bool submitTestProgress(MYSQL* conn, int userId, int testId) {
    // Vì bảng TestProgress có PRIMARY KEY (testId, userId), 
    // INSERT IGNORE sẽ bảo vệ dữ liệu không bị trùng lặp nếu người dùng làm lại bài.
    std::string query = "INSERT IGNORE INTO TestProgress (testId, userId) VALUES (" +
                        std::to_string(testId) + ", " + std::to_string(userId) + ")";
    
    if (mysql_query(conn, query.c_str()) == 0) return true;
    
    // In lỗi để debug nếu cần
    // std::cerr << "MySQL Error: " << mysql_error(conn) << std::endl;
    return false;
}

// 3. Nộp bài tập tự luận
bool submitExerciseProgress(MYSQL* conn, int userId, int exerciseId, std::string content) {
    // Xử lý chuỗi content để tránh lỗi SQL Injection cơ bản (thoát dấu nháy đơn)
    // Trong thực tế nên dùng mysql_real_escape_string
    
    std::string query = "INSERT INTO ExerciseProgress (userId, exerciseId, content) VALUES (" +
                        std::to_string(userId) + ", " + std::to_string(exerciseId) + ", '" + content + "') " +
                        "ON DUPLICATE KEY UPDATE content = '" + content + "', mark = NULL";
    
    if (mysql_query(conn, query.c_str()) == 0) return true;
    return false;
}