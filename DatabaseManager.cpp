#include "DatabaseManager.h"
#include <sstream>
#include <ctime>

DatabaseManager::DatabaseManager(const std::string& h, const std::string& u,
                                const std::string& p, const std::string& db, int pt)
    : host(h), user(u), password(p), database(db), port(pt), conn(nullptr) {
}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect() {
    conn = mysql_init(NULL);
    if (!conn) {
        std::cerr << "MySQL init failed" << std::endl;
        return false;
    }

    if (!mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(),
                           database.c_str(), port, NULL, 0)) {
        std::cerr << "MySQL connect failed: " << mysql_error(conn) << std::endl;
        return false;
    }

    // Set UTF-8 encoding
    mysql_set_character_set(conn, "utf8mb4");

    std::cout << "Connected to MySQL database: " << database << std::endl;
    return true;
}

void DatabaseManager::disconnect() {
    if (conn) {
        mysql_close(conn);
        conn = nullptr;
    }
}

bool DatabaseManager::isConnected() {
    return conn != nullptr && mysql_ping(conn) == 0;
}

MYSQL_RES* DatabaseManager::executeQuery(const std::string& query) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return nullptr;
    }

    if (mysql_query(conn, query.c_str())) {
        std::cerr << "Query failed: " << mysql_error(conn) << std::endl;
        return nullptr;
    }

    return mysql_store_result(conn);
}

bool DatabaseManager::executeUpdate(const std::string& query) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }

    if (mysql_query(conn, query.c_str())) {
        std::cerr << "Update failed: " << mysql_error(conn) << std::endl;
        return false;
    }

    return true;
}

std::string DatabaseManager::escapeString(const std::string& str) {
    if (!conn) return str;

    char* buffer = new char[str.length() * 2 + 1];
    mysql_real_escape_string(conn, buffer, str.c_str(), str.length());
    std::string result(buffer);
    delete[] buffer;
    return result;
}

// ============= USER MANAGEMENT =============

bool DatabaseManager::registerUser(const std::string& username, const std::string& password,
                                   const std::string& email, const std::string& fullName) {
    std::stringstream query;
    query << "INSERT INTO users (username, password_hash, email, full_name, role, english_level) VALUES ('"
          << escapeString(username) << "', '"
          << escapeString(password) << "', '"
          << escapeString(email) << "', '"
          << escapeString(fullName) << "', 'student', 'beginner')";

    return executeUpdate(query.str());
}

std::map<std::string, std::string> DatabaseManager::loginUser(const std::string& username,
                                                               const std::string& password) {
    std::map<std::string, std::string> result;

    std::stringstream query;
    query << "SELECT user_id, username, full_name, role, english_level FROM users WHERE username='"
          << escapeString(username) << "' AND password_hash='"
          << escapeString(password) << "' AND is_active=1";

    MYSQL_RES* res = executeQuery(query.str());
    if (!res) return result;

    MYSQL_ROW row = mysql_fetch_row(res);
    if (row) {
        result["userId"] = row[0];
        result["username"] = row[1];
        result["fullName"] = row[2] ? row[2] : "";
        result["role"] = row[3];
        result["level"] = row[4];

        // Update last login
        std::stringstream updateQuery;
        updateQuery << "UPDATE users SET last_login=NOW() WHERE user_id=" << row[0];
        executeUpdate(updateQuery.str());

        // Log login
        logServerMessage("request", std::stoi(row[0]), "127.0.0.1", "LOGIN", 200, "Login success");
    }

    mysql_free_result(res);
    return result;
}

bool DatabaseManager::updateUserLevel(int userId, const std::string& level) {
    std::stringstream query;
    query << "UPDATE users SET english_level='" << escapeString(level)
          << "' WHERE user_id=" << userId;
    return executeUpdate(query.str());
}

// ============= LESSON MANAGEMENT =============

std::string DatabaseManager::getLessonsByLevel(const std::string& level, const std::string& topicId) {
    std::stringstream query;
    query << "SELECT l.lesson_id, l.lesson_title, l.lesson_level, t.topic_name "
          << "FROM lessons l JOIN topics t ON l.topic_id = t.topic_id "
          << "WHERE l.is_active=1 AND l.lesson_level='" << escapeString(level) << "'";

    if (!topicId.empty()) {
        query << " AND l.topic_id=" << topicId;
    }

    query << " ORDER BY l.lesson_order";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getLessonDetail(int lessonId) {
    std::stringstream query;
    query << "SELECT lesson_id, lesson_title, video_url, audio_url, reading_text, "
          << "vocabulary_content, grammar_content FROM lessons WHERE lesson_id=" << lessonId;

    MYSQL_RES* res = executeQuery(query.str());
    if (!res) return "{}";

    MYSQL_ROW row = mysql_fetch_row(res);
    std::stringstream json;

    if (row) {
        json << "{\"lessonId\":\"" << (row[0] ? row[0] : "") << "\","
             << "\"title\":\"" << (row[1] ? row[1] : "") << "\","
             << "\"videoUrl\":\"" << (row[2] ? row[2] : "") << "\","
             << "\"audioUrl\":\"" << (row[3] ? row[3] : "") << "\","
             << "\"readingText\":\"" << (row[4] ? row[4] : "") << "\","
             << "\"vocabulary\":\"" << (row[5] ? row[5] : "") << "\","
             << "\"grammar\":\"" << (row[6] ? row[6] : "") << "\"}";
    } else {
        json << "{}";
    }

    mysql_free_result(res);
    return json.str();
}

// ============= TEST MANAGEMENT =============

std::string DatabaseManager::getTestsByLesson(int lessonId) {
    std::stringstream query;
    query << "SELECT test_id, test_title, test_type, duration_minutes FROM tests "
          << "WHERE lesson_id=" << lessonId << " AND is_active=1";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getTestDetail(int testId) {
    std::stringstream query;
    query << "SELECT question_id, question_type, question_text, option_a, option_b, "
          << "option_c, option_d, correct_answer FROM test_questions "
          << "WHERE test_id=" << testId << " ORDER BY question_order";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

bool DatabaseManager::submitTestResult(int userId, int testId, double score,
                                       int totalQuestions, int correctAnswers) {
    std::stringstream query;
    query << "INSERT INTO test_results (user_id, test_id, score, total_questions, "
          << "correct_answers, end_time, status) VALUES ("
          << userId << ", " << testId << ", " << score << ", "
          << totalQuestions << ", " << correctAnswers << ", NOW(), 'completed')";

    return executeUpdate(query.str());
}

bool DatabaseManager::submitTestAnswer(int resultId, int questionId,
                                       const std::string& userAnswer, bool isCorrect) {
    std::stringstream query;
    query << "INSERT INTO test_answers (result_id, question_id, user_answer, is_correct) VALUES ("
          << resultId << ", " << questionId << ", '"
          << escapeString(userAnswer) << "', " << (isCorrect ? 1 : 0) << ")";

    return executeUpdate(query.str());
}

// ============= EXERCISE MANAGEMENT =============

std::string DatabaseManager::getExercisesByLesson(int lessonId) {
    std::stringstream query;
    query << "SELECT exercise_id, exercise_title, exercise_type, instruction FROM exercises "
          << "WHERE lesson_id=" << lessonId << " AND is_active=1";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getExerciseDetail(int exerciseId) {
    std::stringstream query;
    query << "SELECT exercise_id, exercise_title, exercise_type, instruction, reference_answer "
          << "FROM exercises WHERE exercise_id=" << exerciseId;

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

int DatabaseManager::submitExercise(int userId, int exerciseId,
                                    const std::string& content, const std::string& audioPath) {
    std::stringstream query;
    query << "INSERT INTO student_exercises (user_id, exercise_id, submission_content, audio_file_path) VALUES ("
          << userId << ", " << exerciseId << ", '"
          << escapeString(content) << "', '"
          << escapeString(audioPath) << "')";

    if (executeUpdate(query.str())) {
        return mysql_insert_id(conn);
    }
    return -1;
}

bool DatabaseManager::gradeExercise(int submissionId, double score,
                                    const std::string& comment, int teacherId) {
    std::stringstream query;
    query << "UPDATE student_exercises SET score=" << score
          << ", teacher_comment='" << escapeString(comment)
          << "', graded_by=" << teacherId
          << ", graded_at=NOW() WHERE submission_id=" << submissionId;

    return executeUpdate(query.str());
}

std::string DatabaseManager::getStudentExercises(int exerciseId) {
    std::stringstream query;
    query << "SELECT se.submission_id, u.username, se.submission_content, "
          << "se.submitted_at, se.score FROM student_exercises se "
          << "JOIN users u ON se.user_id = u.user_id "
          << "WHERE se.exercise_id=" << exerciseId
          << " ORDER BY se.submitted_at DESC";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getExerciseScore(int submissionId) {
    std::stringstream query;
    query << "SELECT score, teacher_comment, graded_at FROM student_exercises "
          << "WHERE submission_id=" << submissionId;

    MYSQL_RES* res = executeQuery(query.str());
    if (!res) return "{}";

    MYSQL_ROW row = mysql_fetch_row(res);
    std::stringstream json;

    if (row) {
        json << "{\"score\":\"" << (row[0] ? row[0] : "0") << "\","
             << "\"comment\":\"" << (row[1] ? row[1] : "") << "\","
             << "\"gradedAt\":\"" << (row[2] ? row[2] : "") << "\"}";
    } else {
        json << "{}";
    }

    mysql_free_result(res);
    return json.str();
}

// ============= GAME MANAGEMENT =============

std::string DatabaseManager::getGamesByLevel(const std::string& level, const std::string& gameType) {
    std::stringstream query;
    query << "SELECT g.game_id, g.game_title, gt.game_name, g.difficulty_level "
          << "FROM games g JOIN game_types gt ON g.game_type_id = gt.game_type_id "
          << "WHERE g.is_active=1 AND g.difficulty_level='" << escapeString(level) << "'";

    if (!gameType.empty()) {
        query << " AND gt.game_code='" << escapeString(gameType) << "'";
    }

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getGameDetail(int gameId) {
    // First get game type
    std::stringstream typeQuery;
    typeQuery << "SELECT gt.game_code FROM games g "
              << "JOIN game_types gt ON g.game_type_id = gt.game_type_id "
              << "WHERE g.game_id=" << gameId;

    MYSQL_RES* res = executeQuery(typeQuery.str());
    if (!res) return "{}";

    MYSQL_ROW row = mysql_fetch_row(res);
    if (!row) {
        mysql_free_result(res);
        return "{}";
    }

    std::string gameCode = row[0];
    mysql_free_result(res);

    // Get game items based on type
    std::stringstream query;
    if (gameCode == "word_match") {
        query << "SELECT word_english, word_vietnamese FROM word_match_items WHERE game_id=" << gameId;
    } else if (gameCode == "sentence_match") {
        query << "SELECT sentence_part1, sentence_part2 FROM sentence_match_items WHERE game_id=" << gameId;
    } else if (gameCode == "picture_match") {
        query << "SELECT word, image_url FROM picture_match_items WHERE game_id=" << gameId;
    }

    res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

bool DatabaseManager::submitGameScore(int userId, int gameId, int score, int timeTaken) {
    std::stringstream query;
    query << "INSERT INTO game_scores (user_id, game_id, score, time_taken_seconds) VALUES ("
          << userId << ", " << gameId << ", " << score << ", " << timeTaken << ")";

    return executeUpdate(query.str());
}

bool DatabaseManager::addWordMatchGame(int lessonId, const std::string& title,
                                       const std::string& level, int createdBy) {
    std::stringstream query;
    query << "INSERT INTO games (game_type_id, lesson_id, game_title, difficulty_level, created_by) "
          << "VALUES (1, " << lessonId << ", '" << escapeString(title)
          << "', '" << escapeString(level) << "', " << createdBy << ")";

    return executeUpdate(query.str());
}

bool DatabaseManager::addSentenceMatchGame(int lessonId, const std::string& title,
                                           const std::string& level, int createdBy) {
    std::stringstream query;
    query << "INSERT INTO games (game_type_id, lesson_id, game_title, difficulty_level, created_by) "
          << "VALUES (2, " << lessonId << ", '" << escapeString(title)
          << "', '" << escapeString(level) << "', " << createdBy << ")";

    return executeUpdate(query.str());
}

bool DatabaseManager::addPictureMatchGame(int lessonId, const std::string& title,
                                          const std::string& level, int createdBy) {
    std::stringstream query;
    query << "INSERT INTO games (game_type_id, lesson_id, game_title, difficulty_level, created_by) "
          << "VALUES (3, " << lessonId << ", '" << escapeString(title)
          << "', '" << escapeString(level) << "', " << createdBy << ")";

    return executeUpdate(query.str());
}

// ============= CHAT MANAGEMENT =============

int DatabaseManager::createChatRoom(const std::string& roomName, const std::string& roomType) {
    std::stringstream query;
    query << "INSERT INTO chat_rooms (room_name, room_type) VALUES ('"
          << escapeString(roomName) << "', '" << escapeString(roomType) << "')";

    if (executeUpdate(query.str())) {
        return mysql_insert_id(conn);
    }
    return -1;
}

bool DatabaseManager::addChatMember(int roomId, int userId) {
    std::stringstream query;
    query << "INSERT INTO chat_room_members (room_id, user_id) VALUES ("
          << roomId << ", " << userId << ")";

    return executeUpdate(query.str());
}

bool DatabaseManager::sendMessage(int roomId, int senderId, const std::string& message,
                                  const std::string& messageType) {
    std::stringstream query;
    query << "INSERT INTO messages (room_id, sender_id, message_content, message_type) VALUES ("
          << roomId << ", " << senderId << ", '"
          << escapeString(message) << "', '" << escapeString(messageType) << "')";

    return executeUpdate(query.str());
}

std::string DatabaseManager::getChatMessages(int roomId, int limit) {
    std::stringstream query;
    query << "SELECT m.message_id, u.username, m.message_content, m.sent_at "
          << "FROM messages m JOIN users u ON m.sender_id = u.user_id "
          << "WHERE m.room_id=" << roomId
          << " ORDER BY m.sent_at DESC LIMIT " << limit;

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

std::string DatabaseManager::getUserChatRooms(int userId) {
    std::stringstream query;
    query << "SELECT cr.room_id, cr.room_name, cr.room_type FROM chat_rooms cr "
          << "JOIN chat_room_members crm ON cr.room_id = crm.room_id "
          << "WHERE crm.user_id=" << userId << " AND cr.is_active=1";

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

// ============= VOICE CALL MANAGEMENT =============

int DatabaseManager::startVoiceCall(int callerId, int receiverId, const std::string& callType) {
    std::stringstream query;
    query << "INSERT INTO voice_calls (caller_id, receiver_id, call_type, call_status) VALUES ("
          << callerId << ", " << receiverId << ", '"
          << escapeString(callType) << "', 'ongoing')";

    if (executeUpdate(query.str())) {
        return mysql_insert_id(conn);
    }
    return -1;
}

bool DatabaseManager::endVoiceCall(int callId, int duration, const std::string& status) {
    std::stringstream query;
    query << "UPDATE voice_calls SET end_time=NOW(), duration_seconds=" << duration
          << ", call_status='" << escapeString(status) << "' WHERE call_id=" << callId;

    return executeUpdate(query.str());
}

// ============= LEARNING PROGRESS =============

bool DatabaseManager::updateLearningProgress(int userId, int lessonId, double percentage) {
    std::stringstream query;
    query << "INSERT INTO learning_progress (user_id, lesson_id, completion_percentage, is_completed) "
          << "VALUES (" << userId << ", " << lessonId << ", " << percentage
          << ", " << (percentage >= 100.0 ? 1 : 0) << ") "
          << "ON DUPLICATE KEY UPDATE completion_percentage=" << percentage
          << ", is_completed=" << (percentage >= 100.0 ? 1 : 0);

    return executeUpdate(query.str());
}

std::string DatabaseManager::getUserProgress(int userId) {
    std::stringstream query;
    query << "SELECT l.lesson_title, lp.completion_percentage, lp.is_completed "
          << "FROM learning_progress lp JOIN lessons l ON lp.lesson_id = l.lesson_id "
          << "WHERE lp.user_id=" << userId;

    MYSQL_RES* res = executeQuery(query.str());
    std::string jsonResult = resultToJsonArray(res);
    if (res) mysql_free_result(res);

    return jsonResult;
}

// ============= ADMIN FUNCTIONS =============

bool DatabaseManager::addLesson(int topicId, const std::string& title, const std::string& level,
                                const std::string& videoUrl, const std::string& audioUrl,
                                const std::string& readingText, const std::string& vocab,
                                const std::string& grammar) {
    std::stringstream query;
    query << "INSERT INTO lessons (topic_id, lesson_title, lesson_level, video_url, audio_url, "
          << "reading_text, vocabulary_content, grammar_content) VALUES ("
          << topicId << ", '" << escapeString(title) << "', '" << escapeString(level)
          << "', '" << escapeString(videoUrl) << "', '" << escapeString(audioUrl)
          << "', '" << escapeString(readingText) << "', '" << escapeString(vocab)
          << "', '" << escapeString(grammar) << "')";

    return executeUpdate(query.str());
}

bool DatabaseManager::addTest(int lessonId, const std::string& title, const std::string& type,
                              int duration, double passingScore) {
    std::stringstream query;
    query << "INSERT INTO tests (lesson_id, test_title, test_type, duration_minutes, passing_score) VALUES ("
          << lessonId << ", '" << escapeString(title) << "', '" << escapeString(type)
          << "', " << duration << ", " << passingScore << ")";

    return executeUpdate(query.str());
}

bool DatabaseManager::addTestQuestion(int testId, const std::string& questionType,
                                      const std::string& questionText, const std::string& correctAnswer,
                                      const std::string& optA, const std::string& optB,
                                      const std::string& optC, const std::string& optD) {
    std::stringstream query;
    query << "INSERT INTO test_questions (test_id, question_type, question_text, "
          << "option_a, option_b, option_c, option_d, correct_answer) VALUES ("
          << testId << ", '" << escapeString(questionType) << "', '"
          << escapeString(questionText) << "', '" << escapeString(optA) << "', '"
          << escapeString(optB) << "', '" << escapeString(optC) << "', '"
          << escapeString(optD) << "', '" << escapeString(correctAnswer) << "')";

    return executeUpdate(query.str());
}

// ============= LOGGING =============

bool DatabaseManager::logServerMessage(const std::string& logType, int userId,
                                       const std::string& ipAddress, const std::string& command,
                                       int responseCode, const std::string& responseMsg) {
    std::stringstream query;
    query << "INSERT INTO server_logs (log_type, user_id, ip_address, request_command, "
          << "response_code, response_message) VALUES ('"
          << escapeString(logType) << "', " << userId << ", '"
          << escapeString(ipAddress) << "', '" << escapeString(command)
          << "', " << responseCode << ", '" << escapeString(responseMsg) << "')";

    return executeUpdate(query.str());
}

// ============= HELPER FUNCTIONS =============

std::string DatabaseManager::rowToJson(MYSQL_ROW row, MYSQL_FIELD* fields, int numFields) {
    std::stringstream json;
    json << "{";
    for (int i = 0; i < numFields; i++) {
        if (i > 0) json << ",";
        json << "\"" << fields[i].name << "\":\"" << (row[i] ? row[i] : "") << "\"";
    }
    json << "}";
    return json.str();
}

std::string DatabaseManager::resultToJsonArray(MYSQL_RES* result) {
    if (!result) return "[]";

    std::stringstream json;
    json << "[";

    int numFields = mysql_num_fields(result);
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    MYSQL_ROW row;

    bool first = true;
    while ((row = mysql_fetch_row(result))) {
        if (!first) json << ",";
        json << rowToJson(row, fields, numFields);
        first = false;
    }

    json << "]";
    return json.str();
}
