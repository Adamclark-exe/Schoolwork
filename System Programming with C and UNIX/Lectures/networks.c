#define _XOPEN_SOURCE 700 // May or maynot need this depending on your system
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <stdlib.h>

void byte_order(){
	unsigned short int host_port = 40;
	unsigned short int network_port = htons(host_port);
	printf("host port: %u\n", host_port);
	printf("net port: %u\n", network_port);
}

int presentation_to_network(struct sockaddr_in * sa, struct sockaddr_in6 *sa6){
	const char *ipv4_node = "10.12.110.57";
	const char *ipv6_node = "2001:db8:63b3:1::3490";
	int err  = inet_pton(AF_INET,  ipv4_node, &(sa->sin_addr));
	int err6 = inet_pton(AF_INET6, ipv6_node, &(sa6->sin6_addr));

	if (err <= 0 || err6 <= 0)
	{
		fprintf(stderr, "failed to convert address");
		return -1;
	}
}

void network_to_presentation(struct sockaddr_in *sa){
	// convert binary to string : Pretend sa was loaded from somewhere else
	char ip4[INET_ADDRSTRLEN]; // space to hold the IPv4 string
	inet_ntop(AF_INET, &(sa->sin_addr), ip4, INET_ADDRSTRLEN);
	printf("The IPv4 address is: %s\n", ip4);
}

void hints_flags(){
	const char *service = "8080";
	int status;
	struct addrinfo hints;
	struct addrinfo *servinfo;
	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_UNSPEC;	 // don't care IPv4 or IPv6
	hints.ai_socktype = SOCK_STREAM; // TCP stream sockets
	hints.ai_flags = AI_PASSIVE;	 // fill in my IP for me
	if ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0)
	{
	fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
		exit(1);
	}
	freeaddrinfo(servinfo); // make sure you free!
}

int main()
{
	// ####### Byte Order #######
	byte_order();
	// Did your values match or did they differ?

	// ####### Presentation to Network Order #######
	struct sockaddr_in sa;	 // IPv4
	struct sockaddr_in6 sa6; // IPv6
	int err = 0;
	//err = presentation_to_network(&sa, &sa6);
	if (err <0){ return -1;}

	// ####### Network Order to Presentation #######
	//network_to_presentation(&sa);

	// ####### Hints Flags #######
	//hints_flags();
}


	 //sending data
	 //send(sockfd, message, len, flags) => less parameters since we already defined a connection through TCP
	 //sendto(sockfd, msg, len, flags, sockaddr *to, socklen_)
 
	 //client flow => socket(), connet(), send(), close()
	 //bind() is used for recieveing, clients don't usually need a bind
	 //server flow => socket(), bind(), listen(), accept(), send(), close()
	 //listen() is used for TCP, UDP doesn't need it