#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

class SimpleTestClient {
private:
    SOCKET sock;
    string serverIP;
    int serverPort;
    bool connected;

public:
    SimpleTestClient(string ip = "127.0.0.1", int port = 5000)
        : serverIP(ip), serverPort(port), connected(false), sock(INVALID_SOCKET) {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
    }

    ~SimpleTestClient() {
        disconnect();
        WSACleanup();
    }

    bool connect() {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock == INVALID_SOCKET) {
            cout << "[ERROR] Cannot create socket\n";
            return false;
        }

        sockaddr_in server;
        server.sin_family = AF_INET;
        server.sin_port = htons(serverPort);
        inet_pton(AF_INET, serverIP.c_str(), &server.sin_addr);

        if (::connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
            cout << "[ERROR] Connection failed to " << serverIP << ":" << serverPort << "\n";
            closesocket(sock);
            sock = INVALID_SOCKET;
            return false;
        }

        connected = true;
        cout << "[SUCCESS] Connected to server " << serverIP << ":" << serverPort << "\n";
        return true;
    }

    void disconnect() {
        if (sock != INVALID_SOCKET) {
            closesocket(sock);
            sock = INVALID_SOCKET;
        }
        connected = false;
    }

    string sendCommand(const string& command) {
        if (!connected) {
            return "[ERROR] Not connected to server";
        }

        // Send command
        string cmd = command + "\n";
        if (send(sock, cmd.c_str(), (int)cmd.size(), 0) < 0) {
            return "[ERROR] Send failed";
        }

        cout << "[SENT] " << command << "\n";

        // Receive response
        char buffer[4096];
        int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (n <= 0) {
            return "[ERROR] Receive failed";
        }

        buffer[n] = '\0';
        return string(buffer);
    }

    bool isConnected() const {
        return connected;
    }
};

void printMenu() {
    cout << "\n========================================\n";
    cout << "   BACKEND TEST CLIENT\n";
    cout << "========================================\n";
    cout << "1. Test REGISTER (create new user)\n";
    cout << "2. Test LOGIN\n";
    cout << "3. Test SELECT_LEVEL\n";
    cout << "4. Test GET_LESSONS\n";
    cout << "5. Test GET_TESTS\n";
    cout << "6. Test GET_EXERCISES\n";
    cout << "7. Test GET_GAMES\n";
    cout << "8. Test GET_CHAT_ROOMS\n";
    cout << "9. Test GET_PROGRESS\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
    cout << "Choose: ";
}

int main() {
    cout << "========================================\n";
    cout << "   ENGLISH LEARNING BACKEND TESTER\n";
    cout << "========================================\n\n";

    SimpleTestClient client;

    cout << "Connecting to server...\n";
    if (!client.connect()) {
        cout << "\n[FAILED] Cannot connect to server!\n";
        cout << "Make sure server_backend.exe is running.\n";
        cout << "\nPress Enter to exit...";
        cin.get();
        return 1;
    }

    cout << "\n[SUCCESS] Server is running!\n";

    string response;
    int choice;
    string username, password, fullname, email;

    while (true) {
        printMenu();
        cin >> choice;
        cin.ignore();

        if (choice == 0) {
            cout << "\nExiting...\n";
            break;
        }

        switch (choice) {
            case 1: // REGISTER
                cout << "\n--- TEST REGISTER ---\n";
                cout << "Username: ";
                getline(cin, username);
                cout << "Password: ";
                getline(cin, password);
                cout << "Full name: ";
                getline(cin, fullname);
                cout << "Email: ";
                getline(cin, email);

                response = client.sendCommand("REGISTER|" + username + "|" + password + "|" + fullname + "|" + email);
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 2: // LOGIN
                cout << "\n--- TEST LOGIN ---\n";
                cout << "Username: ";
                getline(cin, username);
                cout << "Password: ";
                getline(cin, password);

                response = client.sendCommand("LOGIN|" + username + "|" + password);
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 3: { // SELECT_LEVEL
                cout << "\n--- TEST SELECT_LEVEL ---\n";
                cout << "Level (1=Beginner, 2=Intermediate, 3=Advanced): ";
                string level;
                getline(cin, level);

                response = client.sendCommand("SELECT_LEVEL|" + level);
                cout << "[RESPONSE] " << response << "\n";
                break;
            }

            case 4: // GET_LESSONS
                cout << "\n--- TEST GET_LESSONS ---\n";
                response = client.sendCommand("GET_LESSONS");
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 5: // GET_TESTS
                cout << "\n--- TEST GET_TESTS ---\n";
                response = client.sendCommand("GET_TESTS");
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 6: // GET_EXERCISES
                cout << "\n--- TEST GET_EXERCISES ---\n";
                response = client.sendCommand("GET_EXERCISES");
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 7: // GET_GAMES
                cout << "\n--- TEST GET_GAMES ---\n";
                response = client.sendCommand("GET_GAMES");
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 8: // GET_CHAT_ROOMS
                cout << "\n--- TEST GET_CHAT_ROOMS ---\n";
                response = client.sendCommand("GET_CHAT_ROOMS");
                cout << "[RESPONSE] " << response << "\n";
                break;

            case 9: // GET_PROGRESS
                cout << "\n--- TEST GET_PROGRESS ---\n";
                response = client.sendCommand("GET_PROGRESS");
                cout << "[RESPONSE] " << response << "\n";
                break;

            default:
                cout << "\n[ERROR] Invalid choice!\n";
                break;
        }

        cout << "\nPress Enter to continue...";
        cin.get();
    }

    return 0;
}
