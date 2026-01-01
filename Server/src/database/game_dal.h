#ifndef GAME_DAL_H
#define GAME_DAL_H

#include <mysql.h>
#include <string>
#include <vector>

// --- Cấu trúc dữ liệu ---

struct VocabMatchObj {
    int id;
    std::string word;
    std::string definition;
};

struct GrammarRaceObj {
    int id;
    std::string text;
    std::vector<std::string> options;
    std::string ans;
};

struct WordScrambleObj {
    int id;
    std::string word;
    std::string hint;
};

struct IdiomQuizObj {
    int id;
    std::string idiom;
    std::string context;
    std::vector<std::string> options;
    std::string answer;
};

// --- Các hàm lấy dữ liệu (Random) ---
std::vector<VocabMatchObj> getRandomVocabMatches(MYSQL* conn, int limit);
std::vector<GrammarRaceObj> getRandomGrammarRaces(MYSQL* conn, int limit);
std::vector<WordScrambleObj> getRandomWordScrambles(MYSQL* conn, int limit);
std::vector<IdiomQuizObj> getRandomIdiomQuizzes(MYSQL* conn, int limit);

// --- Các hàm thêm dữ liệu (Admin) ---
bool addVocabMatch(MYSQL* conn, const std::string& word, const std::string& definition);
bool addGrammarRace(MYSQL* conn, const std::string& text, const std::vector<std::string>& opts, const std::string& ans);
bool addWordScramble(MYSQL* conn, const std::string& word, const std::string& hint);
bool addIdiomQuiz(MYSQL* conn, const std::string& idiom, const std::string& context, const std::vector<std::string>& opts, const std::string& answer);


// Thêm các dòng này vào file database/game_dal.h
std::vector<VocabMatchObj> getAllVocabMatches(MYSQL* conn);
std::vector<GrammarRaceObj> getAllGrammarRaces(MYSQL* conn);
std::vector<WordScrambleObj> getAllWordScrambles(MYSQL* conn);
std::vector<IdiomQuizObj> getAllIdiomQuizzes(MYSQL* conn);
#endif