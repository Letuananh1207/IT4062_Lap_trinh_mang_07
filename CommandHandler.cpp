#include "CommandHandler.h"
#include <iostream>

CommandHandler::CommandHandler(DatabaseManager* database) : db(database) {
}

CommandHandler::~CommandHandler() {
}

std::string CommandHandler::makeJsonResponse(int code, const std::string& msg, const std::string& data) {
    std::stringstream ss;
    ss << "{\"code\":" << code
       << ",\"message\":\"" << msg
       << "\",\"data\":" << data
       << "}\n";
    return ss.str();
}

std::vector<std::string> CommandHandler::split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) {
        out.push_back(item);
    }
    return out;
}

std::string CommandHandler::handleCommand(const std::string& commandRaw, int clientSocket, const std::string& ipAddress) {
    // Remove \r\n
    std::string command = commandRaw;
    while (!command.empty() && (command.back() == '\n' || command.back() == '\r')) {
        command.pop_back();
    }

    std::vector<std::string> parts = split(command, '|');
    if (parts.empty()) {
        return makeJsonResponse(400, "Empty command");
    }

    std::string cmd = parts[0];
    std::string response;

    // Commands that don't require login
    if (cmd == "REGISTER") {
        response = handleRegister(parts);
    }
    else if (cmd == "LOGIN") {
        response = handleLogin(parts, clientSocket);
    }
    // Commands that require login
    else if (!isLoggedIn(clientSocket)) {
        response = makeJsonResponse(401, "Not logged in");
    }
    else if (cmd == "SELECT_LEVEL") {
        response = handleSelectLevel(parts, clientSocket);
    }
    else if (cmd == "GET_LESSONS") {
        response = handleGetLessons(parts, clientSocket);
    }
    else if (cmd == "GET_LESSON") {
        response = handleGetLesson(parts, clientSocket);
    }
    else if (cmd == "GET_TESTS") {
        response = handleGetTests(parts, clientSocket);
    }
    else if (cmd == "GET_TEST") {
        response = handleGetTest(parts, clientSocket);
    }
    else if (cmd == "SUBMIT_TEST") {
        response = handleSubmitTest(parts, clientSocket);
    }
    else if (cmd == "GET_EXERCISES") {
        response = handleGetExercises(parts, clientSocket);
    }
    else if (cmd == "GET_EXERCISE") {
        response = handleGetExercise(parts, clientSocket);
    }
    else if (cmd == "SUBMIT_EXERCISE") {
        response = handleSubmitExercise(parts, clientSocket);
    }
    else if (cmd == "GET_STUDENT_EXERCISES") {
        response = handleGetStudentExercises(parts, clientSocket);
    }
    else if (cmd == "GRADE_EXERCISE") {
        response = handleGradeExercise(parts, clientSocket);
    }
    else if (cmd == "GET_EXERCISE_SCORE") {
        response = handleGetExerciseScore(parts, clientSocket);
    }
    else if (cmd == "GET_GAMES") {
        response = handleGetGames(parts, clientSocket);
    }
    else if (cmd == "GET_GAME") {
        response = handleGetGame(parts, clientSocket);
    }
    else if (cmd == "SUBMIT_GAME_SCORE") {
        response = handleSubmitGameScore(parts, clientSocket);
    }
    else if (cmd == "GET_CHAT_ROOMS") {
        response = handleGetChatRooms(parts, clientSocket);
    }
    else if (cmd == "GET_CHAT") {
        response = handleGetChat(parts, clientSocket);
    }
    else if (cmd == "SEND_CHAT") {
        response = handleSendChat(parts, clientSocket);
    }
    else if (cmd == "START_CALL") {
        response = handleStartCall(parts, clientSocket);
    }
    else if (cmd == "END_CALL") {
        response = handleEndCall(parts, clientSocket);
    }
    else if (cmd == "GET_PROGRESS") {
        response = handleGetProgress(parts, clientSocket);
    }
    else if (cmd == "UPDATE_PROGRESS") {
        response = handleUpdateProgress(parts, clientSocket);
    }
    else if (cmd == "ADD_GAME") {
        response = handleAddGame(parts, clientSocket);
    }
    else if (cmd == "ADD_LESSON") {
        response = handleAddLesson(parts, clientSocket);
    }
    else {
        response = makeJsonResponse(400, "Unknown command: " + cmd);
    }

    // Log to database
    if (isLoggedIn(clientSocket)) {
        auto session = getSession(clientSocket);
        db->logServerMessage("request", std::stoi(session["userId"]), ipAddress, cmd, 200, "OK");
    }

    return response;
}

bool CommandHandler::isLoggedIn(int clientSocket) {
    return sessionData.find(clientSocket) != sessionData.end();
}

std::map<std::string, std::string> CommandHandler::getSession(int clientSocket) {
    if (sessionData.find(clientSocket) != sessionData.end()) {
        return sessionData[clientSocket];
    }
    return std::map<std::string, std::string>();
}

void CommandHandler::clearSession(int clientSocket) {
    sessionData.erase(clientSocket);
}

// ============= COMMAND IMPLEMENTATIONS =============

// REGISTER|username|password|email|fullname
std::string CommandHandler::handleRegister(const std::vector<std::string>& params) {
    if (params.size() < 5) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    if (db->registerUser(params[1], params[2], params[3], params[4])) {
        return makeJsonResponse(201, "Registration successful");
    }
    return makeJsonResponse(500, "Registration failed");
}

// LOGIN|username|password
std::string CommandHandler::handleLogin(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 3) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto userData = db->loginUser(params[1], params[2]);
    if (!userData.empty()) {
        sessionData[clientSocket] = userData;

        std::stringstream data;
        data << "{\"userId\":\"" << userData["userId"] << "\","
             << "\"username\":\"" << userData["username"] << "\","
             << "\"fullName\":\"" << userData["fullName"] << "\","
             << "\"role\":\"" << userData["role"] << "\","
             << "\"level\":\"" << userData["level"] << "\"}";

        return makeJsonResponse(200, "Login successful", data.str());
    }
    return makeJsonResponse(401, "Invalid credentials");
}

// SELECT_LEVEL|level
std::string CommandHandler::handleSelectLevel(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);

    if (db->updateUserLevel(userId, params[1])) {
        session["level"] = params[1];
        sessionData[clientSocket] = session;
        return makeJsonResponse(200, "Level updated successfully");
    }
    return makeJsonResponse(500, "Failed to update level");
}

// GET_LESSONS|level|topicId (topicId optional)
std::string CommandHandler::handleGetLessons(const std::vector<std::string>& params, int clientSocket) {
    std::string level;
    std::string topicId = "";

    if (params.size() < 2) {
        // Use user's current level
        auto session = getSession(clientSocket);
        level = session["level"];
    } else {
        level = params[1];
        if (params.size() >= 3) {
            topicId = params[2];
        }
    }

    std::string lessons = db->getLessonsByLevel(level, topicId);
    return makeJsonResponse(200, "Success", lessons);
}

// GET_LESSON|lessonId
std::string CommandHandler::handleGetLesson(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string lessonDetail = db->getLessonDetail(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", lessonDetail);
}

// GET_TESTS|lessonId
std::string CommandHandler::handleGetTests(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string tests = db->getTestsByLesson(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", tests);
}

// GET_TEST|testId
std::string CommandHandler::handleGetTest(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string testDetail = db->getTestDetail(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", testDetail);
}

// SUBMIT_TEST|testId|score|totalQuestions|correctAnswers
std::string CommandHandler::handleSubmitTest(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 5) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);
    int testId = std::stoi(params[1]);
    double score = std::stod(params[2]);
    int totalQuestions = std::stoi(params[3]);
    int correctAnswers = std::stoi(params[4]);

    if (db->submitTestResult(userId, testId, score, totalQuestions, correctAnswers)) {
        return makeJsonResponse(200, "Test submitted successfully");
    }
    return makeJsonResponse(500, "Failed to submit test");
}

// GET_EXERCISES|lessonId
std::string CommandHandler::handleGetExercises(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string exercises = db->getExercisesByLesson(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", exercises);
}

// GET_EXERCISE|exerciseId
std::string CommandHandler::handleGetExercise(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string exerciseDetail = db->getExerciseDetail(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", exerciseDetail);
}

// SUBMIT_EXERCISE|exerciseId|content|audioPath (audioPath optional)
std::string CommandHandler::handleSubmitExercise(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 3) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);
    int exerciseId = std::stoi(params[1]);
    std::string content = params[2];
    std::string audioPath = params.size() >= 4 ? params[3] : "";

    int submissionId = db->submitExercise(userId, exerciseId, content, audioPath);
    if (submissionId > 0) {
        std::stringstream data;
        data << "{\"submissionId\":\"" << submissionId << "\"}";
        return makeJsonResponse(200, "Exercise submitted successfully", data.str());
    }
    return makeJsonResponse(500, "Failed to submit exercise");
}

// GET_STUDENT_EXERCISES|exerciseId
std::string CommandHandler::handleGetStudentExercises(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    // Check if user is teacher
    auto session = getSession(clientSocket);
    if (session["role"] != "teacher" && session["role"] != "admin") {
        return makeJsonResponse(403, "Unauthorized");
    }

    std::string exercises = db->getStudentExercises(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", exercises);
}

// GRADE_EXERCISE|submissionId|score|comment
std::string CommandHandler::handleGradeExercise(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 4) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    if (session["role"] != "teacher" && session["role"] != "admin") {
        return makeJsonResponse(403, "Unauthorized");
    }

    int submissionId = std::stoi(params[1]);
    double score = std::stod(params[2]);
    std::string comment = params[3];
    int teacherId = std::stoi(session["userId"]);

    if (db->gradeExercise(submissionId, score, comment, teacherId)) {
        return makeJsonResponse(200, "Exercise graded successfully");
    }
    return makeJsonResponse(500, "Failed to grade exercise");
}

// GET_EXERCISE_SCORE|submissionId
std::string CommandHandler::handleGetExerciseScore(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string scoreData = db->getExerciseScore(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", scoreData);
}

// GET_GAMES|level|gameType (both optional)
std::string CommandHandler::handleGetGames(const std::vector<std::string>& params, int clientSocket) {
    std::string level;
    std::string gameType = "";

    if (params.size() < 2) {
        auto session = getSession(clientSocket);
        level = session["level"];
    } else {
        level = params[1];
        if (params.size() >= 3) {
            gameType = params[2];
        }
    }

    std::string games = db->getGamesByLevel(level, gameType);
    return makeJsonResponse(200, "Success", games);
}

// GET_GAME|gameId
std::string CommandHandler::handleGetGame(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    std::string gameDetail = db->getGameDetail(std::stoi(params[1]));
    return makeJsonResponse(200, "Success", gameDetail);
}

// SUBMIT_GAME_SCORE|gameId|score|timeTaken
std::string CommandHandler::handleSubmitGameScore(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 4) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);
    int gameId = std::stoi(params[1]);
    int score = std::stoi(params[2]);
    int timeTaken = std::stoi(params[3]);

    if (db->submitGameScore(userId, gameId, score, timeTaken)) {
        return makeJsonResponse(200, "Score submitted successfully");
    }
    return makeJsonResponse(500, "Failed to submit score");
}

// GET_CHAT_ROOMS
std::string CommandHandler::handleGetChatRooms(const std::vector<std::string>& params, int clientSocket) {
    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);

    std::string rooms = db->getUserChatRooms(userId);
    return makeJsonResponse(200, "Success", rooms);
}

// GET_CHAT|roomId|limit (limit optional)
std::string CommandHandler::handleGetChat(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    int roomId = std::stoi(params[1]);
    int limit = params.size() >= 3 ? std::stoi(params[2]) : 50;

    std::string messages = db->getChatMessages(roomId, limit);
    return makeJsonResponse(200, "Success", messages);
}

// SEND_CHAT|roomId|message
std::string CommandHandler::handleSendChat(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 3) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int senderId = std::stoi(session["userId"]);
    int roomId = std::stoi(params[1]);
    std::string message = params[2];

    if (db->sendMessage(roomId, senderId, message)) {
        return makeJsonResponse(200, "Message sent successfully");
    }
    return makeJsonResponse(500, "Failed to send message");
}

// START_CALL|receiverId|callType (callType optional)
std::string CommandHandler::handleStartCall(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 2) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int callerId = std::stoi(session["userId"]);
    int receiverId = std::stoi(params[1]);
    std::string callType = params.size() >= 3 ? params[2] : "voice";

    int callId = db->startVoiceCall(callerId, receiverId, callType);
    if (callId > 0) {
        std::stringstream data;
        data << "{\"callId\":\"" << callId << "\"}";
        return makeJsonResponse(200, "Call started", data.str());
    }
    return makeJsonResponse(500, "Failed to start call");
}

// END_CALL|callId|duration|status
std::string CommandHandler::handleEndCall(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 4) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    int callId = std::stoi(params[1]);
    int duration = std::stoi(params[2]);
    std::string status = params[3];

    if (db->endVoiceCall(callId, duration, status)) {
        return makeJsonResponse(200, "Call ended successfully");
    }
    return makeJsonResponse(500, "Failed to end call");
}

// GET_PROGRESS
std::string CommandHandler::handleGetProgress(const std::vector<std::string>& params, int clientSocket) {
    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);

    std::string progress = db->getUserProgress(userId);
    return makeJsonResponse(200, "Success", progress);
}

// UPDATE_PROGRESS|lessonId|percentage
std::string CommandHandler::handleUpdateProgress(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 3) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    int userId = std::stoi(session["userId"]);
    int lessonId = std::stoi(params[1]);
    double percentage = std::stod(params[2]);

    if (db->updateLearningProgress(userId, lessonId, percentage)) {
        return makeJsonResponse(200, "Progress updated successfully");
    }
    return makeJsonResponse(500, "Failed to update progress");
}

// ADD_GAME|gameType|lessonId|title|level
std::string CommandHandler::handleAddGame(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 5) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    if (session["role"] != "admin") {
        return makeJsonResponse(403, "Unauthorized");
    }

    std::string gameType = params[1];
    int lessonId = std::stoi(params[2]);
    std::string title = params[3];
    std::string level = params[4];
    int createdBy = std::stoi(session["userId"]);

    bool success = false;
    if (gameType == "word_match") {
        success = db->addWordMatchGame(lessonId, title, level, createdBy);
    } else if (gameType == "sentence_match") {
        success = db->addSentenceMatchGame(lessonId, title, level, createdBy);
    } else if (gameType == "picture_match") {
        success = db->addPictureMatchGame(lessonId, title, level, createdBy);
    }

    if (success) {
        return makeJsonResponse(200, "Game added successfully");
    }
    return makeJsonResponse(500, "Failed to add game");
}

// ADD_LESSON|topicId|title|level|videoUrl|audioUrl|readingText|vocab|grammar
std::string CommandHandler::handleAddLesson(const std::vector<std::string>& params, int clientSocket) {
    if (params.size() < 9) {
        return makeJsonResponse(400, "Invalid parameters");
    }

    auto session = getSession(clientSocket);
    if (session["role"] != "admin" && session["role"] != "teacher") {
        return makeJsonResponse(403, "Unauthorized");
    }

    int topicId = std::stoi(params[1]);
    std::string title = params[2];
    std::string level = params[3];
    std::string videoUrl = params[4];
    std::string audioUrl = params[5];
    std::string readingText = params[6];
    std::string vocab = params[7];
    std::string grammar = params[8];

    if (db->addLesson(topicId, title, level, videoUrl, audioUrl, readingText, vocab, grammar)) {
        return makeJsonResponse(200, "Lesson added successfully");
    }
    return makeJsonResponse(500, "Failed to add lesson");
}
