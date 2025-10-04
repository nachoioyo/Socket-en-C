#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080   

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);
    char buffer[1024];   /

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); exit(1); }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(server_fd);
        exit(1);
    }

    if (listen(server_fd, 1) < 0) {
        perror("listen");
        close(server_fd);
        exit(1);
    }

    printf("Esperando cliente en puerto %d...\n", PORT);

    client_fd = accept(server_fd, (struct sockaddr*)&addr, &addrlen);
    if (client_fd < 0) { perror("accept"); close(server_fd); exit(1); }

    send(client_fd, "Conectado correctamente al servidor\n", 36, 0);
    send(client_fd, "Por favor, ingresa tu nombre:\n", 30, 0);

    ssize_t n = recv(client_fd, buffer, 1023, 0);
    if (n > 0) {
        buffer[n] = '\0';
        char greeting[200];
        snprintf(greeting, sizeof(greeting), "Hola %s, bienvenido al servidor!\n", buffer);
        send(client_fd, greeting, strlen(greeting), 0);
        send(client_fd, "Gracias por conectarte. Adiós!\n", 31, 0);
    }

    close(client_fd);
    close(server_fd);
    return 0;
}
