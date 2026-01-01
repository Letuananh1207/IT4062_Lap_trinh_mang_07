#include "game_dal.h"
#include <iostream>

// Hàm hỗ trợ xử lý chuỗi tránh SQL Injection
std::string escapeString(MYSQL* conn, const std::string& str) {
    if (str.empty()) return "";
    char* to = new char[str.length() * 2 + 1];
    mysql_real_escape_string(conn, to, str.c_str(), str.length());
    std::string res(to);
    delete[] to;
    return res;
}

// --- Implement: Lấy dữ liệu ngẫu nhiên ---

std::vector<VocabMatchObj> getRandomVocabMatches(MYSQL* conn, int limit) {
    std::vector<VocabMatchObj> results;
    std::string query = "SELECT id, word, definition FROM VocabularyMatch ORDER BY RAND() LIMIT " + std::to_string(limit);
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            results.push_back({std::stoi(row[0]), row[1], row[2]});
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<GrammarRaceObj> getRandomGrammarRaces(MYSQL* conn, int limit) {
    std::vector<GrammarRaceObj> results;
    std::string query = "SELECT id, text, opt1, opt2, opt3, ans FROM GrammarRace ORDER BY RAND() LIMIT " + std::to_string(limit);
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            GrammarRaceObj obj;
            obj.id = std::stoi(row[0]);
            obj.text = row[1];
            obj.options = {row[2], row[3], row[4]};
            obj.ans = row[5];
            results.push_back(obj);
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<WordScrambleObj> getRandomWordScrambles(MYSQL* conn, int limit) {
    std::vector<WordScrambleObj> results;
    std::string query = "SELECT id, word, hint FROM WordScramble ORDER BY RAND() LIMIT " + std::to_string(limit);
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            results.push_back({std::stoi(row[0]), row[1], row[2]});
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<IdiomQuizObj> getRandomIdiomQuizzes(MYSQL* conn, int limit) {
    std::vector<IdiomQuizObj> results;
    std::string query = "SELECT id, idiom, context, opt1, opt2, opt3, opt4, ans FROM IdiomQuiz ORDER BY RAND() LIMIT " + std::to_string(limit);
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            IdiomQuizObj obj;
            obj.id = std::stoi(row[0]);
            obj.idiom = row[1];
            obj.context = row[2];
            obj.options = {row[3], row[4], row[5], row[6]};
            obj.answer = row[7];
            results.push_back(obj);
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

// --- Implement: Thêm dữ liệu mới (Admin) ---

bool addVocabMatch(MYSQL* conn, const std::string& word, const std::string& definition) {
    std::string query = "INSERT INTO VocabularyMatch (word, definition) VALUES ('" + 
                        escapeString(conn, word) + "', '" + escapeString(conn, definition) + "')";
    return (mysql_query(conn, query.c_str()) == 0);
}

bool addGrammarRace(MYSQL* conn, const std::string& text, const std::vector<std::string>& opts, const std::string& ans) {
    if (opts.size() < 3) return false;
    std::string query = "INSERT INTO GrammarRace (text, opt1, opt2, opt3, ans) VALUES ('" +
                        escapeString(conn, text) + "', '" + 
                        escapeString(conn, opts[0]) + "', '" + 
                        escapeString(conn, opts[1]) + "', '" + 
                        escapeString(conn, opts[2]) + "', '" + 
                        escapeString(conn, ans) + "')";
    return (mysql_query(conn, query.c_str()) == 0);
}

bool addWordScramble(MYSQL* conn, const std::string& word, const std::string& hint) {
    std::string query = "INSERT INTO WordScramble (word, hint) VALUES ('" + 
                        escapeString(conn, word) + "', '" + escapeString(conn, hint) + "')";
    return (mysql_query(conn, query.c_str()) == 0);
}

bool addIdiomQuiz(MYSQL* conn, const std::string& idiom, const std::string& context, const std::vector<std::string>& opts, const std::string& answer) {
    if (opts.size() < 4) return false;
    std::string query = "INSERT INTO IdiomQuiz (idiom, context, opt1, opt2, opt3, opt4, ans) VALUES ('" +
                        escapeString(conn, idiom) + "', '" + 
                        escapeString(conn, context) + "', '" + 
                        escapeString(conn, opts[0]) + "', '" + 
                        escapeString(conn, opts[1]) + "', '" + 
                        escapeString(conn, opts[2]) + "', '" + 
                        escapeString(conn, opts[3]) + "', '" + 
                        escapeString(conn, answer) + "')";
    return (mysql_query(conn, query.c_str()) == 0);
}

// --- Implement: Lấy TẤT CẢ dữ liệu từ các bảng ---

std::vector<VocabMatchObj> getAllVocabMatches(MYSQL* conn) {
    std::vector<VocabMatchObj> results;
    std::string query = "SELECT id, word, definition FROM VocabularyMatch";
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            results.push_back({std::stoi(row[0]), row[1], row[2]});
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<GrammarRaceObj> getAllGrammarRaces(MYSQL* conn) {
    std::vector<GrammarRaceObj> results;
    std::string query = "SELECT id, text, opt1, opt2, opt3, ans FROM GrammarRace";
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            GrammarRaceObj obj;
            obj.id = std::stoi(row[0]);
            obj.text = row[1];
            obj.options = {row[2], row[3], row[4]};
            obj.ans = row[5];
            results.push_back(obj);
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<WordScrambleObj> getAllWordScrambles(MYSQL* conn) {
    std::vector<WordScrambleObj> results;
    std::string query = "SELECT id, word, hint FROM WordScramble";
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            results.push_back({std::stoi(row[0]), row[1], row[2]});
        }
        if(res) mysql_free_result(res);
    }
    return results;
}

std::vector<IdiomQuizObj> getAllIdiomQuizzes(MYSQL* conn) {
    std::vector<IdiomQuizObj> results;
    std::string query = "SELECT id, idiom, context, opt1, opt2, opt3, opt4, ans FROM IdiomQuiz";
    if (mysql_query(conn, query.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while (res && (row = mysql_fetch_row(res))) {
            IdiomQuizObj obj;
            obj.id = std::stoi(row[0]);
            obj.idiom = row[1];
            obj.context = row[2];
            obj.options = {row[3], row[4], row[5], row[6]};
            obj.answer = row[7];
            results.push_back(obj);
        }
        if(res) mysql_free_result(res);
    }
    return results;
}