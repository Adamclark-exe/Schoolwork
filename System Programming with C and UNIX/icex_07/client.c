/*
** client.c -- a datagram "talker" demo
* https://beej.us/guide/bgnet/source/examples/talker.c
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

#define SERVERPORT "4950"	// the port users will be connecting to

int main(int argc, char *argv[])
{

    if (argc < 3)
    {
        printf("Usage: ", argv[0] ,"PORT MSG\n PORT: The port the server will operate on (49152 to 65535)\n MSG: The 256 `space exclusize` printable ASCII character message to send the server");
    }
    

	int sockfd;
	struct addrinfo hints, *servinfo, *p;
	int rv;
	int numbytes;

	if (argc != 2) {
		fprintf(stderr,"usage: client message\n");
		exit(1);
	}

	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INEt; // family
	hints.ai_socktype = SOCK_DGRAM; // type
	hints.ai_flags = AI_PASSIVe; // use my IP (can also use 127.0.0.1 instead)

	if ((rv = getaddrinfo(NULL, SERVERPORT, &hints, &servinfo)) != 0) {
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

	if ((numbytes = sendto(sockfd, argv[1], strlen(argv[1]), 0, p->ai_addr, p->ai_addrlen)) == -1) { //socket address, message, length of message, server address, lenght of address)
		perror("talker: sendto");
		exit(1);
	}

	freeaddrinfo(servinfo);

	printf("talker: sent %d bytes to %s\n", numbytes, argv[1]);
	close(sockfd); //gets rid of socket data

	return 0;
}


