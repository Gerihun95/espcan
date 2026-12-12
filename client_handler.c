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


#define ID_ENGINE 1
#define ID_COMFORT 2
#define ESP_COUNT 1

typedef struct {
	int esp_id;
	const char* name;
	int client_fd;
	int new_data;
} ESP_Device;

ESP_Device esp_block[] = {
	{ .esp_id = ID_ENGINE, .name = "ENGINE", .client_fd = -1, .new_data = 0},
	{ .esp_id = ID_COMFORT, .name = "COMFORT", .client_fd = -1, .new_data = 0 }
};

typedef struct {
	int esp_id;
	char esp_name[16];
} hello_t;


int main(int argc, char *argv[]) {
	char *const engine_prog[] = { "esp_engine", argv[1], NULL };
	char *const comfort_prog[] = { "esp_comfort", argv[1], NULL };
	struct can_frame frame;
	int clientfd = atoi(argv[1]);
	hello_t hello;

	while (1) {
		uint8_t received = 0;
		ssize_t packet_size = sizeof(hello);
		ssize_t n = recv(clientfd, &hello,sizeof(hello), 0); 
		
		if ( n != received) {
			received += (size_t)n;
		
		} else if (n == 0 && errno != EWOULDBLOCK && errno != EAGAIN) {

			printf("A kliens bontotta a kapcsolatot\n");
			break;
		
		} else { 
			perror("recv");
			break;
		}
		
		if (received == packet_size) {
				for (int i = 0; i < ESP_COUNT; i++) {
					if (esp_block[i].esp_id == hello.esp_id) {
						esp_block[i].client_fd = clientfd;
					}
				printf("ESP ID: %u\n", hello.esp_id);
				printf("ESP name: %s\n", hello.esp_name);
				printf("File descriptor: %d\n", clientfd);
				printf("client handler PID: %ld\n",(long)getpid());	
				switch (fork()) { 
					case -1:
						perror("fork");
						return 0;
					case 0:
						switch (hello.esp_id) {

							case ID_ENGINE:
								execve("./esp_engine", engine_prog, NULL);
								perror("execve");
								_exit(EXIT_FAILURE);

							case ID_COMFORT:
								execve("./esp_comfort", comfort_prog, NULL);
								perror("execve");
								_exit(EXIT_FAILURE);
								break;
							
							default:
								fprintf(stderr, "Ismeretlen ESP ID\n");
								_exit(EXIT_FAILURE);
						}
						
					default:
						close(clientfd);
						continue;
					}
				
				}	
			}
				
		}
		
	return 0;
}

	/**
	while(1) {
		packet p;
		status = recv(clientfd, &p, sizeof(p), MSG_DONTWAIT);
		if (status > 0) {
			if (p.len > 8) {
				printf("Invalid len: %u\n", p.len);
				continue;
			}
			frame.can_id = p.can_id;
			frame.can_dlc = p.len;
			**/

