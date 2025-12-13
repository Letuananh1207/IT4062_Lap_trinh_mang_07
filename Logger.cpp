#include "Logger.h"

Logger::Logger(const std::string& filePath, bool console)
    : logFilePath(filePath), consoleOutput(console) {

    logFile.open(logFilePath, std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file: " << logFilePath << std::endl;
    } else {
        log("Logger initialized", "INFO");
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        log("Logger shutting down", "INFO");
        logFile.close();
    }
}

std::string Logger::getCurrentTime() {
    time_t now = time(0);
    char buffer[80];
    struct tm timeinfo;

    #ifdef _WIN32
    localtime_s(&timeinfo, &now);
    #else
    localtime_r(&now, &timeinfo);
    #endif

    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return std::string(buffer);
}

void Logger::log(const std::string& message, const std::string& level) {
    std::lock_guard<std::mutex> lock(logMutex);

    std::stringstream logEntry;
    logEntry << "[" << getCurrentTime() << "] "
             << "[" << level << "] "
             << message;

    if (logFile.is_open()) {
        logFile << logEntry.str() << std::endl;
        logFile.flush();
    }

    if (consoleOutput) {
        std::cout << logEntry.str() << std::endl;
    }
}

void Logger::logRequest(const std::string& clientIP, const std::string& command) {
    std::stringstream msg;
    msg << "REQUEST from " << clientIP << ": " << command;
    log(msg.str(), "REQUEST");
}

void Logger::logResponse(const std::string& clientIP, const std::string& response) {
    std::stringstream msg;

    // Extract just the code and message, not full data
    std::string shortResponse = response;
    if (shortResponse.length() > 200) {
        shortResponse = shortResponse.substr(0, 200) + "...";
    }

    msg << "RESPONSE to " << clientIP << ": " << shortResponse;
    log(msg.str(), "RESPONSE");
}

void Logger::logError(const std::string& error) {
    log(error, "ERROR");
}

void Logger::logConnection(const std::string& clientIP, bool connected) {
    std::stringstream msg;
    if (connected) {
        msg << "Client connected from " << clientIP;
        log(msg.str(), "CONNECT");
    } else {
        msg << "Client disconnected from " << clientIP;
        log(msg.str(), "DISCONNECT");
    }
}
