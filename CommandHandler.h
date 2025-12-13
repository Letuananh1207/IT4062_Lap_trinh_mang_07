#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "DatabaseManager.h"
#include <string>
#include <vector>
#include <map>
#include <sstream>

class CommandHandler {
private:
    DatabaseManager* db;
    std::map<int, std::map<std::string, std::string>> sessionData; // socket -> user data

    std::string makeJsonResponse(int code, const std::string& msg, const std::string& data = "{}");
    std::vector<std::string> split(const std::string& s, char delim = '|');

public:
    CommandHandler(DatabaseManager* database);
    ~CommandHandler();

    // Main handler
    std::string handleCommand(const std::string& command, int clientSocket, const std::string& ipAddress);

    // Session management
    bool isLoggedIn(int clientSocket);
    std::map<std::string, std::string> getSession(int clientSocket);
    void clearSession(int clientSocket);

private:
    // Command handlers
    std::string handleRegister(const std::vector<std::string>& params);
    std::string handleLogin(const std::vector<std::string>& params, int clientSocket);
    std::string handleSelectLevel(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetLessons(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetLesson(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetTests(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetTest(const std::vector<std::string>& params, int clientSocket);
    std::string handleSubmitTest(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetExercises(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetExercise(const std::vector<std::string>& params, int clientSocket);
    std::string handleSubmitExercise(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetStudentExercises(const std::vector<std::string>& params, int clientSocket);
    std::string handleGradeExercise(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetExerciseScore(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetGames(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetGame(const std::vector<std::string>& params, int clientSocket);
    std::string handleSubmitGameScore(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetChatRooms(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetChat(const std::vector<std::string>& params, int clientSocket);
    std::string handleSendChat(const std::vector<std::string>& params, int clientSocket);
    std::string handleStartCall(const std::vector<std::string>& params, int clientSocket);
    std::string handleEndCall(const std::vector<std::string>& params, int clientSocket);
    std::string handleGetProgress(const std::vector<std::string>& params, int clientSocket);
    std::string handleUpdateProgress(const std::vector<std::string>& params, int clientSocket);

    // Admin commands
    std::string handleAddGame(const std::vector<std::string>& params, int clientSocket);
    std::string handleAddLesson(const std::vector<std::string>& params, int clientSocket);
};

#endif // COMMAND_HANDLER_H
