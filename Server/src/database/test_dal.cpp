#include "test_dal.h"
#include <string>

// Lấy danh sách các bài Test thuộc một Lesson
std::vector<TestObj> getTestsByLesson(MYSQL* conn, int lessonId) {
    std::vector<TestObj> list;
    std::string query = "SELECT id, name FROM Test WHERE lessonId = " + std::to_string(lessonId);
    
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            list.push_back({
                std::stoi(row[0]), 
                row[1] ? row[1] : ""
            });
        }
        if (res) mysql_free_result(res);
    }
    return list;
}

// Lấy danh sách câu hỏi thuộc một bài Test (Đã bổ sung ID câu hỏi)
std::vector<QuestionObj> getQuestionsByTest(MYSQL* conn, int testId) {
    std::vector<QuestionObj> questions;
    // Bổ sung cột 'id' vào câu truy vấn
    std::string query = "SELECT id, question, ans1, ans2, ans3, ans4, correctans FROM TestContent WHERE testid = " + std::to_string(testId);
    
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            QuestionObj q;
            q.id = std::stoi(row[0]);             // Gán ID để gửi về client nộp tiến độ
            q.question = row[1] ? row[1] : "";
            q.ans1 = row[2] ? row[2] : "";
            q.ans2 = row[3] ? row[3] : "";
            q.ans3 = row[4] ? row[4] : "";
            q.ans4 = row[5] ? row[5] : "";
            q.correct = row[6] ? row[6] : "";
            questions.push_back(q);
        }
        if (res) mysql_free_result(res);
    }
    return questions;
}