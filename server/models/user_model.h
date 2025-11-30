#ifndef USER_MODEL_H
#define USER_MODEL_H

#include "../../common/protocol.h"

#define MAX_USERS 100

typedef struct {
    int id;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char email[MAX_EMAIL];
    int level;
    int isLoggedIn;
} User;

// Mock database
extern User users[MAX_USERS];
extern int userCount;

// User operations
int createUser(const char *username, const char *password, const char *email);
User* findUserByUsername(const char *username);
User* findUserById(int userId);
int authenticateUser(const char *username, const char *password);
int updateUserLevel(int userId, int level);

#endif
