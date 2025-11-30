#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "../common/protocol.h"
#include "controllers/client_controller.h"
#include "views/menu.h"

#define SERVER_PORT 3000

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serverAddr;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, argv[1], &serverAddr.sin_addr) <= 0) {
        printf("Invalid address\n");
        close(sockfd);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(1);
    }

    printf("Connected to server at %s:%d\n", argv[1], SERVER_PORT);

    int choice;
    int userId = -1;
    int userLevel = 0;

    while (1) {
        clearScreen();
        displayMainMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (registerUser(sockfd) == 0) {
                    printf("\nRegistration successful! Please login.\n");
                    waitForEnter();
                } else {
                    waitForEnter();
                }
                break;

            case 2:
                if (loginUser(sockfd, &userId, &userLevel) == 0) {
                    printf("\nLogin successful! User ID: %d, Level: %d\n", userId, userLevel);

                    // If first time login (level == 0), force user to choose level
                    if (userLevel == 0) {
                        printf("\n** First time login! Please select your English level **\n");
                        waitForEnter();
                        if (setUserLevel(sockfd, userId) == 0) {
                            printf("\nLevel set successfully! You can now access your lessons.\n");
                            waitForEnter();
                        } else {
                            // If failed to set level, logout and continue
                            userId = -1;
                            userLevel = 0;
                            waitForEnter();
                            break;
                        }
                    } else {
                        waitForEnter();
                    }

                    // Enter user menu - only reset after user chooses logout
                    userMenu(sockfd, userId);
                    userId = -1;
                    userLevel = 0;
                } else {
                    waitForEnter();
                }
                break;

            case 3:
                printf("\nGoodbye!\n");
                close(sockfd);
                exit(0);

            default:
                printf("Invalid choice!\n");
                waitForEnter();
        }
    }

    close(sockfd);
    return 0;
}
