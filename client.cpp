#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits> // Dùng cho std::numeric_limits

#include <winsock2.h>
#include <ws2tcpip.h>

// Bắt buộc liên kết thư viện Winsock (tương tự như server)
#pragma comment(lib, "ws2_32.lib")

// Địa chỉ và cổng của server
const std::string SERVER_IP = "127.0.0.1"; // Hoặc "localhost"
const int SERVER_PORT = 5000;

/**
 * @brief Gửi một chuỗi lệnh tới server và in ra phản hồi.
 * (Hàm này được giữ nguyên)
 */
void sendCommand(SOCKET sock, const std::string& command) {
    // 1. Gửi lệnh
    int sendResult = send(sock, command.c_str(), (int)command.size(), 0);
    if (sendResult == SOCKET_ERROR) {
        std::cout << "Send failed: " << WSAGetLastError() << "\n";
        return;
    }
    std::cout << "\n--> SENT: " << command;

    // 2. Nhận phản hồi
    std::string buffer;
    char buf[1024];

    // Chúng ta giả định server luôn kết thúc phản hồi bằng '\n'
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            if (n == 0) {
                std::cout << "Server closed connection.\n";
            } else {
                std::cout << "Recv failed: " << WSAGetLastError() << "\n";
            }
            return;
        }

        buf[n] = '\0';
        buffer += buf;

        size_t pos = buffer.find('\n');
        if (pos != std::string::npos) {
            std::string resp = buffer.substr(0, pos + 1);
            std::cout << "<-- RECV: " << resp;
            buffer.erase(0, pos + 1);
            break;
        }
    }
}

/**
 * @brief Hiển thị menu và xử lý lựa chọn của người dùng.
 */
void interactiveMenu(SOCKET clientSock) {
    int choice;
    std::string command;
    std::string param1, param2, param3, param4;

    while (true) {
        std::cout << "\n================ MENU TUONG TAC ==============\n";
        std::cout << "1. REGISTER (email|user|pass)\n";
        std::cout << "2. LOGIN (email|pass)\n";
        std::cout << "3. SELECT_LEVEL (userId|level)\n";
        std::cout << "4. GET_LESSONS (userId)\n";
        std::cout << "5. GET_LESSON (lessonId)\n";
        std::cout << "6. GET_TESTS (userId)\n";
        std::cout << "7. GET_TEST (testId)\n";
        std::cout << "8. GET_EXERCISE (exerciseId)\n";
        std::cout << "9. SUBMIT_EXERCISE (exerciseId|TEXT)\n";
        std::cout << "10. GET_STUDENT_EXERCISE (exerciseId)\n";
        std::cout << "11. SUBMIT_STUDENT_EXERCISE (ex_studentId|score|comment)\n";
        std::cout << "12. GET_EXERCISE_SCORE (exercideId)\n";
        std::cout << "13. GET_CHAT (receivername)\n";
        std::cout << "14. SEND_CHAT (receivername|message)\n";
        std::cout << "0. EXIT\n";
        std::cout << "----------------------------------------------\n";
        std::cout << "Nhap lua chon: ";
        
        // Đọc lựa chọn
        if (!(std::cin >> choice)) {
            std::cout << "Loi nhap. Vui long nhap so.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Xóa bộ đệm

        switch (choice) {
            case 1: // REGISTER | email | username | password
                std::cout << "Nhap Email: "; std::getline(std::cin, param1);
                std::cout << "Nhap Username: "; std::getline(std::cin, param2);
                std::cout << "Nhap Password: "; std::getline(std::cin, param3);
                command = "REGISTER|" + param1 + "|" + param2 + "|" + param3 + "\n";
                break;
            case 2: // LOGIN | email | password
                std::cout << "Nhap Email: "; std::getline(std::cin, param1);
                std::cout << "Nhap Password: "; std::getline(std::cin, param2);
                command = "LOGIN|" + param1 + "|" + param2 + "\n";
                break;
            case 3: // SELECT_LEVEL | userId | level
                std::cout << "Nhap User ID: "; std::getline(std::cin, param1);
                std::cout << "Nhap Level: "; std::getline(std::cin, param2);
                command = "SELECT_LEVEL|" + param1 + "|" + param2 + "\n";
                break;
            case 4: // GET_LESSONS | userId
                std::cout << "Nhap User ID: "; std::getline(std::cin, param1);
                command = "GET_LESSONS|" + param1 + "\n";
                break;
            case 5: // GET_LESSON | lessonId
                std::cout << "Nhap Lesson ID: "; std::getline(std::cin, param1);
                command = "GET_LESSON|" + param1 + "\n";
                break;
            case 6: // GET_TESTS | userId
                std::cout << "Nhap User ID: "; std::getline(std::cin, param1);
                command = "GET_TESTS|" + param1 + "\n";
                break;
            case 7: // GET_TEST | testId
                std::cout << "Nhap Test ID: "; std::getline(std::cin, param1);
                command = "GET_TEST|" + param1 + "\n";
                break;
            case 8: // GET_EXERCISE | exerciseId
                std::cout << "Nhap Exercise ID: "; std::getline(std::cin, param1);
                command = "GET_EXERCISE|" + param1 + "\n";
                break;
            case 9: // SUBMIT_EXERCISE | exerciseId | TEXT
                std::cout << "Nhap Exercise ID: "; std::getline(std::cin, param1);
                std::cout << "Nhap Noi dung bai tap (TEXT): "; std::getline(std::cin, param2);
                command = "SUBMIT_EXERCISE|" + param1 + "|" + param2 + "\n";
                break;
            case 10: // GET_STUDENT_EXERCISE | exerciseId
                std::cout << "Nhap Exercise ID: "; std::getline(std::cin, param1);
                command = "GET_STUDENT_EXERCISE|" + param1 + "\n";
                break;
            case 11: // SUBMIT_STUDENT_EXERCISE | exercise_studentId | score | comment
                std::cout << "Nhap Exercise Student ID: "; std::getline(std::cin, param1);
                std::cout << "Nhap Score: "; std::getline(std::cin, param2);
                std::cout << "Nhap Comment: "; std::getline(std::cin, param3);
                command = "SUBMIT_STUDENT_EXERCISE|" + param1 + "|" + param2 + "|" + param3 + "\n";
                break;
            case 12: // GET_EXERCISE_SCORE | exercideId
                std::cout << "Nhap Exercise ID: "; std::getline(std::cin, param1);
                command = "GET_EXERCISE_SCORE|" + param1 + "\n";
                break;
            case 13: // GET_CHAT | receivername
                std::cout << "Nhap Receiver Name: "; std::getline(std::cin, param1);
                command = "GET_CHAT|" + param1 + "\n";
                break;
            case 14: // SEND_CHAT | receivername | message
                std::cout << "Nhap Receiver Name: "; std::getline(std::cin, param1);
                std::cout << "Nhap Message: "; std::getline(std::cin, param2);
                command = "SEND_CHAT|" + param1 + "|" + param2 + "\n";
                break;
            case 0: // EXIT
                std::cout << "Thoat chuong trinh.\n";
                return;
            default:
                std::cout << "Lua chon khong hop le. Vui long chon lai.\n";
                continue;
        }

        // Gửi lệnh và nhận phản hồi
        sendCommand(clientSock, command);
    }
}

// ... (Phần main() giữ nguyên)
int main() {
    // ========== Khởi tạo Winsock ==========
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cout << "WSAStartup failed: " << WSAGetLastError() << "\n";
        return 1;
    }

    // ========== 1. Tạo Socket ==========
    SOCKET clientSock = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSock == INVALID_SOCKET) {
        std::cout << "Cannot create socket\n";
        WSACleanup();
        return 1;
    }

    // ========== 2. Thiết lập thông tin Server ==========
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP.c_str(), &serverAddr.sin_addr);

    // ========== 3. Kết nối tới Server ==========
    std::cout << "Connecting to " << SERVER_IP << ":" << SERVER_PORT << "...\n";
    if (connect(clientSock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cout << "Connection failed: " << WSAGetLastError() << "\n";
        closesocket(clientSock);
        WSACleanup();
        return 1;
    }
    std::cout << "Connected successfully!\n";

    // ========== 4. Chạy menu tương tác ==========
    interactiveMenu(clientSock);

    // ========== 5. Đóng kết nối ==========
    std::cout << "\nClosing socket...\n";
    closesocket(clientSock);
    WSACleanup();

    return 0;
}