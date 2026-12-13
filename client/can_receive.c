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

#ifdef RASPBERRY_PI
#include <gpiod.h>
#endif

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
	
#ifdef RASPBERRY_PI
	unsigned int offset = 17;

	struct gpiod_chip *chip;
	struct gpiod_line_settings *settings;
	struct gpiod_line_config *config;
	struct gpiod_line_request *request;

	chip = gpiod_chip_open("/dev/gpiochip0");
	if(!chip) {
		perror("gpiod_chip_open");
	}

	settings = gpiod_line_settings_new();

	gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);

	config = gpiod_line_config_new();

	gpiod_line_config_add_line_settings(config, &offset, 1, settings);

	request = gpiod_chip_request_lines(chip, NULL, config);
	if(!request) {
		perror("gpiod chip request lines");
	}
#endif

	while(1) {
		int received = 0;
		ssize_t packet_size = sizeof(tx);
		while (received < packet_size) {
			int ret = recv(sockfd, (uint8_t *)&tx + received, packet_size - received, 0);
			if(ret > 0) {
				received += (size_t)ret;
			} else if (ret == 0) {
				goto end;
			} else if (errno == EINTR) {
				continue;
			} else if (errno == EAGAIN || errno == EWOULDBLOCK) {
				continue;
			} else
				goto end;
		}
		if(received == packet_size) {
			frame.can_id = tx.can_id;
			frame.can_dlc = tx.len;
			memcpy(frame.data, tx.data, tx.len);
			int r = write(canfd, &frame, sizeof(frame));
		}
	}
		/**if(frame & (1 << 0)) {
			printf("LED on\n");
		#ifdef RASPBERRY_PI
			if(gpiod_line_request_set_value(request, offset, GPIOD_LINE_VALUE_ACTIVE) == -1) {
				perror("GPIO set value");
			}
			
		}else
			gpiod_line_request_set_value(request, offset, GPIOD_LINE_VALUE_INACTIVE);

		#endif
		}
	#ifdef RASPBERRY_PI
	gpiod_line_request_release(request);
	gpiod_line_config_free(config);
	gpiod_line_settings_free(settings);
	gpiod_chip_close(chip);
	#endif
	**/
	end:
		shutdown(sockfd, SHUT_RDWR);
		close(sockfd);
	return 0;
	}



