#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <pthread.h>
#include <stdint.h>
#include <sys/wait.h>

#define ID_ENGINE 1

typedef struct {
	int clientfd;
	int canfd;
} client_args;


int main()
{
	struct sockaddr_in addr, client_addr;
	struct sockaddr_can address;
	int sockfd, status, cansocket, clientfd, opt = 1;
	socklen_t addr_len = sizeof(client_addr);
	struct ifreq ifr;
	const char *pathname = "/etc/linux_tanulas/socket/rendes/client_handler";
	
	/**
	cansocket = socket(PF_CAN, SOCK_RAW, CAN_RAW);
	strcpy(ifr.ifr_name, "vcan0");
	if (ioctl(cansocket, SIOCGIFINDEX, &ifr) < 0) {
		perror("ioctl SIOCGIFINDEX");
		close(cansocket);
		return 1;
	}

	address.can_family = AF_CAN;
	address.can_ifindex = ifr.ifr_ifindex;
	bind(cansocket, (struct sockaddr *)&address, sizeof(address));
	**/

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		perror("socket");
		return sockfd;
	}

	setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(1337);
	addr.sin_addr.s_addr = INADDR_ANY;


	status = bind(sockfd, (struct sockaddr *) &addr, sizeof(addr));
	if (status) {
		perror("bind");
		close(sockfd);
		return status;
	}

	status = listen(sockfd, 1);	
	if (status < 0) {
		perror("listen");
		close(sockfd);
		return status;
	}
	while (1) {
		clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &addr_len);
		if (clientfd < 0) {
       				if (errno == EINTR) {
					continue;
				}
				perror("accept");
 				close(sockfd);
				return status;
			}
		
		printf("Client port: %d, Client IP addr: %s\n", 
			client_addr.sin_port, inet_ntoa(client_addr.sin_addr));
		printf("PID: %ld\n",(long)getpid());	
		char fd_str[16];
		snprintf(fd_str,sizeof(fd_str), "%d", clientfd);

		char *const argv[] = {"can_gateway",fd_str, NULL};
		
		fflush(stdout);	
		
		pid_t ChildProc = fork();
		switch (ChildProc) {
		case -1:
				perror("fork");
				exit(EXIT_FAILURE);
		
		
			case 0:
				execve(pathname,argv,NULL);
				perror("execve");
				_exit(EXIT_FAILURE);	
			
			
			default:
			        close(clientfd);	
				continue;
			}
			
		
	
	
	
}
}
