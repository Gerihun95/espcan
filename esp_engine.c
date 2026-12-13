#include <unistd.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <stdlib.h>
#include <net/if.h>
#include <pthread.h>

#define BUFFER 4096
#define SEND 4096

char canout[SEND];

struct can_frame frame;

typedef struct {
	uint32_t can_id;
	uint8_t len;
	uint8_t data[8];
} packet;

typedef struct {
	uint32_t can_id;
	uint8_t len;
	uint8_t data[8];
} rx_can;

rx_can rx = {
	.can_id = 1,
	.len = 8,
	.data = { 0x01 }
};
uint8_t mask = 0xFD;

void *can_send(void *arg) {
	int clientfd = *(int *)arg;
	uint8_t LED = 0x01;

	while(1) {
		int key = getchar();

		switch (key) {
			case '1':
				rx.data[0] |= 0x01;
				break;
			case '0':
				rx.data[0] &= ~0x01;
				break;
			case 'q':
				return NULL;
			default:
				continue;
		}
		int toSend = sizeof(packet);
		int data_sended = 0;
		while(data_sended < toSend) {
				int status = send(clientfd, (uint8_t *)&rx + data_sended, toSend - data_sended, 0);
				if(status > 0) {
					data_sended += (size_t)status;
					if(data_sended == (size_t)status) {
						sleep(1);
					}
				}else if (status == -1 && errno == EINTR) {
					continue;
				} 
				if(status == -1) {
					perror("send");
					close(clientfd);
				}
				data_sended += status;
				toSend -= status;
		}
	}
}

int main(int argc, char *argv[]) {
	int clientfd = atoi(argv[1]);
	int canfd;
	char buff[BUFFER];
	packet p;
	struct sockaddr_can address;
	struct ifreq ifr;
	pthread_t thread;
	int s;

	canfd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
	strcpy(ifr.ifr_name, "vcan0");
	if(ioctl(canfd, SIOCGIFINDEX, &ifr) < 0) {
		perror("ioctl SIOCGIFINDEX");
		close(canfd);
		return 1;
	}

	address.can_family = AF_CAN;
	address.can_ifindex = ifr.ifr_ifindex;
	bind(canfd, (struct sockaddr *)&address, sizeof(address));
	s = pthread_create(&thread, NULL, can_send, &clientfd);
	while(1) {
		int received = 0;
		ssize_t packet_size = sizeof(p);
		while (received < packet_size) {
			int n = recv(clientfd, (uint8_t *)&p + received, packet_size - received, 0);
			printf("recv lefutott! received = %d, clientfd = %d\n",n,clientfd);
			if(n > 0) {
				received += (size_t)n;
			}
			else if (n == 0) {
					goto end;	
			
			}else if (errno == EINTR) {
				continue;
			}else if(errno == EAGAIN || errno == EWOULDBLOCK) {
				continue;
			} else {
				perror("recv");
				goto end;
			}
		}
		if(received == packet_size) {				
			frame.can_id = p.can_id;
			frame.can_dlc = p.len;
			memcpy(frame.data, p.data, p.len);
			printf("can packet len = %u bytes\n",p.len);
			int ret = write(canfd, &frame, sizeof(frame));
				printf("%d bytes written on canfd\n",ret);
				if (ret == 0) {
					printf("Kliens bezárta a kapcsolatot!\n");
					goto end;
				}
				if (ret == -1 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
					goto end;
				}
				else
					continue;
		}
		}
	
	end: 
		shutdown(clientfd, SHUT_RDWR);
		close(clientfd);
	
	

return 0;

}


						

		

