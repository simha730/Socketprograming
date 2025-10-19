#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation error");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        return 1;
    }

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    printf("Connected to server at %s:%d\n\n", SERVER_IP, PORT);

    const char *messages[] = {
        "hello server",
        "how are you",
        "this is a test",
        "c programming is fun",
        "goodbye"
    };

    for (int i = 0; i < 5; i++) {
        printf("Sending: %s\n", messages[i]);
        send(sock, messages[i], strlen(messages[i]), 0);

        int valread = read(sock, buffer, sizeof(buffer)-1);
        if (valread > 0) {
            buffer[valread] = '\0';
            printf("Received: %s\n\n", buffer);
        }
    }

    close(sock);
    return 0;
}
