/* client.c - Assignment 06
* Author: Adam Clark
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>
#include "http.h"

#define MAXBUFLEN 256
#define MAX_URI_LENGTH 16
#define MAX_BODY_LENGTH 17
#define MAX_PORT 65535
#define MIN_PORT 1024

int main(int argc, char* argv[]){
//Command line arguments are as follows: ./client.o URI PORT METHOD MESSAGE
//message and uri found in "http.h"

// Validate the number of arguments, URI, port number, method and message
if (argc != 5) {
    puts("INVALID_ARGUMENT_COUNT\n");
    return -1;  
}
int port=strtol(argv[2], NULL, 10);
for (int i = 0; i < strlen(argv[2]); i++){
    if (isdigit(port) != 1){
        puts("INVALID_PORT\n");
        return -1;
    }
}
if (strlen(argv[1]) > MAX_URI_LENGTH) {
    puts("INVALID_URI\n");
    return -1;
}

// Check for ASCII characters in the URI
for (int i = 0; i < strlen(argv[1]); i++){
    if (argv[1][i] < 1 || argv[1][i] > 127 || argv[1][i] == EOF);
    {
        puts("INVALID_URI\n");
        return -1;
    }
}

if (port < MIN_PORT || port > MAX_PORT) {
    puts("INVALID_PORT_NUMBER\n");
    return -1;
}

int method_int;
if (strcmp(argv[3], "GET") == 0) {
    method_int = 0;
} else if (strcmp(argv[3], "POST") == 0) {
    method_int = 1; 
} else if (strcmp(argv[3], "PUT") == 0) {
    method_int = 2; 
} else if (strcmp(argv[3], "PATCH") == 0) { 
    method_int = 3;
} else if (strcmp(argv[3], "DELETE") == 0) { 
    method_int = 4;
} else {
    printf("INVALID_METHOD\n");
return -1;
}

if (strlen(argv[3]) > MAX_BODY_LENGTH) {
    puts("INVALID_BODY_LENGTH\n");
    return -1;
}
if (strlen(argv[4]) > MAX_BODY_LENGTH) {
    puts("INVALID_MESSAGE\n");
    return -1;
}

// Check for ASCII characters in the message
for (int i = 0; i < sizeof(argv[4]); i++){
    if (argv[4][i] < 1 || argv[4][i] > 127 || argv[4][i] == EOF);
    {
        puts("INVALID_MESSAGE\n");
    }
}

int sock = socket(AF_INET, SOCK_STREAM, 0);
if (sock == -1) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
}

printf("%d/n", port);
struct sockaddr_in server_addr;
server_addr.sin_family = AF_INET;
server_addr.sin_port = htons(port); // Server port
inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("Connection failed");
    close(sock);
    exit(EXIT_FAILURE);
}

//PROGRAM LOGIC STARTS HERE
//actually assign data
Request request;
Response response;

request.method = GET;
if (argv[3] == "POST" ){
    request.method = POST;
} else if (argv[3] == "PUT" ){
    request.method = PUT;
} else if (argv[3] == "PATCH" ){
    request.method = PATCH;
} else if (argv[3] == "DELETE" ){
    request.method = DELETE;
}

strncpy(request.uri, argv[1], 17);
strncpy(request.message, argv[4], 17);

//Print a simplified version of the HTTP Request Message  
printf("%s %s HTTP/1.1\n{\n\"data\": \"%s\"\n}\n",method_names[request.method], request.uri, request.message);

// // Convert to network byte order
    request.method = htons(request.method);

//Manually convert float to its byte representation
unsigned int value_as_int;
memcpy(&value_as_int, &request.message, sizeof(request.message)); // Convert float to bytes
*(uint32_t*)&request.message = htonl(*(uint32_t*)&request.message); // Convert bytes to network byte order

// Send struct
if (send(sock, &request, sizeof(request), 0) == -1) {
    perror("Send failed");
}

if (recv(sock, &response, sizeof(response), 0) == -1) {
    perror("Receive failed");
}

close(sock);
return 0;
}