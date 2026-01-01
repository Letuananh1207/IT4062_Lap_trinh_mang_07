#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

const std::string SERVER_IP = "127.0.0.1";
const int SERVER_PORT = 5000;

void sendCommand(SOCKET sock, const std::string& command) {
    if (send(sock, command.c_str(), (int)command.size(), 0) == SOCKET_ERROR) {
        std::cout << "Lỗi: Không thể gửi dữ liệu tới Server.\n";
        return;
    }

    char buf[8192];
    std::string response = "";
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            std::cout << "\n[THÔNG BÁO]: Mất kết nối với Server.\n";
            exit(0); 
        }
        buf[n] = '\0';
        response += buf;
        
        if (response.find('\n') != std::string::npos) {
            break;
        }
    }
    std::cout << "\n[SERVER RESPONSE]: " << response;
}

void interactiveMenu(SOCKET clientSock) {
    int choice;
    std::string p1, p2, p3, p4, p5, p6, p7; // Thêm p5, p6, p7 vào đây

    while (true) {
std::cout << "\n============= HỆ THỐNG HỌC TIẾNG ANH ============\n";
        std::cout << "1. ĐĂNG KÝ (Email|User|Pass|Level)\n";
        std::cout << "2. ĐĂNG NHẬP (Email|Pass)\n";
        std::cout << "3. XEM BÀI HỌC (Lồng SubLessons & Tests)\n";
        std::cout << "4. CHI TIẾT BÀI HỌC NHỎ (SubLessonId)\n";
        std::cout << "5. LÀM BÀI TRẮC NGHIỆM (TestId)\n";
        std::cout << "6. DANH SÁCH BÀI TẬP TỰ LUẬN (UserId)\n";
        std::cout << "7. CHI TIẾT ĐỀ BÀI TỰ LUẬN (ExerciseId)\n";
        std::cout << "----------------- DÀNH CHO GIÁO VIÊN -----------\n";
        std::cout << "8.  XEM DANH SÁCH BÀI TẬP CHỜ CHẤM ĐIỂM\n";
        std::cout << "9.  CHẤM ĐIỂM BÀI TẬP (StudentId|ExerciseId|Mark)\n";
        std::cout << "----------------------------------------------\n";
        std::cout << "10. NỘP TIẾN ĐỘ BÀI HỌC (UserId|SubLessonId)\n";
        std::cout << "11. NỘP TIẾN ĐỘ TRẮC NGHIỆM (UserId|TestContentId)\n";
        std::cout << "12. NỘP BÀI TẬP TỰ LUẬN (UserId|ExerciseId|Content)\n";
        std::cout << "----------------------------------------------\n";
        std::cout << "13. GỬI TIN NHẮN HỖ TRỢ (UserId|Nội dung)\n";
        std::cout << "14. XEM LỊCH SỬ CHAT\n";
        std::cout << "----------------- TRÒ CHƠI -------------------\n";
        std::cout << "15. GAME: Ghép từ vựng (Lấy dữ liệu)\n";
        std::cout << "16. GAME: Đua xe ngữ pháp (Lấy dữ liệu)\n";
        std::cout << "17. GAME: Sắp xếp chữ (Lấy dữ liệu)\n";
        std::cout << "18. GAME: Câu đố thành ngữ (Lấy dữ liệu)\n";
        std::cout << "----------------- QUẢN TRỊ GAME --------------\n";
        std::cout << "19. [ADMIN] THÊM VOCAB MATCH (Word|Def)\n";
        std::cout << "20. [ADMIN] THÊM GRAMMAR RACE (Text|O1|O2|O3|Ans)\n";
        std::cout << "21. [ADMIN] THÊM WORD SCRAMBLE (Word|Hint)\n";
        std::cout << "22. [ADMIN] THÊM IDIOM QUIZ (Idiom|Context|O1|O2|O3|O4|Ans)\n";
        std::cout << "0.  THOÁT\n";
        std::cout << "----------------------------------------------\n";
        std::cout << "Nhập lựa chọn: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }
        std::cin.ignore(1000, '\n');

        switch (choice) {
            case 1:
                std::cout << "Email: "; std::getline(std::cin, p1);
                std::cout << "User: "; std::getline(std::cin, p2);
                std::cout << "Pass: "; std::getline(std::cin, p3);
                std::cout << "Level (So cap/Trung cap/Cao cap): "; std::getline(std::cin, p4);
                // Gửi REGISTER|email|user|pass|level (Server tự gán role 'student')
                sendCommand(clientSock, "REGISTER|" + p1 + "|" + p2 + "|" + p3 + "|" + p4 + "\n");
                break;
            case 2:
                std::cout << "Email: "; std::getline(std::cin, p1);
                std::cout << "Pass: "; std::getline(std::cin, p2);
                sendCommand(clientSock, "LOGIN|" + p1 + "|" + p2 + "\n");
                break;
            case 3:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                sendCommand(clientSock, "GET_LESSONS|" + p1 + "\n");
                break;
            case 4:
                std::cout << "SubLesson ID: "; std::getline(std::cin, p1);
                sendCommand(clientSock, "GET_SUBLESSON|" + p1 + "\n");
                break;
            case 5:
                std::cout << "Test ID: "; std::getline(std::cin, p1);
                sendCommand(clientSock, "GET_QUESTIONS|" + p1 + "\n");
                break;
            case 6:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                sendCommand(clientSock, "GET_EXERCISES|" + p1 + "\n");
                break;
            case 7:
                std::cout << "Exercise ID: "; std::getline(std::cin, p1);
                sendCommand(clientSock, "GET_EXERCISE_DETAIL|" + p1 + "\n");
                break;
            case 8:
                sendCommand(clientSock, "GET_ALL_SUBMISSIONS\n");
                break;
            case 9:
                std::cout << "Student ID: "; std::getline(std::cin, p1);
                std::cout << "Exercise ID: "; std::getline(std::cin, p2);
                std::cout << "Điểm số (Mark): "; std::getline(std::cin, p3);
                sendCommand(clientSock, "GRADE_EXERCISE|" + p1 + "|" + p2 + "|" + p3 + "\n");
                break;
            case 10:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                std::cout << "SubLesson ID đã hoàn thành: "; std::getline(std::cin, p2);
                sendCommand(clientSock, "SUBMIT_SUBLESSON|" + p1 + "|" + p2 + "\n");
                break;
            case 11:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                std::cout << "TestContent ID (Câu hỏi): "; std::getline(std::cin, p2);
                sendCommand(clientSock, "SUBMIT_TEST|" + p1 + "|" + p2 + "\n");
                break;
            case 12:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                std::cout << "Exercise ID: "; std::getline(std::cin, p2);
                std::cout << "Nội dung bài làm: "; std::getline(std::cin, p3);
                sendCommand(clientSock, "SUBMIT_EXERCISE|" + p1 + "|" + p2 + "|" + p3 + "\n");
                break;
            case 13:
                std::cout << "User ID: "; std::getline(std::cin, p1);
                std::cout << "Nội dung chat: "; std::getline(std::cin, p2);
                sendCommand(clientSock, "SEND_CHAT|" + p1 + "|" + p2 + "\n");
                break;
            case 14:
                sendCommand(clientSock, "GET_CHAT\n");
                break;
            case 15:
                sendCommand(clientSock, "GET_VOCAB_MATCH\n");
                break;
            case 16:
                sendCommand(clientSock, "GET_GRAMMAR_RACE\n");
                break;
            case 17:
                sendCommand(clientSock, "GET_WORD_SCRAMBLE\n");
                break;
            case 18:
                sendCommand(clientSock, "GET_IDIOM_QUIZ\n");
                break;
            case 19: // ADD VOCAB
                std::cout << "Từ vựng: "; std::getline(std::cin, p1);
                std::cout << "Định nghĩa: "; std::getline(std::cin, p2);
                sendCommand(clientSock, "ADD_VOCAB|" + p1 + "|" + p2 + "\n");
                break;

            case 20: // ADD GRAMMAR
                std::cout << "Câu hỏi: "; std::getline(std::cin, p1);
                std::cout << "Opt 1: "; std::getline(std::cin, p2);
                std::cout << "Opt 2: "; std::getline(std::cin, p3);
                std::cout << "Opt 3: "; std::getline(std::cin, p4);
                std::cout << "Đáp án đúng: "; std::getline(std::cin, p5);
                sendCommand(clientSock, "ADD_GRAMMAR|" + p1 + "|" + p2 + "|" + p3 + "|" + p4 + "|" + p5 + "\n");
                break;

            case 21: // ADD SCRAMBLE
                std::cout << "Từ gốc: "; std::getline(std::cin, p1);
                std::cout << "Gợi ý: "; std::getline(std::cin, p2);
                sendCommand(clientSock, "ADD_SCRAMBLE|" + p1 + "|" + p2 + "\n");
                break;

            case 22: // ADD IDIOM
                std::cout << "Thành ngữ: "; std::getline(std::cin, p1);
                std::cout << "Ngữ cảnh: "; std::getline(std::cin, p2);
                std::cout << "Opt 1: "; std::getline(std::cin, p3);
                std::cout << "Opt 2: "; std::getline(std::cin, p4);
                std::cout << "Opt 3: "; std::getline(std::cin, p5);
                std::cout << "Opt 4: "; std::getline(std::cin, p6);
                std::cout << "Đáp án đúng: "; std::getline(std::cin, p7);
                sendCommand(clientSock, "ADD_IDIOM|" + p1 + "|" + p2 + "|" + p3 + "|" + p4 + "|" + p5 + "|" + p6 + "|" + p7 + "\n");
                break;
            case 0:
                return;
            default:
                std::cout << "Lựa chọn không hợp lệ.\n";
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP.c_str(), &addr.sin_addr);

    std::cout << "Đang kết nối tới server " << SERVER_IP << "...\n";
    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cout << "Kết nối thất bại!\n";
        WSACleanup();
        return 1;
    }
    std::cout << "Kết nối thành công!\n";

    interactiveMenu(sock);

    closesocket(sock);
    WSACleanup();
    return 0;
}