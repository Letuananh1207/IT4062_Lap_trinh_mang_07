#include "db_manager.h"
#include <iostream>

MYSQL* connectDB() {
    MYSQL* conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, DB_HOST.c_str(), DB_USER.c_str(), DB_PASS.c_str(), DB_NAME.c_str(), 3306, NULL, 0)) {
        std::cerr << "Lỗi kết nối MySQL: " << mysql_error(conn) << std::endl;
        return NULL;
    }
    mysql_set_character_set(conn, "utf8mb4");
    return conn;
}