#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <stdio.h>
#include <gpiod.h>

#define BUFFER 4096
#define ENGINE 1
int main(int argc, char *argv[]) {
	struct ifreq ifr;
	struct sockaddr_can address;
	char buff[BUFFER];
	struct can_frame frame;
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

	int canfd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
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
		int readed = read(canfd, &frame, sizeof(frame));
		if(frame.can_id == ENGINE) {

			if(frame.data[0] & (1 << 0)) {
				printf("LED on\n");
				if(gpiod_line_request_set_value(request, offset, GPIOD_LINE_VALUE_ACTIVE) == -1) {
					perror("GPIO set value");
				}
				
			}else { 
				gpiod_line_request_set_value(request, offset, GPIOD_LINE_VALUE_INACTIVE);
				printf("LED off\n");

			}
		}
	}
	gpiod_line_request_release(request);
	gpiod_line_config_free(config);
	gpiod_line_settings_free(settings);
	gpiod_chip_close(chip);
	}




