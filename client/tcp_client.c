#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

int main()
{	
	int sockfd, status, data_sended = 0, toSend;
	struct sockaddr_in addr;
	ssize_t hello_sended = 0;
	pid_t pid;

	typedef struct {
		int esp_id;
		char esp_name[16];
	
	} hello;

	hello msg = {
		.esp_id = 1,
		.esp_name = "ENGINE"
	};
	
	typedef struct {
		uint32_t can_id;
		uint8_t len;
		uint8_t data[8];
	} tx_packet;

	tx_packet packet = {
		.can_id = 1,
		.len = 8,
		.data = 0
	};


	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		perror("socket");
		return sockfd;
	}
	printf("socket: %d\n", sockfd);
	

	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(1337);
	inet_aton("192.168.0.28", &addr.sin_addr);


	status = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
	if (status == -1) {
		perror("connect");
		close(sockfd);
		return status;
	}

	char fd_str[32];

	snprintf(fd_str, sizeof(fd_str), "%d", sockfd);

	char *const receive_prog[] = { "./receive", fd_str, NULL };

	toSend = sizeof(msg);
	pid = fork();
	switch (pid) {
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);
		case 0:
			execve("can_receive", receive_prog, NULL); 
		default:
			break;
			}
			
	while( hello_sended < toSend) {
		status = send(sockfd, (uint8_t *)&msg + hello_sended, sizeof(msg) - hello_sended, 0);
		if (status == -1) {
			perror("hello send");
			close(sockfd);
		}
		if(status > 0) {
			hello_sended += status;
			toSend -= status;	
		}
		if(hello_sended > sizeof(msg)) {
			perror("Too much data sended");
		}
	}
	
		while(1) {
		toSend = sizeof(packet);
		data_sended = 0;
		while( data_sended < toSend) {
			status = send(sockfd, (uint8_t *)&packet + data_sended, toSend - data_sended, 0);
			
			if(status == sizeof(packet)) {
				sleep(3);
			}
			if (status > 0) {
				data_sended += (size_t)status;
			} 
			
			else if (status == -1 && errno == EINTR) {
				continue;
			} else {
				perror("send");
				close(sockfd);
				return 1;
			}
			if (status == -1) {
				perror("send");
				close(sockfd);
			}
			data_sended += status;
			toSend -= status;
			}
		}
		

	

	close(sockfd);
	return 0;
}
