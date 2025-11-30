#ifndef CLIENT_CONTROLLER_H
#define CLIENT_CONTROLLER_H

#include "../../common/protocol.h"

int sendRequest(int sockfd, Request *req, Response *resp);
int registerUser(int sockfd);
int loginUser(int sockfd, int *userId, int *level);
int setUserLevel(int sockfd, int userId);
int viewLessons(int sockfd, int userId);
int viewLesson(int sockfd, int userId);
void userMenu(int sockfd, int userId);

#endif
