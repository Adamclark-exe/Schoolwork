	/* client.c - Assignment 05
	* Author: Adam Clark
	*/

	#include <stdio.h>
	#include <stdlib.h>
	#include <unistd.h>
	#include <errno.h>
	#include <string.h>
	#include <sys/types.h>
	#include <sys/socket.h>
	#include <netinet/in.h>
	#include <arpa/inet.h>
	#include <netdb.h>

	#define MAXBUFLEN 256

	//stack overflow to the rescue
	int lenHelper(unsigned x) {
	if (x >= 1000000000) return 10;
	if (x >= 100000000)  return 9;
	if (x >= 10000000)   return 8;
	if (x >= 1000000)    return 7;
	if (x >= 100000)     return 6;
	if (x >= 10000)      return 5;
	if (x >= 1000)       return 4;
	if (x >= 100)        return 3;
	if (x >= 10)         return 2;
	return 1;
	}

	int printLen(int x) {
	return x < 0 ? lenHelper(-x) + 1 : lenHelper(x);
	}

	int main(int argc, char* argv[]){

	int portnum=strtol(argv[1], (char **)NULL, 10);
	int portlen=printLen(portnum);

	//verify number of arguments
	if (argc < 3) {
	printf("Insufficient Arguments\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
	return -1;
	}
	//verify valid port assignment
	if (portlen!=strlen(argv[1])) {
	printf("Invalid Port Assignment\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
		return -1;
	}
	//verify if portnum is below bounds
	if (portnum < 49152) {
	printf("Port Number Below Bounds\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
	return -1;
	}
	//verify if portnum is above bounds
	if (portnum > 65535) {
	printf("Port Number Above Bounds\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
	return -1;
	}
	//verify valid message
	if (*argv[2] > 127 || *argv[2] < 0 || (portnum == 0 && strlen(argv[1]) > 1)) {
	printf("Invalid Prefix Character\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
	return -1;	 
	}
	//verify message length
	if (strlen(argv[2])>256) {
	printf("Improper Message\nUsage: ./client.o PORT MSG\n  PORT: The port the server will operate on (49152 to 65535)\n  MSG: The 256 `space exclusive` printable ASCII character message to send the server", "./client.o");
	return -1;
	}

	int sockfd;
	struct addrinfo hints, *servinfo, *p;
	struct sockaddr_storage their_addr;
	char buf[MAXBUFLEN];
	socklen_t addr_len;
	int rv;
	int numbytes;

	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INET; // family
	hints.ai_socktype = SOCK_DGRAM; // type
	hints.ai_flags = AI_PASSIVE; // use my IP

	if ((rv = getaddrinfo(NULL, argv[1], &hints, &servinfo)) != 0) {
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
		return 1;
	}

	// loop through all the results and make a socket
	for(p = servinfo; p != NULL; p = p->ai_next) {
		if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1) {
			perror("talker: socket");
			continue;
		}

		break;
	}

	if (p == NULL) {
		fprintf(stderr, "talker: failed to create socket\n");
		return 2;
	}

	if ((numbytes = sendto(sockfd, argv[2], strlen(argv[2]), 0, p->ai_addr, p->ai_addrlen)) == -1) { //socket address, message, length of message, flags, server address, lenght of address)
		perror("talker: sendto");
		exit(1);
	}

	addr_len = sizeof their_addr;
	printf("csnd: %s\n", argv[2]);
	if ((numbytes = recvfrom(sockfd, buf, MAXBUFLEN-1 , 0,
		(struct sockaddr *)&their_addr, &addr_len)) == -1) {
		perror("recvfrom");
		exit(1);
	}

	printf("crcv: %s\n", buf);

	freeaddrinfo(servinfo);
	close(sockfd);
	return 0;
	}