#include "exercise_dal.h"
#include <iostream>

std::vector<ExerciseObj> getExercisesByLevel(MYSQL* conn, std::string level, int userId) {
    std::vector<ExerciseObj> list;

    // Cập nhật truy vấn: Lấy thêm ep.content và ep.mark
    std::string query = 
        "SELECT e.id, e.name, e.writingquestion, e.essayLength, e.level, "
        "IF(ep.userId IS NULL, 'pending', 'completed') AS status, "
        "ep.content, " // Index 6
        "ep.mark "    // Index 7
        "FROM Exercise e "
        "LEFT JOIN ExerciseProgress ep ON e.id = ep.exerciseId AND ep.userId = " + std::to_string(userId) + " "
        "WHERE e.level = '" + level + "'";

    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                ExerciseObj ex;
                ex.id = std::stoi(row[0]);
                ex.name = row[1] ? row[1] : "";
                ex.writingquestion = row[2] ? row[2] : "";
                ex.essayLength = row[3] ? std::stoi(row[3]) : 0;
                ex.level = row[4] ? row[4] : "";
                ex.status = row[5] ? row[5] : "pending";
                ex.content = row[6] ? row[6] : ""; 
                
                // Gán điểm số: Nếu NULL thì để 0
                ex.mark = row[7] ? std::stof(row[7]) : 0.0f;
                
                list.push_back(ex);
            }
            mysql_free_result(res);
        }
    } else {
        std::cerr << "Lỗi truy vấn: " << mysql_error(conn) << std::endl;
    }
    return list;
}

ExerciseObj getExerciseDetails(MYSQL* conn, int exerciseId, int userId) {
    ExerciseObj ex; 
    ex.id = -1;

    // Thêm ep.mark vào truy vấn chi tiết
    std::string query = 
        "SELECT e.id, e.name, e.writingquestion, e.essayLength, e.level, ep.content, ep.mark "
        "FROM Exercise e "
        "LEFT JOIN ExerciseProgress ep ON e.id = ep.exerciseId AND ep.userId = " + std::to_string(userId) + " "
        "WHERE e.id = " + std::to_string(exerciseId);

    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res) {
            MYSQL_ROW row = mysql_fetch_row(res);
            if (row) {
                ex.id = std::stoi(row[0]);
                ex.name = row[1] ? row[1] : "";
                ex.writingquestion = row[2] ? row[2] : "";
                ex.essayLength = row[3] ? std::stoi(row[3]) : 0;
                ex.level = row[4] ? row[4] : "";
                ex.content = row[5] ? row[5] : "";
                ex.mark = row[6] ? std::stof(row[6]) : 0.0f;
                ex.status = ex.content.empty() ? "pending" : "completed";
            }
            mysql_free_result(res);
        }
    }
    return ex;
}

/**
 * Lấy danh sách các bài tập CHƯA ĐƯỢC CHẤM ĐIỂM (mark là NULL hoặc 0)
 */
std::vector<StudentSubmission> getAllSubmissions(MYSQL* conn) {
    std::vector<StudentSubmission> submissions;

    // Sử dụng INNER JOIN để lấy các bài đã nộp nhưng chưa có điểm
    // Điều kiện: ep.mark IS NULL (cho trường hợp mặc định DB) 
    // Hoặc ep.mark = 0 (nếu bạn khởi tạo mặc định là 0)
    std::string query = 
        "SELECT u.id, e.id, u.username, e.name, ep.content, ep.mark "
        "FROM ExerciseProgress ep "
        "JOIN NguoiDung u ON ep.userId = u.id "
        "JOIN Exercise e ON ep.exerciseId = e.id "
        "WHERE ep.mark IS NULL OR ep.mark = 0 " 
        "ORDER BY u.username ASC"; 

    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                StudentSubmission sub;
                sub.userId = std::stoi(row[0]);
                sub.exerciseId = std::stoi(row[1]);
                sub.studentName = row[2] ? row[2] : "Unknown";
                sub.exerciseName = row[3] ? row[3] : "Unknown";
                sub.content = row[4] ? row[4] : "";
                sub.mark = row[5] ? std::stof(row[5]) : 0.0f;
                
                submissions.push_back(sub);
            }
            mysql_free_result(res);
        }
    } else {
        std::cerr << "Loi lay danh sach bai cho cham: " << mysql_error(conn) << std::endl;
    }
    return submissions;
}

/**
 * Cập nhật điểm số cho bài tập của một học sinh cụ thể
 * Trả về true nếu thành công, false nếu thất bại
 */
bool updateExerciseMark(MYSQL* conn, int userId, int exerciseId, float mark) {
    // Sử dụng câu lệnh UPDATE để cập nhật điểm cho bản ghi đã tồn tại
    std::string query = "UPDATE ExerciseProgress SET mark = " + std::to_string(mark) + 
                        " WHERE userId = " + std::to_string(userId) + 
                        " AND exerciseId = " + std::to_string(exerciseId);

    if (mysql_query(conn, query.c_str()) == 0) {
        // Kiểm tra xem có dòng nào thực sự được cập nhật không
        if (mysql_affected_rows(conn) > 0) {
            std::cout << "[DB]: Cap nhat diem thanh cong cho User " << userId 
                      << " Bai tap " << exerciseId << " Diem: " << mark << std::endl;
            return true;
        } else {
            std::cerr << "[DB WARN]: Khong tim thay ban ghi de cap nhat diem!" << std::endl;
            return false;
        }
    } else {
        std::cerr << "[DB ERROR]: Loi cap nhat diem: " << mysql_error(conn) << std::endl;
        return false;
    }
}