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

#define BUFFER 4096

typedef struct {
	uint32_t can_id;
	uint8_t len;
	uint8_t data[8];
} packet;


int main(int argc, char *argv[]) {
	int clientfd = atoi(argv[1]);
	int canfd;
	char buff[BUFFER];
	packet p;
	struct sockaddr_can address;
	struct ifreq ifr;
	struct can_frame frame;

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


						

		

