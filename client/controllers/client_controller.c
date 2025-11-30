#include "client_controller.h"
#include "../views/menu.h"
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int sendRequest(int sockfd, Request *req, Response *resp) {
    memset(resp, 0, sizeof(Response));

    printf("[DEBUG] Sending request type: %d\n", req->type);

    if (send(sockfd, req, sizeof(Request), 0) < 0) {
        perror("Error: Failed to send request");
        return -1;
    }

    printf("[DEBUG] Waiting for response...\n");

    int bytes = recv(sockfd, resp, sizeof(Response), 0);
    if (bytes <= 0) {
        perror("Error: Failed to receive response");
        return -1;
    }

    printf("[DEBUG] Received response code: %d\n", resp->code);

    return 0;
}

int registerUser(int sockfd) {
    Request req;
    Response resp;
    memset(&req, 0, sizeof(Request));

    req.type = REQ_REGISTER;

    printf("\n--- REGISTER ---\n");
    printf("Username: ");
    scanf("%s", req.username);
    printf("Password: ");
    scanf("%s", req.password);
    printf("Email: ");
    scanf("%s", req.email);

    if (sendRequest(sockfd, &req, &resp) < 0) {
        return -1;
    }

    if (resp.code == RESP_CREATED) {
        printf("\nSuccess: %s\n", resp.message);
        printf("User data: %s\n", resp.data);
        return 0;
    } else {
        printf("\nError: %s\n", resp.message);
        return -1;
    }
}

int loginUser(int sockfd, int *userId, int *level) {
    Request req;
    Response resp;
    memset(&req, 0, sizeof(Request));

    req.type = REQ_LOGIN;

    printf("\n--- LOGIN ---\n");
    printf("Username: ");
    scanf("%s", req.username);
    printf("Password: ");
    scanf("%s", req.password);

    if (sendRequest(sockfd, &req, &resp) < 0) {
        return -1;
    }

    if (resp.code == RESP_SUCCESS) {
        printf("\nSuccess: %s\n", resp.message);
        printf("User data: %s\n", resp.data);

        // Parse userId and level from JSON response
        sscanf(resp.data, "{\"userId\":%d,\"username\":\"%*[^\"]\",\"level\":%d",
               userId, level);
        return 0;
    } else {
        printf("\nError: %s\n", resp.message);
        return -1;
    }
}

int setUserLevel(int sockfd, int userId) {
    Request req;
    Response resp;
    memset(&req, 0, sizeof(Request));

    req.type = REQ_SET_LEVEL;
    req.userId = userId;

    displayLevelMenu();
    scanf("%d", &req.level);

    if (req.level < 1 || req.level > 3) {
        printf("Invalid level!\n");
        return -1;
    }

    if (sendRequest(sockfd, &req, &resp) < 0) {
        return -1;
    }

    if (resp.code == RESP_SUCCESS) {
        printf("\nSuccess: %s\n", resp.message);
        return 0;
    } else {
        printf("\nError: %s\n", resp.message);
        return -1;
    }
}

int viewLessons(int sockfd, int userId) {
    Request req;
    Response resp;
    memset(&req, 0, sizeof(Request));

    req.type = REQ_GET_LESSONS;
    req.userId = userId;

    if (sendRequest(sockfd, &req, &resp) < 0) {
        return -1;
    }

    if (resp.code == RESP_SUCCESS) {
        displayLessonsList(resp.data);
        return 0;
    } else {
        printf("\nError: %s\n", resp.message);
        return -1;
    }
}

int viewLesson(int sockfd, int userId) {
    Request req;
    Response resp;
    memset(&req, 0, sizeof(Request));

    req.type = REQ_GET_LESSON;
    req.userId = userId;

    printf("\nEnter Lesson ID: ");
    scanf("%d", &req.lessonId);

    if (sendRequest(sockfd, &req, &resp) < 0) {
        return -1;
    }

    if (resp.code == RESP_SUCCESS) {
        displayLesson(resp.data);
        return 0;
    } else {
        printf("\nError: %s\n", resp.message);
        return -1;
    }
}

void userMenu(int sockfd, int userId) {
    int choice;

    while (1) {
        clearScreen();
        printf("\n");
        printf("================================\n");
        printf("      USER MENU\n");
        printf("================================\n");
        printf("1. View Lessons List\n");
        printf("2. Study a Lesson\n");
        printf("3. Logout\n");
        printf("================================\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                viewLessons(sockfd, userId);
                waitForEnter();
                break;
            case 2:
                viewLesson(sockfd, userId);
                waitForEnter();
                break;
            case 3: {
                Request req;
                Response resp;
                memset(&req, 0, sizeof(Request));
                req.type = REQ_LOGOUT;
                req.userId = userId;
                sendRequest(sockfd, &req, &resp);
                printf("\nLogged out successfully!\n");
                return;
            }
            default:
                printf("Invalid choice!\n");
                waitForEnter();
        }
    }
}
