#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "DatabaseManager.h"
#include "CommandHandler.h"
#include "Logger.h"
#include "ConfigReader.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "libmysql.lib")

// Global objects
DatabaseManager* db = nullptr;
CommandHandler* cmdHandler = nullptr;
Logger* logger = nullptr;

// Get client IP address
std::string getClientIP(sockaddr_in& clientAddr) {
    char ipStr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(clientAddr.sin_addr), ipStr, INET_ADDRSTRLEN);
    return std::string(ipStr);
}

// Handle single client
void handleClient(SOCKET clientSock, sockaddr_in clientAddr) {
    std::string clientIP = getClientIP(clientAddr);
    logger->logConnection(clientIP, true);

    std::string buffer;
    char buf[4096];

    while (true) {
        int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;

        buf[n] = '\0';
        buffer += buf;

        // Process each line ending with \n
        size_t pos;
        while ((pos = buffer.find('\n')) != std::string::npos) {
            std::string line = buffer.substr(0, pos + 1);
            buffer.erase(0, pos + 1);

            if (line.empty() || line == "\r\n" || line == "\n") continue;

            // Log request
            logger->logRequest(clientIP, line);

            // Handle command
            std::string response = cmdHandler->handleCommand(line, clientSock, clientIP);

            // Log response
            logger->logResponse(clientIP, response);

            // Send response
            send(clientSock, response.c_str(), (int)response.size(), 0);
        }
    }

    // Clean up session on disconnect
    cmdHandler->clearSession(clientSock);
    logger->logConnection(clientIP, false);
    closesocket(clientSock);
}

int main(int argc, char* argv[]) {
    // Load configuration from config.ini
    ConfigReader config;
    bool configLoaded = config.load("config.ini");

    // Configuration with defaults from config.ini or hardcoded
    std::string dbHost = config.get("Database", "host", "localhost");
    std::string dbUser = config.get("Database", "user", "root");
    std::string dbPass = config.get("Database", "password", "");
    std::string dbName = config.get("Database", "database", "english_learning_system");
    int dbPort = config.getInt("Database", "port", 3306);
    int serverPort = config.getInt("Server", "port", 5000);

    if (configLoaded) {
        std::cout << "Configuration loaded from config.ini" << std::endl;
    } else {
        std::cout << "Warning: config.ini not found, using defaults" << std::endl;
    }

    // Parse command line arguments (override config file)
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--db-host" && i + 1 < argc) {
            dbHost = argv[++i];
        } else if (arg == "--db-user" && i + 1 < argc) {
            dbUser = argv[++i];
        } else if (arg == "--db-pass" && i + 1 < argc) {
            dbPass = argv[++i];
        } else if (arg == "--db-name" && i + 1 < argc) {
            dbName = argv[++i];
        } else if (arg == "--db-port" && i + 1 < argc) {
            dbPort = std::stoi(argv[++i]);
        } else if (arg == "--port" && i + 1 < argc) {
            serverPort = std::stoi(argv[++i]);
        } else if (arg == "--help") {
            std::cout << "Usage: " << argv[0] << " [options]\n"
                      << "Options:\n"
                      << "  --db-host HOST     Database host (default: localhost)\n"
                      << "  --db-user USER     Database user (default: root)\n"
                      << "  --db-pass PASS     Database password (default: empty)\n"
                      << "  --db-name NAME     Database name (default: english_learning_system)\n"
                      << "  --db-port PORT     Database port (default: 3306)\n"
                      << "  --port PORT        Server port (default: 5000)\n"
                      << "  --help             Show this help\n";
            return 0;
        }
    }

    // Initialize logger
    logger = new Logger("server.log", true);
    logger->log("========================================", "INFO");
    logger->log("English Learning Server Starting...", "INFO");
    logger->log("========================================", "INFO");

    // Initialize database
    logger->log("Connecting to database...", "INFO");
    db = new DatabaseManager(dbHost, dbUser, dbPass, dbName, dbPort);

    if (!db->connect()) {
        logger->logError("Failed to connect to database");
        std::cerr << "Failed to connect to database. Check your configuration." << std::endl;
        delete db;
        delete logger;
        return 1;
    }

    logger->log("Database connected successfully", "INFO");

    // Initialize command handler
    cmdHandler = new CommandHandler(db);
    logger->log("Command handler initialized", "INFO");

    // Initialize Winsock
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        logger->logError("WSAStartup failed");
        std::cerr << "WSAStartup failed\n";
        delete cmdHandler;
        delete db;
        delete logger;
        return 1;
    }

    logger->log("Winsock initialized", "INFO");

    // Create socket
    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSock == INVALID_SOCKET) {
        logger->logError("Cannot create socket");
        std::cerr << "Cannot create socket\n";
        WSACleanup();
        delete cmdHandler;
        delete db;
        delete logger;
        return 1;
    }

    // Set socket options
    int opt = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    // Bind socket
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(serverPort);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        logger->logError("Bind error");
        std::cerr << "Bind error\n";
        closesocket(listenSock);
        WSACleanup();
        delete cmdHandler;
        delete db;
        delete logger;
        return 1;
    }

    // Listen
    if (listen(listenSock, 10) == SOCKET_ERROR) {
        logger->logError("Listen error");
        std::cerr << "Listen error\n";
        closesocket(listenSock);
        WSACleanup();
        delete cmdHandler;
        delete db;
        delete logger;
        return 1;
    }

    std::stringstream startMsg;
    startMsg << "Server listening on port " << serverPort;
    logger->log(startMsg.str(), "INFO");
    std::cout << "\n========================================\n";
    std::cout << "Server is running on port " << serverPort << "\n";
    std::cout << "Database: " << dbName << "@" << dbHost << ":" << dbPort << "\n";
    std::cout << "Press Ctrl+C to stop...\n";
    std::cout << "========================================\n\n";

    // Main server loop
    while (true) {
        sockaddr_in clientAddr;
        int len = sizeof(clientAddr);
        SOCKET clientSock = accept(listenSock, (sockaddr*)&clientAddr, &len);

        if (clientSock == INVALID_SOCKET) {
            logger->logError("Accept error");
            continue;
        }

        // Handle client (sequential, not multi-threaded)
        // For production, use threads or async I/O
        handleClient(clientSock, clientAddr);
    }

    // Cleanup
    closesocket(listenSock);
    WSACleanup();
    delete cmdHandler;
    delete db;
    delete logger;

    return 0;
}
