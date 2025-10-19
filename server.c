#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080

void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void *handle_client(void *arg) {
    int client_socket = *(int*)arg;
    free(arg);
    char buffer[1024];

    int valread;
    while ((valread = read(client_socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[valread] = '\0';         // Null terminate
        to_uppercase(buffer);           // Convert to uppercase
        send(client_socket, buffer, strlen(buffer), 0); // Send back
    }

    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_fd, *new_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server running in THREAD mode on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }

        printf("Client connected!\n");

        pthread_t tid;
        new_sock = malloc(sizeof(int));
        *new_sock = client_socket;
        pthread_create(&tid, NULL, handle_client, (void*)new_sock);
        pthread_detach(tid);  // Automatically reclaim thread resources
    }

    close(server_fd);
    return 0;
}
