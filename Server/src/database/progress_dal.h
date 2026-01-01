#ifndef PROGRESS_DAL_H
#define PROGRESS_DAL_H

#include <mysql.h>
#include <string>

// --- SUBLESSON PROGRESS ---
/**
 * @brief Ghi nhận người dùng đã học xong một bài học nhỏ
 */
bool submitSubLessonProgress(MYSQL* conn, int userId, int subLessonId);

// --- TEST PROGRESS ---
/**
 * @brief Ghi nhận người dùng đã trả lời một câu hỏi trắc nghiệm
 */
bool submitTestProgress(MYSQL* conn, int userId, int testContentId);

// --- EXERCISE PROGRESS ---
/**
 * @brief Người dùng nộp bài tập tự luận
 */
bool submitExerciseProgress(MYSQL* conn, int userId, int exerciseId, std::string content);

#endif