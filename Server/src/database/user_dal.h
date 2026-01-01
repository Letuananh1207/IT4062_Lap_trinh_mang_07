#ifndef USER_DAL_H
#define USER_DAL_H

#include <mysql.h>
#include <string>

struct User {
    int id;
    std::string username;
    std::string role;
    std::string level;
};

/**
 * @brief Trả về User nếu thành công, id = -1 nếu thất bại
 */
User loginUser(MYSQL* conn, std::string email, std::string password);

/**
 * @brief Đăng ký tài khoản mới với đầy đủ thông tin trình độ và vai trò
 * Cập nhật: Thêm tham số level và role
 */
bool registerUser(MYSQL* conn, std::string email, std::string user, std::string pass, std::string level);

/**
 * @brief Cập nhật trình độ cho User hiện tại
 */
bool updateUserLevel(MYSQL* conn, int userId, std::string newLevel);

#endif