/* server.c - Assignment 05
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
 #define PREFIXLEN 8
 
 // get sockaddr, IPv4 or IPv6:
 void *get_in_addr(struct sockaddr *sa)
 {
	 if (sa->sa_family == AF_INET) {
		 return &(((struct sockaddr_in*)sa)->sin_addr);
	 }
 
	 return &(((struct sockaddr_in6*)sa)->sin6_addr);
 }
 
 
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
	//varibales to hold the Port number and its lenght
	int portnum=strtol(argv[1], (char **)NULL, 10); 
	int portlen=printLen(portnum);

	if (argc<3) {
		printf("Insufficient Arguments\nUsage: ./.build/server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	if (portlen!=strlen(argv[1])) {
		printf("Invalid Port Assignment\nUsage: ./server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	if (portnum < 49152) {
		printf("Port Number Below Bounds\nUsage: ./server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	if (portnum > 65535) {
		printf("Port Number Above Bounds\nUsage: ./server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	if (*argv[2] > 127 || *argv[2] <0 || (portnum == 0 && strlen(argv[1]) > 1)) {
		printf("Invalid Prefix Character\nUsage: ./server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	if (strlen(argv[2]) > 8) {
		printf("Invalid Prefix Length\nUsage: ./server.o PORT PREFIX\n  PORT: The port the server will operate on (49152 to 65535)\n  PREFIX: The 1 to 8 character message that will always preceed the server response\n");
		return -1;
	}
	 
	 int sockfd;
	 struct addrinfo hints, *servinfo, *p; //struct with server info flags
	 int rv;
	 int numbytes;
	 struct sockaddr_storage their_addr;
	 char buf[MAXBUFLEN];
	 socklen_t addr_len;
	 char s[INET6_ADDRSTRLEN];
 
	 memset(&hints, 0, sizeof hints); //string.h (pretty much calloc for stack var)
	 hints.ai_family = AF_INET; // IPv4
	 hints.ai_socktype = SOCK_DGRAM; // Want the UDP / Datagram socket
	 hints.ai_flags = AI_PASSIVE;
 
	 if ((rv = getaddrinfo( NULL, argv[1], &hints, &servinfo)) != 0) {
		 fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
		 return 1;
	 }
 
	 // loop through all the results and bind to the first we can
	 for(p = servinfo; p != NULL; p = p->ai_next) {
		 // Why is it called sockfd?
		 if ((sockfd = socket( 
			 p->ai_family, 
			 p->ai_socktype, 
			 p->ai_protocol
			 //family, type, protocol
			 )) == -1) {
			 perror("listener: socket");
			 continue;
		 }
		 
		 //binding assigns a socket to a port
		 if (bind(sockfd, p->ai_addr, p->ai_addrlen
			 //socket, sockaddr,sockaddr_len
			 ) == -1) {
			 close(sockfd);
			 perror("listener: bind");
			 continue;
		 }
 
		 break;
	 }
 
	 if (p == NULL) {
		 fprintf(stderr, "listener: failed to bind socket\n");
		 return 2;
	 }
 
	 printf("listening on port %d...\n", portnum);
 
	 addr_len = sizeof their_addr;
	 if ((numbytes = recvfrom(sockfd, buf, MAXBUFLEN-1 , 0,
		 (struct sockaddr *)&their_addr, &addr_len)) == -1) {
		 perror("recvfrom");
		 exit(1);
	 }
 
	 buf[numbytes] = '\0';
 
	 char reply[1 + strlen(argv[2]) + strlen(buf)];
	 strcpy(reply, argv[2]);
	 strcat(reply, " ");
	 strcat(reply, buf);
	 printf("srcv: %s\n", buf);
	 sendto(sockfd, reply, strlen(reply), 0, (struct sockaddr *)&their_addr, addr_len);
	 printf("ssnd: %s\n", reply);
	 freeaddrinfo(servinfo);
 
	 close(sockfd);
	 
	 	return 0;
 }