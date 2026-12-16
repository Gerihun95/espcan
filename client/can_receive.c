#include <stdlib.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <string.h>
#include <errno.h>


#define BUFF 4096


int main(int argc, char *argv[]) {
	int sockfd = atoi(argv[1]);
	uint8_t mask;
	struct can_frame frame;
	struct sockaddr_can address;
	int canfd;
	struct ifreq ifr;
	typedef struct {
		uint32_t can_id;
		uint8_t len;
		uint8_t data[8];
	} tx_can;

	tx_can tx;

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
		ssize_t packet_size = sizeof(tx);
		while (received < packet_size) {
			int ret = recv(sockfd, (uint8_t *)&tx + received, packet_size - received, 0);
			if(ret > 0) {
				received += (size_t)ret;
			} else if (ret == 0) {
				continue;
			} else if (errno == EINTR) {
				continue;
			} else if (errno == EAGAIN || errno == EWOULDBLOCK) {
				continue;
			} else if (ret == -1) {
				goto end;
			}
		}
		if(received == packet_size) {
			frame.can_id = tx.can_id;
			frame.can_dlc = tx.len;
			memcpy(frame.data, tx.data, tx.len);
			int r = write(canfd, &frame, sizeof(frame));
		}
	}
	end:
		shutdown(sockfd, SHUT_RDWR);
		close(sockfd);
	return 0;
	}



