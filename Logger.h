#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>
#include <mutex>

class Logger {
private:
    std::ofstream logFile;
    std::mutex logMutex;
    std::string logFilePath;
    bool consoleOutput;

    std::string getCurrentTime();

public:
    Logger(const std::string& filePath = "server.log", bool console = true);
    ~Logger();

    void log(const std::string& message, const std::string& level = "INFO");
    void logRequest(const std::string& clientIP, const std::string& command);
    void logResponse(const std::string& clientIP, const std::string& response);
    void logError(const std::string& error);
    void logConnection(const std::string& clientIP, bool connected);
};

#endif // LOGGER_H
