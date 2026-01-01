#include "chat_dal.h"

bool saveMessage(MYSQL* conn, int senderId, std::string content) {
    std::string query = "INSERT INTO TinNhan (senderid, content) VALUES (" + std::to_string(senderId) + ", '" + content + "')";
    return (mysql_query(conn, query.c_str()) == 0);
}

std::vector<MessageObj> getAllMessages(MYSQL* conn) {
    std::vector<MessageObj> messages;
    std::string query = "SELECT u.username, m.content, m.time FROM TinNhan m JOIN NguoiDung u ON m.senderid = u.id ORDER BY m.time ASC";
    mysql_query(conn, query.c_str());
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;
    while (res && (row = mysql_fetch_row(res))) {
        messages.push_back({row[0], row[1], row[2]});
    }
    if(res) mysql_free_result(res);
    return messages;
}