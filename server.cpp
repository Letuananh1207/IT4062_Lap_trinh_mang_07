#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>

#include <winsock2.h>
#include <ws2tcpip.h>


#pragma comment(lib, "ws2_32.lib")

// ================= HÀM PHỤ =================

// Tách chuỗi theo ký tự delim (mặc định '|')
std::vector<std::string> split(const std::string &s, char delim = '|') {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    // Tách theo delim, nhưng không giới hạn số lượng tham số
    while (std::getline(ss, item, delim)) {
        out.push_back(item);
    }
    return out;
}

// Hàm mới: Tạo response dạng JSON (Restful API Style)
// Trả về JSON: {"code": X, "message": "...", "data": {...}}\n
std::string makeJsonResponse(int code, const std::string& msg, const std::string& data = "{}") {
    std::stringstream ss;
    ss << "{\"code\": " << code 
       << ", \"message\": \"" << msg 
       << "\", \"data\": " << data 
       << "}\n";
    return ss.str();
}

// Xử lý 1 command, trả về response JSON mô phỏng với mã 2xx/4xx
std::string handleCommand(const std::string& lineRaw) {
    // Bỏ \r\n ở cuối nếu có
    std::string line = lineRaw;

    while (line.size() > 0 &&
           (line[line.size() - 1] == '\n' || line[line.size() - 1] == '\r')) {
        line.erase(line.size() - 1);
    }

    std::vector<std::string> parts = split(line);
    if (parts.empty()) {
        return makeJsonResponse(400, "Lenh rong"); // 400 Bad Request
    }
    std::string cmd = parts[0];
    std::string msg;
    std::string data = "{}"; 
    int code = 200; // Mặc định là 200 OK

    // Mô phỏng logic xử lý và tạo JSON phản hồi
    if (cmd == "REGISTER") {
        msg = "Dang ky thanh cong";
        code = 201; // 201 Created cho tài nguyên mới
    } 
    else if (cmd == "LOGIN") {
        msg = "Dang nhap thanh cong";
        data = R"({"userId" : "U123", "username" : "TestUser"})";
    } 
    else if (cmd == "SELECT_LEVEL") {
        msg = "Chon level thanh cong";
    } 
    else if (cmd == "GET_LESSONS") {
        msg = "Lay danh sach bai hoc thanh cong";
        data = R"({"lessonList" : [
            {"id" : "L1", "name" : "Lesson 1: Basics", "exerciseList" : ["E1", "E2"]},
            {"id" : "L2", "name" : "Lesson 2: Advanced", "exerciseList" : ["E3"]}
        ]})";
    } 
    else if (cmd == "GET_LESSON") {
        msg = "Lay chi tiet bai hoc thanh cong";
        data = R"({"video_link" : "https://video.com/l1", "audio_link" : "https://audio.com/l1", "passage" : "This is the reading passage.", "word_link": "https://words.com/l1", "grammar_link" : "https://grammar.com/l1"})";
    } 
    else if (cmd == "GET_TESTS") {
        msg = "Lay danh sach bai kiem tra thanh cong";
        data = R"({"testList" : [
            {"id" : "T1", "name" : "Midterm Exam"},
            {"id" : "T2", "name" : "Final Test"}
        ]})";
    } 
    else if (cmd == "GET_TEST") {
        msg = "Lay chi tiet bai kiem tra thanh cong";
        data = R"({"questionList" : [
            {"question" : "What is C++?", "answerList" : ["A", "B", "C"], "corectAns" : "C"},
            {"question" : "Who invented C++?", "answerList" : ["X", "Y"], "corectAns" : "X"}
        ]})";
    } 
    else if (cmd == "GET_EXERCISE") {
        msg = "Lay bai tap thanh cong";
        data = R"({"question" : "Write a C++ server program."})";
    } 
    else if (cmd == "SUBMIT_EXERCISE") {
        msg = "Nop bai tap thanh cong";
    } 
    else if (cmd == "GET_STUDENT_EXERCISE") {
        msg = "Lay danh sach bai nop cua sinh vien thanh cong";
        data = R"({"studentexList" : ["SEx1", "SEx2", "SEx3"]})";
    } 
    else if (cmd == "SUBMIT_STUDENT_EXERCISE") {
        msg = "Cham diem bai tap thanh cong";
    } 
    else if (cmd == "GET_EXERCISE_SCORE") {
        msg = "Lay diem bai tap thanh cong";
        data = R"({"score": "9.5", "comment" : "Bai lam rat tot."})";
    } 
    else if (cmd == "GET_CHAT") {
        msg = "Lay tin nhan thanh cong";
        data = R"({"messageList" : [
            {"sender" : "Client1", "message" : "Hello server"},
            {"sender" : "Server", "message" : "Hi Client1"}
        ]})";
    } 
    else if (cmd == "SEND_CHAT") {
        msg = "Gui tin nhan thanh cong";
    } 
    else {
        msg = "Lenh khong ho tro: " + cmd;
        code = 400; // 400 Bad Request cho lệnh không hợp lệ
    }

    // Trả về response JSON với mã 2xx hoặc 4xx
    return makeJsonResponse(code, msg, data);
}

// x? l 1 client (KHNG dng thread, ph?c v? tu?n t?)
void handleClient(SOCKET clientSock) {
    std::cout << "Client connected\n";

    std::string buffer;
    char buf[1024];

    while (true) {
        int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break; // client dừng kết nối

        buf[n] = '\0';
        buffer += buf;

        // xử lý từng dòng kết thúc bằng '\n'
        size_t pos;
        while ((pos = buffer.find('\n')) != std::string::npos) {
            std::string line = buffer.substr(0, pos + 1);
            buffer.erase(0, pos + 1);

            if (line.empty()) continue;

            std::cout << "REQ: " << line;
            std::string resp = handleCommand(line);
            std::cout << "RES: " << resp;
            send(clientSock, resp.c_str(), (int)resp.size(), 0);
        }
    }

    std::cout << "Client disconnected\n";
    closesocket(clientSock);
}

int main() {
    // ========== Khởi tạo Winsock ==========
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        std::cout << "WSAStartup failed\n";
        return 1;
    }

    int port = 5000;

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSock == INVALID_SOCKET) {
        std::cout << "Cannot create socket\n";
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cout << "Bind error\n";
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    if (listen(listenSock, 5) == SOCKET_ERROR) {
        std::cout << "Listen error\n";
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    std::cout << "Server listening on port " << port << "\n";

    while (true) {
        sockaddr_in clientAddr;
        int len = sizeof(clientAddr);
        SOCKET clientSock = accept(listenSock, (sockaddr*)&clientAddr, &len);
        if (clientSock == INVALID_SOCKET) continue;

        // xử lý client (tuần tự, không thread)
        handleClient(clientSock);
    }

    closesocket(listenSock);
    WSACleanup();
    return 0;
}