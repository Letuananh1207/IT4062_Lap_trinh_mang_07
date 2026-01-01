#ifndef DB_MANAGER_H
#define DB_MANAGER_H

#include <mysql.h>
#include <string>

// Cấu hình Database
const std::string DB_HOST = "127.0.0.1";
const std::string DB_USER = "root";
const std::string DB_PASS = "root"; // Thay bằng pass của bạn
const std::string DB_NAME = "english_learning_system";

MYSQL* connectDB();

#endif