#include "lesson_controller.h"
#include "../models/user_model.h"
#include "../models/lesson_model.h"
#include <string.h>
#include <stdio.h>

void handleSetLevel(Request *req, Response *resp) {
    User *user = findUserById(req->userId);

    if (user == NULL) {
        resp->code = RESP_UNAUTHORIZED;
        strcpy(resp->message, "User not logged in");
        strcpy(resp->data, "");
        return;
    }

    if (req->level < LEVEL_BEGINNER || req->level > LEVEL_ADVANCED) {
        resp->code = RESP_BAD_REQUEST;
        strcpy(resp->message, "Invalid level");
        strcpy(resp->data, "");
        return;
    }

    updateUserLevel(req->userId, req->level);
    resp->code = RESP_SUCCESS;
    strcpy(resp->message, "Level updated successfully");
    snprintf(resp->data, BUFFER_SIZE, "{\"userId\":%d,\"level\":%d}",
             req->userId, req->level);
}

void handleGetLessons(Request *req, Response *resp) {
    User *user = findUserById(req->userId);

    if (user == NULL) {
        printf("[DEBUG] handleGetLessons: User not found (userId=%d)\n", req->userId);
        resp->code = RESP_UNAUTHORIZED;
        strcpy(resp->message, "User not logged in");
        strcpy(resp->data, "");
        return;
    }

    printf("[DEBUG] handleGetLessons: userId=%d, level=%d\n", user->id, user->level);

    if (user->level == 0) {
        printf("[DEBUG] handleGetLessons: User has no level set!\n");
        resp->code = RESP_BAD_REQUEST;
        strcpy(resp->message, "Please set your English level first");
        strcpy(resp->data, "");
        return;
    }

    char *lessonsJSON = getLessonsJSON(user->level);
    printf("[DEBUG] handleGetLessons: JSON response = %s\n", lessonsJSON);
    resp->code = RESP_SUCCESS;
    strcpy(resp->message, "Lessons retrieved successfully");
    strncpy(resp->data, lessonsJSON, BUFFER_SIZE - 1);
}

void handleGetLesson(Request *req, Response *resp) {
    User *user = findUserById(req->userId);

    if (user == NULL) {
        resp->code = RESP_UNAUTHORIZED;
        strcpy(resp->message, "User not logged in");
        strcpy(resp->data, "");
        return;
    }

    if (user->level == 0) {
        resp->code = RESP_BAD_REQUEST;
        strcpy(resp->message, "Please set your English level first");
        strcpy(resp->data, "");
        return;
    }

    // Get the lesson first to check if it exists and validate level
    Lesson *lesson = getLessonById(req->lessonId);

    if (lesson == NULL) {
        resp->code = RESP_NOT_FOUND;
        strcpy(resp->message, "Lesson not found");
        strcpy(resp->data, "{\"error\":\"Lesson not found\"}");
        return;
    }

    // Check if lesson level matches user level
    if (lesson->level != user->level) {
        resp->code = RESP_FORBIDDEN;
        strcpy(resp->message, "This lesson is not available for your current level");
        snprintf(resp->data, BUFFER_SIZE,
                "{\"error\":\"Lesson level (%d) does not match your level (%d)\"}",
                lesson->level, user->level);
        return;
    }

    // Lesson is valid for user's level
    char *lessonJSON = getLessonJSON(req->lessonId);
    resp->code = RESP_SUCCESS;
    strcpy(resp->message, "Lesson retrieved successfully");
    strncpy(resp->data, lessonJSON, BUFFER_SIZE - 1);
}
