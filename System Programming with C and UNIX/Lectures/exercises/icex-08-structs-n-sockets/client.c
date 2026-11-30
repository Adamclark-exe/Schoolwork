#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "request.h"


int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080); // Server port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

	// Make a simple instantiation of your Request struct
    Request r = {"localhost", GET};

    // Convert the method to network byte order
	r.method = r.method;
    if( send(sock, &r, sizeof(r), 0)) ==-1 {
        perror("Failed to send");
        close(sock);
        exit(EXIT_FAILURE);
    }

	// Do we need to convert byte order for strings?


    // Send struct with the float converted to raw bytes
    if (send(sock, &data, sizeof(data), 0) == -1) {
        perror("Send failed");
    }

    close(sock);
    return 0;
}
