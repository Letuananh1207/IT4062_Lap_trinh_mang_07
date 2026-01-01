#include "user_dal.h"
#include <iostream>

User loginUser(MYSQL* conn, std::string email, std::string password) {
    User u; u.id = -1;
    std::string query = "SELECT id, username, role, level FROM NguoiDung WHERE email='" + email + "' AND password='" + password + "'";
    
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res) {
            MYSQL_ROW row = mysql_fetch_row(res);
            if (row) {
                u.id = std::stoi(row[0]);
                u.username = row[1] ? row[1] : "";
                u.role = row[2] ? row[2] : "";
                u.level = row[3] ? row[3] : "";
            }
            mysql_free_result(res);
        }
    }
    return u;
}

/**
 * Đăng ký người dùng mới
 * Chỉ nhận tham số level, còn role mặc định là 'student'
 */
bool registerUser(MYSQL* conn, std::string email, std::string user, std::string pass, std::string level) {
    // Role được fix cứng là 'student' để đảm bảo an toàn hệ thống
    std::string query = "INSERT INTO NguoiDung (email, username, password, role, level) VALUES ('" 
                        + email + "', '" 
                        + user + "', '" 
                        + pass + "', 'student', '" 
                        + level + "')";
    
    if (mysql_query(conn, query.c_str()) == 0) {
        return true;
    } else {
        std::cerr << "Loi SQL Register: " << mysql_error(conn) << std::endl;
        return false;
    }
}

bool updateUserLevel(MYSQL* conn, int userId, std::string newLevel) {
    std::string query = "UPDATE NguoiDung SET level = '" + newLevel + "' WHERE id = " + std::to_string(userId);
    return (mysql_query(conn, query.c_str()) == 0);
}