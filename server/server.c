#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "../common/protocol.h"
#include "routes/router.h"
#include "models/lesson_model.h"

#define PORT 3000
#define MAX_CLIENTS 10

void handleClient(int clientSocket) {
    Request req;
    Response resp;

    printf("[Server] Client connected\n");

    while (1) {
        memset(&req, 0, sizeof(Request));
        memset(&resp, 0, sizeof(Response));

        int bytesReceived = recv(clientSocket, &req, sizeof(Request), 0);

        if (bytesReceived <= 0) {
            printf("[Server] Client disconnected\n");
            break;
        }

        routeRequest(&req, &resp);

        if (send(clientSocket, &resp, sizeof(Response), 0) < 0) {
            perror("[Server] Send failed");
            break;
        }
    }

    close(clientSocket);
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    initLessons();
    printf("[Server] Loaded %d lessons\n", lessonCount);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Setsockopt failed");
        exit(1);
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(serverSocket);
        exit(1);
    }

    if (listen(serverSocket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(serverSocket);
        exit(1);
    }

    printf("[Server] Listening on port %d...\n", PORT);

    while (1) {
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addrLen);

        if (clientSocket < 0) {
            perror("Accept failed");
            continue;
        }

        handleClient(clientSocket);
    }

    close(serverSocket);
    return 0;
}
