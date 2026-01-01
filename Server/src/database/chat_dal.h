#ifndef CHAT_DAL_H
#define CHAT_DAL_H
#include <mysql.h>
#include <string>
#include <vector>

struct MessageObj {
    std::string sender;
    std::string content;
    std::string time;
};

bool saveMessage(MYSQL* conn, int senderId, std::string content);
std::vector<MessageObj> getAllMessages(MYSQL* conn);

#endif