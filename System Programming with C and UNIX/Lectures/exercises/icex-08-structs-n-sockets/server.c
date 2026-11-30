#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "request.h"
int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr, client_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = 8080;
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, 5) == -1) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
    if (client_sock == -1) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    Request r;
    if (recv(client_sock, &r, sizeof(r), 0) == -1) {
        perror("Receive failed");
        close(client_sock);
        exit(EXIT_FAILURE);
    }

    // Convert back from network byte order
	r.method = ;
    
    printf("Received: Method=%s, URI=%s\n", r.uri);

    close(client_sock);  // Close client socket
    close(server_sock);  // Close server socket
    return 0;
}

