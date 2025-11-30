#include <arpa/inet.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/select.h> 
#include <unistd.h>

#define MAXLINE 4096
#define SERV_PORT 3000

int main(int argc, char **argv) 
{
    int sockfd;
    struct sockaddr_in servaddr;

    if (argc != 2) { 
        fprintf(stderr, "Usage: %s <server IP address>\n", argv[0]);
        exit(1);
    }
        
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(2);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(SERV_PORT);
        
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(3);
    }

    printf("Connected to server %s:%d\n", argv[1], SERV_PORT);

    while (1) {    
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(0, &readfds);
        FD_SET(sockfd, &readfds);
        int n = sockfd + 1;

        int rv = select(n, &readfds, NULL, NULL, NULL); 

        if (rv == -1) {
            perror("select");
            break;
        }

        if (FD_ISSET(0, &readfds)) {
            char buf[MAXLINE];
            memset(buf, 0, sizeof(buf));
            if (fgets(buf, sizeof(buf), stdin) == NULL) {
                printf("Exiting...\n");
                break;
            }
            send(sockfd, buf, strlen(buf), 0);
        }

        if (FD_ISSET(sockfd, &readfds)) {
            char buf[MAXLINE];
            memset(buf, 0, sizeof(buf));
            int len = recv(sockfd, buf, sizeof(buf), 0);
            if (len <= 0) {
                printf("Server closed connection\n");
                break;
            }
            printf("Receive: %s", buf);
        }
    }

    close(sockfd);
    return 0;
}
