#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main(void) {
    int sock;
    struct sockaddr_in serv;
    char buffer[1024];   
    char name[100];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); exit(1); }

    memset(&serv, 0, sizeof(serv));
    serv.sin_family = AF_INET;
    serv.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv.sin_addr);

    if (connect(sock, (struct sockaddr*)&serv, sizeof(serv)) < 0) {
        perror("connect");
        close(sock);
        exit(1);
    }

    ssize_t n = recv(sock, buffer, 1023, 0);
    if (n > 0) { buffer[n] = '\0'; printf("%s", buffer); }

    n = recv(sock, buffer, 1023, 0);
    if (n > 0) { buffer[n] = '\0'; printf("%s", buffer); }

    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    send(sock, name, strlen(name), 0);

    while ((n = recv(sock, buffer, 1023, 0)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
    }

    close(sock);
    return 0;
}
