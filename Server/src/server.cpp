#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <thread>

#include <winsock2.h> 
#include <windows.h> 
#include <ws2tcpip.h> 

#include "database/db_manager.h"
#include "database/user_dal.h"
#include "database/lesson_dal.h"
#include "database/test_dal.h"
#include "database/chat_dal.h"
#include "database/exercise_dal.h"
#include "database/progress_dal.h" 
#include "database/game_dal.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "libmysql.lib")

// --- HÀM BỔ TRỢ ---
std::string escapeJson(const std::string& input) {
    std::string output;
    for (char c : input) {
        switch (c) {
            case '"':  output += "\\\""; break;
            case '\\': output += "\\\\"; break;
            case '\b': output += "\\b";  break;
            case '\f': output += "\\f";  break;
            case '\n': output += "\\n";  break;
            case '\r': output += "\\r";  break;
            case '\t': output += "\\t";  break;
            default:   output += c;      break;
        }
    }
    return output;
}

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) tokens.push_back(token);
    return tokens;
}

std::string makeJsonResponse(int code, std::string msg, std::string data = "{}") {
    return "{\"code\": " + std::to_string(code) + ", \"message\": \"" + msg + "\", \"data\": " + data + "}\n";
}

// --- HÀM XỬ LÝ CHÍNH ---
std::string handleClientCommand(MYSQL* conn, const std::string& rawCommand) {
    std::string cmdClean = rawCommand;
    // Loại bỏ các ký tự điều khiển cuối chuỗi (thường do socket gửi kèm)
    cmdClean.erase(std::remove(cmdClean.begin(), cmdClean.end(), '\n'), cmdClean.end());
    cmdClean.erase(std::remove(cmdClean.begin(), cmdClean.end(), '\r'), cmdClean.end());

    std::vector<std::string> tokens = split(cmdClean, '|');
    if (tokens.empty()) return makeJsonResponse(400, "Lenh trong");

    std::string action = tokens[0];

    // --- NHÓM 1: TÀI KHOẢN ---
    if (action == "REGISTER") {
        // Protocol: REGISTER | email | username | password | level
        // Tokens size sẽ là 5
        if (tokens.size() < 5) {
            return makeJsonResponse(400, "Thiếu tham số đăng ký (Cần đủ email, user, pass, level)");
        }

        std::string email = tokens[1];
        std::string user  = tokens[2];
        std::string pass  = tokens[3];
        std::string level = tokens[4];

        if (registerUser(conn, email, user, pass, level)) {
            return makeJsonResponse(200, "Dang ky thanh cong");
        } else {
            return makeJsonResponse(500, "Lỗi đăng ký (Email hoặc Username đã tồn tại)");
        }
    }

    if (action == "LOGIN") {
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so LOGIN");
        User u = loginUser(conn, tokens[1], tokens[2]);
        if (u.id != -1) {
            std::string data = "{\"userId\":" + std::to_string(u.id) + 
                               ",\"user\":\"" + u.username + "\"" +
                               ",\"level\":\"" + u.level + "\"" +
                               ",\"role\":\"" + u.role + "\"}";
            return makeJsonResponse(200, "Dang nhap thanh cong", data);
        }
        return makeJsonResponse(401, "Sai tai khoan hoac mat khau");
    }

    if (action == "SELECT_LEVEL") {
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so LEVEL");
        if (updateUserLevel(conn, std::stoi(tokens[1]), tokens[2]))
            return makeJsonResponse(200, "Cap nhat level thanh cong", "{\"newLevel\":\"" + tokens[2] + "\"}");
        return makeJsonResponse(500, "Loi database khi cap nhat level");
    }

    // --- NHÓM 2: HỌC TẬP & TRẮC NGHIỆM ---
    if (action == "GET_LESSONS") {
        if (tokens.size() < 2) return makeJsonResponse(400, "Thieu User ID");
        int userId = std::stoi(tokens[1]);
        
        std::string q = "SELECT level FROM NguoiDung WHERE id = " + std::to_string(userId);
        mysql_query(conn, q.c_str());
        MYSQL_RES* res = mysql_store_result(conn);
        if (!res) return makeJsonResponse(500, "Loi truy van level");
        
        MYSQL_ROW row = mysql_fetch_row(res);
        if (!row) { mysql_free_result(res); return makeJsonResponse(404, "User ko ton tai"); }
        std::string userLevel = row[0];
        mysql_free_result(res);

        std::vector<LessonObj> lessons = getLessonsByLevel(conn, userLevel, userId);
        std::string data = "[";
        for (size_t i = 0; i < lessons.size(); ++i) {
            data += "{\"id\":" + std::to_string(lessons[i].id) + ",";
            data += "\"name\":\"" + escapeJson(lessons[i].name) + "\",";
            data += "\"level\":\"" + lessons[i].level + "\",";
            data += "\"subLessons\":[";
            for (size_t j = 0; j < lessons[i].subLessons.size(); ++j) {
                data += "{\"id\":" + std::to_string(lessons[i].subLessons[j].id) + ",";
                data += "\"name\":\"" + escapeJson(lessons[i].subLessons[j].name) + "\",";
                data += "\"status\":\"" + lessons[i].subLessons[j].status + "\"}";
                if (j < lessons[i].subLessons.size() - 1) data += ",";
            }
            data += "],\"tests\":[";
            for (size_t k = 0; k < lessons[i].tests.size(); ++k) {
                data += "{\"id\":" + std::to_string(lessons[i].tests[k].id) + ",";
                data += "\"name\":\"" + escapeJson(lessons[i].tests[k].name) + "\",";
                data += "\"status\":\"" + lessons[i].tests[k].status + "\"}";
                if (k < lessons[i].tests.size() - 1) data += ",";
            }
            data += "]}";
            if (i < lessons.size() - 1) data += ",";
        }
        data += "]";
        return makeJsonResponse(200, "Lay danh sach bai hoc thanh cong", data);
    }

    if (action == "GET_SUBLESSON") {
        // Cập nhật: Nhận 3 tham số GET_SUBLESSON|subId|userId để lấy status cho nút Hoàn thành
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu SubID hoac UserID");
        int subId = std::stoi(tokens[1]);
        int userId = std::stoi(tokens[2]);

        SubLessonObj s = getSubLessonDetails(conn, subId, userId);
        if (s.id == -1) return makeJsonResponse(404, "Khong tim thay chi tiet");

        std::string data = "{\"id\":" + std::to_string(s.id) + 
                           ",\"name\":\"" + escapeJson(s.name) + "\"" +
                           ",\"audio\":\"" + s.audio + "\"" +
                           ",\"word\":\"" + s.word + "\"" +
                           ",\"grammar\":\"" + s.grammar + "\"" +
                           ",\"passage\":\"" + escapeJson(s.passage) + "\"" +
                           ",\"status\":\"" + s.status + "\"}"; // Trả về status để Client ẩn nút
        return makeJsonResponse(200, "Thanh cong", data);
    }

    if (action == "GET_QUESTIONS") {
        if (tokens.size() < 2) return makeJsonResponse(400, "Thieu TestID");
        std::vector<QuestionObj> qs = getQuestionsByTest(conn, std::stoi(tokens[1]));
        std::string data = "[";
        for (size_t i = 0; i < qs.size(); ++i) {
            data += "{\"id\":" + std::to_string(qs[i].id) + 
                    ",\"q\":\"" + escapeJson(qs[i].question) + "\"" +
                    ",\"a1\":\"" + escapeJson(qs[i].ans1) + "\"" +
                    ",\"a2\":\"" + escapeJson(qs[i].ans2) + "\"" +
                    ",\"a3\":\"" + escapeJson(qs[i].ans3) + "\"" +
                    ",\"a4\":\"" + escapeJson(qs[i].ans4) + "\"" +
                    ",\"c\":\"" + escapeJson(qs[i].correct) + "\"}";
            if (i < qs.size() - 1) data += ",";
        }
        data += "]";
        return makeJsonResponse(200, "Thanh cong", data);
    }
    
    if (action == "SUBMIT_SUBLESSON") {
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so SUBMIT_SUBLESSON");
        int userId = std::stoi(tokens[1]);
        int subId = std::stoi(tokens[2]);

        if (submitSubLessonProgress(conn, userId, subId)) {
            return makeJsonResponse(200, "Ghi nhan hoan thanh bai hoc thanh cong");
        }
        return makeJsonResponse(500, "Loi database khi ghi nhan tien do");
    }

    if (action == "SUBMIT_TEST") {
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so SUBMIT_TEST");
        int userId = std::stoi(tokens[1]);
        int testContentId = std::stoi(tokens[2]);
        
        if (submitTestProgress(conn, userId, testContentId)) {
            return makeJsonResponse(200, "Ghi nhan hoan thanh bai kiem tra thanh cong");
        }
        return makeJsonResponse(500, "Loi database khi ghi nhan ket qua test");
    }

    if (action == "SUBMIT_EXERCISE") {
        // Client gửi: SUBMIT_EXERCISE|userId|exerciseId|content
        if (tokens.size() < 4) return makeJsonResponse(400, "Thieu tham so nop bai");
        int userId = std::stoi(tokens[1]);
        int exId = std::stoi(tokens[2]);
        std::string content = tokens[3]; 

        if (submitExerciseProgress(conn, userId, exId, content)) {
            return makeJsonResponse(200, "Nop bai tu luan thanh cong");
        }
        return makeJsonResponse(500, "Loi khi luu bai tu luan vao database");
    }

    // --- NHÓM 3: BÀI TẬP TỰ LUẬN (Giao diện danh sách) ---
    if (action == "GET_EXERCISES") {
        if (tokens.size() < 2) return makeJsonResponse(400, "Thieu User ID");
        int userId = std::stoi(tokens[1]);
        
        std::string q = "SELECT level FROM NguoiDung WHERE id = " + std::to_string(userId);
        mysql_query(conn, q.c_str());
        MYSQL_RES* res = mysql_store_result(conn);
        if (!res) return makeJsonResponse(500, "Loi DB");
        
        MYSQL_ROW row = mysql_fetch_row(res);
        if (!row) { 
            mysql_free_result(res); 
            return makeJsonResponse(404, "User ko ton tai"); 
        }
        std::string userLevel = row[0];
        mysql_free_result(res);

        std::vector<ExerciseObj> exs = getExercisesByLevel(conn, userLevel, userId);
        
        std::string data = "[";
        for (size_t i = 0; i < exs.size(); ++i) {
            data += "{";
            data += "\"id\":" + std::to_string(exs[i].id) + ",";
            data += "\"title\":\"" + escapeJson(exs[i].name) + "\",";
            data += "\"question\":\"" + escapeJson(exs[i].writingquestion) + "\",";
            data += "\"status\":\"" + exs[i].status + "\",";
            data += "\"content\":\"" + escapeJson(exs[i].content) + "\",";
            
            // CẬP NHẬT: Thêm trường mark vào JSON
            data += "\"mark\":" + std::to_string(exs[i].mark); 
            
            data += "}";
            if (i < exs.size() - 1) data += ",";
        }
        data += "]";
        
        return makeJsonResponse(200, "Lay danh sach bai tap thanh cong", data);
    }

    if (action == "GET_ALL_SUBMISSIONS") {
        std::vector<StudentSubmission> subs = getAllSubmissions(conn);
        
        std::string data = "[";
        for (size_t i = 0; i < subs.size(); ++i) {
            data += "{";
            data += "\"userId\":" + std::to_string(subs[i].userId) + ",";
            data += "\"exerciseId\":" + std::to_string(subs[i].exerciseId) + ",";
            data += "\"studentName\":\"" + escapeJson(subs[i].studentName) + "\",";
            data += "\"exerciseName\":\"" + escapeJson(subs[i].exerciseName) + "\",";
            data += "\"content\":\"" + escapeJson(subs[i].content) + "\",";
            data += "\"mark\":" + std::to_string(subs[i].mark);
            data += "}";
            if (i < subs.size() - 1) data += ",";
        }
        data += "]";
        
        return makeJsonResponse(200, "Lay danh sach cham diem thanh cong", data);
    }

    if (action == "GRADE_EXERCISE") {
        if (tokens.size() < 4) return makeJsonResponse(400, "Thieu tham so cham diem");
        
        int targetStudentId = std::stoi(tokens[1]);
        int exerciseId = std::stoi(tokens[2]);
        float mark = std::stof(tokens[3]);

        if (updateExerciseMark(conn, targetStudentId, exerciseId, mark)) {
            return makeJsonResponse(200, "Cham diem thanh cong!");
        } else {
            return makeJsonResponse(500, "Loi khi luu diem vao co so du lieu");
        }
    }
    
    // --- NHÓM 4: CHAT ---
    if (action == "SEND_CHAT") {
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tin nhan");
        if (saveMessage(conn, std::stoi(tokens[1]), tokens[2])) return makeJsonResponse(200, "Da gui");
        return makeJsonResponse(500, "Loi luu tin nhan");
    }

    if (action == "GET_CHAT") {
        std::vector<MessageObj> msgs = getAllMessages(conn);
        std::string data = "[";
        for (size_t i = 0; i < msgs.size(); ++i) {
            data += "{\"user\":\"" + escapeJson(msgs[i].sender) + "\",\"msg\":\"" + escapeJson(msgs[i].content) + "\",\"time\":\"" + msgs[i].time + "\"}";
            if (i < msgs.size() - 1) data += ",";
        }
        data += "]";
        return makeJsonResponse(200, "Thanh cong", data);
    }

    // --- NHÓM 5: TRÒ CHƠI (GAMES) ---
    if (action == "GET_VOCAB_MATCH") {
        std::vector<VocabMatchObj> data = getRandomVocabMatches(conn, 5);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"word\":\"" + escapeJson(data[i].word) + "\",";
            json += "\"def\":\"" + escapeJson(data[i].definition) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay VocabMatch thanh cong", json);
    }

    if (action == "GET_GRAMMAR_RACE") {
        std::vector<GrammarRaceObj> data = getRandomGrammarRaces(conn, 5);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"text\":\"" + escapeJson(data[i].text) + "\",";
            json += "\"opts\":[\"" + escapeJson(data[i].options[0]) + "\",\"" + escapeJson(data[i].options[1]) + "\",\"" + escapeJson(data[i].options[2]) + "\"],";
            json += "\"ans\":\"" + escapeJson(data[i].ans) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay GrammarRace thanh cong", json);
    }

    if (action == "GET_WORD_SCRAMBLE") {
        std::vector<WordScrambleObj> data = getRandomWordScrambles(conn, 5);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"word\":\"" + escapeJson(data[i].word) + "\",";
            json += "\"hint\":\"" + escapeJson(data[i].hint) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay WordScramble thanh cong", json);
    }

    if (action == "GET_IDIOM_QUIZ") {
        std::vector<IdiomQuizObj> data = getRandomIdiomQuizzes(conn, 5);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{";
            json += "\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"idiom\":\"" + escapeJson(data[i].idiom) + "\",";
            json += "\"context\":\"" + escapeJson(data[i].context) + "\",";
            json += "\"options\":[";
            for (size_t j = 0; j < data[i].options.size(); ++j) {
                json += "\"" + escapeJson(data[i].options[j]) + "\"";
                if (j < data[i].options.size() - 1) json += ",";
            }
            json += "],";
            json += "\"answer\":\"" + escapeJson(data[i].answer) + "\"";
            json += "}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay IdiomQuiz thanh cong", json);
    }


    // 5.2: THÊM NỘI DUNG MỚI (Dành cho Admin)
    if (action == "ADD_VOCAB") {
        // Format: ADD_VOCAB | word | definition
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so ADD_VOCAB");
        if (addVocabMatch(conn, tokens[1], tokens[2])) 
            return makeJsonResponse(200, "Them tu vung thanh cong");
        return makeJsonResponse(500, "Loi database khi them tu vung");
    }

    if (action == "ADD_GRAMMAR") {
        // Format: ADD_GRAMMAR | text | opt1 | opt2 | opt3 | ans
        if (tokens.size() < 6) return makeJsonResponse(400, "Thieu tham so ADD_GRAMMAR");
        std::vector<std::string> opts = {tokens[2], tokens[3], tokens[4]};
        if (addGrammarRace(conn, tokens[1], opts, tokens[5]))
            return makeJsonResponse(200, "Them ngu phap thanh cong");
        return makeJsonResponse(500, "Loi database khi them ngu phap");
    }

    if (action == "ADD_SCRAMBLE") {
        // Format: ADD_SCRAMBLE | word | hint
        if (tokens.size() < 3) return makeJsonResponse(400, "Thieu tham so ADD_SCRAMBLE");
        if (addWordScramble(conn, tokens[1], tokens[2]))
            return makeJsonResponse(200, "Them xao tron tu thanh cong");
        return makeJsonResponse(500, "Loi database khi them scramble");
    }

    if (action == "ADD_IDIOM") {
        // Format: ADD_IDIOM | idiom | context | options(split by '|') | answer
        // Note: tokens[3] contains multiple options separated by a secondary delimiter if needed
        // Or simple: ADD_IDIOM | idiom | context | opt1 | opt2 | opt3 | opt4 | answer
        if (tokens.size() < 8) return makeJsonResponse(400, "Thieu tham so ADD_IDIOM");
        std::vector<std::string> opts = {tokens[3], tokens[4], tokens[5], tokens[6]};
        if (addIdiomQuiz(conn, tokens[1], tokens[2], opts, tokens[7]))
            return makeJsonResponse(200, "Them thanh ngu thanh cong");
        return makeJsonResponse(500, "Loi database khi them idiom");
    }

    // --- NHÓM 5.3: LẤY TẤT CẢ DỮ LIỆU GAME (MỚI THÊM) ---
    
    if (action == "GET_ALL_VOCAB") {
        std::vector<VocabMatchObj> data = getAllVocabMatches(conn);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"word\":\"" + escapeJson(data[i].word) + "\",";
            json += "\"def\":\"" + escapeJson(data[i].definition) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay tat ca VocabMatch thanh cong", json);
    }

    if (action == "GET_ALL_GRAMMAR") {
        std::vector<GrammarRaceObj> data = getAllGrammarRaces(conn);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"text\":\"" + escapeJson(data[i].text) + "\",";
            json += "\"opts\":[\"" + escapeJson(data[i].options[0]) + "\",\"" + escapeJson(data[i].options[1]) + "\",\"" + escapeJson(data[i].options[2]) + "\"],";
            json += "\"ans\":\"" + escapeJson(data[i].ans) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay tat ca GrammarRace thanh cong", json);
    }

    if (action == "GET_ALL_SCRAMBLE") {
        std::vector<WordScrambleObj> data = getAllWordScrambles(conn);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"word\":\"" + escapeJson(data[i].word) + "\",";
            json += "\"hint\":\"" + escapeJson(data[i].hint) + "\"}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay tat ca WordScramble thanh cong", json);
    }

    if (action == "GET_ALL_IDIOM") {
        std::vector<IdiomQuizObj> data = getAllIdiomQuizzes(conn);
        std::string json = "[";
        for (size_t i = 0; i < data.size(); ++i) {
            json += "{";
            json += "\"id\":" + std::to_string(data[i].id) + ",";
            json += "\"idiom\":\"" + escapeJson(data[i].idiom) + "\",";
            json += "\"context\":\"" + escapeJson(data[i].context) + "\",";
            json += "\"options\":[";
            for (size_t j = 0; j < data[i].options.size(); ++j) {
                json += "\"" + escapeJson(data[i].options[j]) + "\"";
                if (j < data[i].options.size() - 1) json += ",";
            }
            json += "],";
            json += "\"answer\":\"" + escapeJson(data[i].answer) + "\"";
            json += "}";
            if (i < data.size() - 1) json += ",";
        }
        json += "]";
        return makeJsonResponse(200, "Lay tat ca IdiomQuiz thanh cong", json);
    }

    return makeJsonResponse(404, "Lenh khong hop le");
}

// --- LUỒNG XỬ LÝ CLIENT ---
void handleClient(SOCKET clientSock, std::string ip, int port) {
    std::cout << "\n[CONNECTED] " << ip << ":" << port << "\n";
    MYSQL* conn = connectDB(); 
    if (!conn) {
        std::cerr << "[DATABASE ERROR] Cannot connect to DB for " << ip << "\n";
        closesocket(clientSock);
        return;
    }

    char buf[16384]; 
    while (true) {
        memset(buf, 0, sizeof(buf));
        int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
        
        if (n <= 0) {
            break; // Ngắt kết nối
        }

        std::string rawCommand(buf);
        
        // --- LOG TIN NHẮN NHẬN ĐƯỢC ---
        std::cout << "------------------------------------------\n";
        std::cout << "[RECEIVE from " << ip << "]: " << rawCommand << "\n";

        // Xử lý lệnh
        std::string resp = handleClientCommand(conn, rawCommand);
        
        // --- LOG DỮ LIỆU TRẢ VỀ ---
        // Lưu ý: Nếu data quá dài (như danh sách bài học), bạn có thể giới hạn số ký tự in ra
        std::cout << "[RESPONSE to " << ip << "]: " << resp; 
        std::cout << "------------------------------------------\n";

        send(clientSock, resp.c_str(), (int)resp.size(), 0);
    }

    std::cout << "[DISCONNECTED] " << ip << "\n";
    mysql_close(conn);
    closesocket(clientSock);
}

// --- MAIN ---
int main() {
    SetDllDirectoryA("..\\lib");

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cout << "Loi bind Port 5000\n";
        return 1;
    }

    listen(listenSock, SOMAXCONN);
    std::cout << "SERVER ONLINE - LISTENING ON PORT 5000\n";

    while (true) {
        sockaddr_in cAddr;
        int len = sizeof(cAddr);
        SOCKET cSock = accept(listenSock, (sockaddr*)&cAddr, &len);
        if (cSock != INVALID_SOCKET) {
            char ip[16];
            inet_ntop(AF_INET, &cAddr.sin_addr, ip, 16);
            std::thread(handleClient, cSock, std::string(ip), ntohs(cAddr.sin_port)).detach();
        }
    }

    closesocket(listenSock);
    WSACleanup();
    return 0;
}