#include "user_model.h"
#include <string.h>
#include <stdio.h>

User users[MAX_USERS];
int userCount = 0;

int createUser(const char *username, const char *password, const char *email) {
    if (userCount >= MAX_USERS) {
        return -1;
    }

    if (findUserByUsername(username) != NULL) {
        return -2; // Username already exists
    }

    User *newUser = &users[userCount];
    newUser->id = userCount + 1;
    strncpy(newUser->username, username, MAX_USERNAME - 1);
    strncpy(newUser->password, password, MAX_PASSWORD - 1);
    strncpy(newUser->email, email, MAX_EMAIL - 1);
    newUser->level = 0;  // 0 = not set yet, user must choose on first login
    newUser->isLoggedIn = 0;

    userCount++;
    return newUser->id;
}

User* findUserByUsername(const char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return &users[i];
        }
    }
    return NULL;
}

User* findUserById(int userId) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].id == userId) {
            return &users[i];
        }
    }
    return NULL;
}

int authenticateUser(const char *username, const char *password) {
    User *user = findUserByUsername(username);
    if (user == NULL) {
        return -1;
    }

    if (strcmp(user->password, password) == 0) {
        user->isLoggedIn = 1;
        return user->id;
    }

    return -1;
}

int updateUserLevel(int userId, int level) {
    User *user = findUserById(userId);
    if (user == NULL) {
        return -1;
    }

    user->level = level;
    return 0;
}
