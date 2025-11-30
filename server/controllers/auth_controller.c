#include "auth_controller.h"
#include "../models/user_model.h"
#include <string.h>
#include <stdio.h>

void handleRegister(Request *req, Response *resp) {
    int userId = createUser(req->username, req->password, req->email);

    if (userId == -1) {
        resp->code = RESP_SERVER_ERROR;
        strcpy(resp->message, "Maximum users reached");
        strcpy(resp->data, "");
    } else if (userId == -2) {
        resp->code = RESP_CONFLICT;
        strcpy(resp->message, "Username already exists");
        strcpy(resp->data, "");
    } else {
        resp->code = RESP_CREATED;
        strcpy(resp->message, "User registered successfully");
        snprintf(resp->data, BUFFER_SIZE, "{\"userId\":%d,\"username\":\"%s\"}",
                 userId, req->username);
    }
}

void handleLogin(Request *req, Response *resp) {
    int userId = authenticateUser(req->username, req->password);

    if (userId == -1) {
        resp->code = RESP_UNAUTHORIZED;
        strcpy(resp->message, "Invalid username or password");
        strcpy(resp->data, "");
    } else {
        User *user = findUserById(userId);
        resp->code = RESP_SUCCESS;
        strcpy(resp->message, "Login successful");
        snprintf(resp->data, BUFFER_SIZE,
                 "{\"userId\":%d,\"username\":\"%s\",\"level\":%d}",
                 userId, user->username, user->level);
    }
}

void handleLogout(Request *req, Response *resp) {
    User *user = findUserById(req->userId);

    if (user == NULL) {
        resp->code = RESP_NOT_FOUND;
        strcpy(resp->message, "User not found");
    } else {
        user->isLoggedIn = 0;
        resp->code = RESP_SUCCESS;
        strcpy(resp->message, "Logout successful");
    }
    strcpy(resp->data, "");
}
