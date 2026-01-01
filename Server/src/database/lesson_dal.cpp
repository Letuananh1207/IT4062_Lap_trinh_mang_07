#include "lesson_dal.h"
#include <iostream>

std::vector<LessonObj> getLessonsByLevel(MYSQL* conn, std::string level, int userId) {
    std::vector<LessonObj> list;
    std::string query = "SELECT id, name FROM Lesson WHERE level = '" + level + "'";
    
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;

        while ((row = mysql_fetch_row(res))) {
            LessonObj lesson;
            lesson.id = std::stoi(row[0]);
            lesson.name = row[1];
            lesson.level = level;

            // 2. Lấy danh sách SubLesson kèm nhãn status (Giữ nguyên vì SubLessonProgress không đổi cấu trúc)
            std::string subQuery = 
                "SELECT sl.id, sl.name, IF(slp.id IS NULL, 'pending', 'completed') as status "
                "FROM SubLesson sl "
                "LEFT JOIN SubLessonProgress slp ON sl.id = slp.subLessonId AND slp.userId = " + std::to_string(userId) + " "
                "WHERE sl.lessonId = " + std::to_string(lesson.id);

            if (mysql_query(conn, subQuery.c_str()) == 0) {
                MYSQL_RES* subRes = mysql_store_result(conn);
                MYSQL_ROW subRow;
                while ((subRow = mysql_fetch_row(subRes))) {
                    lesson.subLessons.push_back({std::stoi(subRow[0]), subRow[1], subRow[2]});
                }
                mysql_free_result(subRes);
            }

            // 3. Lấy danh sách Test kèm nhãn status (SỬA LẠI Ở ĐÂY)
            // Vì TestProgress hiện tại có khóa chính là (testId, userId), ta chỉ cần LEFT JOIN thẳng
            std::string testQuery = 
                "SELECT t.id, t.name, "
                "IF(tp.userId IS NULL, 'pending', 'completed') as status "
                "FROM Test t "
                "LEFT JOIN TestProgress tp ON t.id = tp.testId AND tp.userId = " + std::to_string(userId) + " "
                "WHERE t.lessonId = " + std::to_string(lesson.id);

            if (mysql_query(conn, testQuery.c_str()) == 0) {
                MYSQL_RES* testRes = mysql_store_result(conn);
                MYSQL_ROW testRow;
                while ((testRow = mysql_fetch_row(testRes))) {
                    lesson.tests.push_back({std::stoi(testRow[0]), testRow[1], testRow[2]});
                }
                mysql_free_result(testRes);
            }
            list.push_back(lesson);
        }
        mysql_free_result(res);
    }
    return list;
}

SubLessonObj getSubLessonDetails(MYSQL* conn, int subLessonId, int userId) {
    SubLessonObj sub; 
    sub.id = -1;
    sub.status = "pending"; 

    // Sử dụng LEFT JOIN để lấy trạng thái từ bảng tiến độ
    std::string query = 
        "SELECT sl.id, sl.name, sl.audio, sl.word, sl.grammar, sl.passage, "
        "IF(slp.id IS NULL, 'pending', 'completed') as status "
        "FROM SubLesson sl "
        "LEFT JOIN SubLessonProgress slp ON sl.id = slp.subLessonId AND slp.userId = " + std::to_string(userId) + " "
        "WHERE sl.id = " + std::to_string(subLessonId);

    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) {
            sub.id = std::stoi(row[0]);
            sub.name = row[1] ? row[1] : "";
            sub.audio = row[2] ? row[2] : "";
            sub.word = row[3] ? row[3] : "";
            sub.grammar = row[4] ? row[4] : "";
            sub.passage = row[5] ? row[5] : "";
            sub.status = row[6] ? row[6] : "pending"; 
        }
        mysql_free_result(res);
    }
    return sub;
}