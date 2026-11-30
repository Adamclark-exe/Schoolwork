/* server.c - Assignment 06
* Author: Adam Clark
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "http.h"

#define MAX_PORT 65535
#define MIN_PORT 1024

int main(int argc, char* argv[]) {
    // Command line arguments are as follows: ./server.o PORT
    int port=strtol(argv[1], (char **)NULL, 10);
    if (argc!=2) {
        puts("INVALID_ARGUMENT_COUNT\n");
        return(0);
    }

    if (port < MIN_PORT || port > MAX_PORT) {
        printf("INVALID_PORT_NUMBER\n");
        return -1;
    }

    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in server_addr, client_addr;
    int true = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &true, sizeof(int));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port); // Server port (change as needed)
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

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

    printf("listening on port %d...\n", ntohs(server_addr.sin_port));

    Request request; //create request variable
    if (recv(client_sock, &request, sizeof(request), 0) == -1) {
        perror("Receive failed");
    }

    //Convert back from network byte order
    request.method = ntohl(request.method);

    //evaluate what method the client wants
    if (request.method == GET) {
        printf(" %s\n", response_strings[0]);
        return 0;
    } else if (request.method == POST) {
        printf(" %s\n", response_strings[1]);
        return 0;
    } else if (request.method == PUT) {
        printf(" %s\n", response_strings[2]);
        return 0;
    } else if (request.method == PATCH) {
        printf(" %s\n", response_strings[3]);
        return 0;
    } else if (request.method == DELETE) {
        printf(" %s\n", response_strings[4]);
        return 0;
    }

    Response response; //create response variabe
        if (send(server_sock, &response, sizeof(response), 0) == -1) {
            perror("Send failed");
        }

    char *responseStr;
    if (strcmp(request.message, "moved") == 0) {
	    response.status_code=MOVED;
	    responseStr="Moved Permanently";
    } else if (strcmp(request.message, "error")==0) {
	    response.status_code=INTERNAL_ERROR;
	    responseStr="Internal Server Error";
    } else if (strcmp(request.message, "bad_request")==0) {
	    response.status_code=BAD_REQUEST;
	    responseStr="Bad Request";
    } else if (strcmp(request.message, "not_found")==0) {
	    response.status_code=NOT_FOUND;
	    responseStr="Not Found";
    } else {
	    responseStr="OK";
	    response.status_code= SUCCESS ;
    }

    printf("HTTP/1.1 %d %s\n", response.status_code, response_strings[response.status_code]);

    close(server_sock);  // Close server socket
    return 0;
}
