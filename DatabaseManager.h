#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <mysql.h>
#include <string>
#include <vector>
#include <map>
#include <iostream>

class DatabaseManager {
private:
    MYSQL* conn;
    std::string host;
    std::string user;
    std::string password;
    std::string database;
    int port;

public:
    DatabaseManager(const std::string& h = "localhost",
                   const std::string& u = "root",
                   const std::string& p = "",
                   const std::string& db = "english_learning_system",
                   int pt = 3306);

    ~DatabaseManager();

    bool connect();
    void disconnect();
    bool isConnected();

    // Execute query and return result
    MYSQL_RES* executeQuery(const std::string& query);
    bool executeUpdate(const std::string& query);

    // Helper functions
    std::string escapeString(const std::string& str);

    // ============= USER MANAGEMENT =============
    bool registerUser(const std::string& username, const std::string& password,
                     const std::string& email, const std::string& fullName);

    std::map<std::string, std::string> loginUser(const std::string& username,
                                                  const std::string& password);

    bool updateUserLevel(int userId, const std::string& level);

    // ============= LESSON MANAGEMENT =============
    std::string getLessonsByLevel(const std::string& level, const std::string& topicId = "");

    std::string getLessonDetail(int lessonId);

    // ============= TEST MANAGEMENT =============
    std::string getTestsByLesson(int lessonId);

    std::string getTestDetail(int testId);

    bool submitTestResult(int userId, int testId, double score,
                         int totalQuestions, int correctAnswers);

    bool submitTestAnswer(int resultId, int questionId,
                         const std::string& userAnswer, bool isCorrect);

    // ============= EXERCISE MANAGEMENT =============
    std::string getExercisesByLesson(int lessonId);

    std::string getExerciseDetail(int exerciseId);

    int submitExercise(int userId, int exerciseId,
                      const std::string& content, const std::string& audioPath = "");

    bool gradeExercise(int submissionId, double score,
                      const std::string& comment, int teacherId);

    std::string getStudentExercises(int exerciseId);

    std::string getExerciseScore(int submissionId);

    // ============= GAME MANAGEMENT =============
    std::string getGamesByLevel(const std::string& level, const std::string& gameType = "");

    std::string getGameDetail(int gameId);

    bool submitGameScore(int userId, int gameId, int score, int timeTaken);

    bool addWordMatchGame(int lessonId, const std::string& title,
                         const std::string& level, int createdBy);

    bool addSentenceMatchGame(int lessonId, const std::string& title,
                             const std::string& level, int createdBy);

    bool addPictureMatchGame(int lessonId, const std::string& title,
                            const std::string& level, int createdBy);

    // ============= CHAT MANAGEMENT =============
    int createChatRoom(const std::string& roomName, const std::string& roomType);

    bool addChatMember(int roomId, int userId);

    bool sendMessage(int roomId, int senderId, const std::string& message,
                    const std::string& messageType = "text");

    std::string getChatMessages(int roomId, int limit = 50);

    std::string getUserChatRooms(int userId);

    // ============= VOICE CALL MANAGEMENT =============
    int startVoiceCall(int callerId, int receiverId,
                      const std::string& callType = "voice");

    bool endVoiceCall(int callId, int duration, const std::string& status);

    // ============= LEARNING PROGRESS =============
    bool updateLearningProgress(int userId, int lessonId, double percentage);

    std::string getUserProgress(int userId);

    // ============= ADMIN FUNCTIONS =============
    bool addLesson(int topicId, const std::string& title, const std::string& level,
                  const std::string& videoUrl, const std::string& audioUrl,
                  const std::string& readingText, const std::string& vocab,
                  const std::string& grammar);

    bool addTest(int lessonId, const std::string& title, const std::string& type,
                int duration, double passingScore);

    bool addTestQuestion(int testId, const std::string& questionType,
                        const std::string& questionText, const std::string& correctAnswer,
                        const std::string& optA = "", const std::string& optB = "",
                        const std::string& optC = "", const std::string& optD = "");

    // ============= LOGGING =============
    bool logServerMessage(const std::string& logType, int userId,
                         const std::string& ipAddress, const std::string& command,
                         int responseCode, const std::string& responseMsg);

    // ============= HELPER FUNCTIONS =============
    std::string rowToJson(MYSQL_ROW row, MYSQL_FIELD* fields, int numFields);
    std::string resultToJsonArray(MYSQL_RES* result);
};

#endif // DATABASE_MANAGER_H
