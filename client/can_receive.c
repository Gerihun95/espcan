#include <stdlib.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#ifdef RASPBERRY_PI
#include <gpiod.h>
#endif

#define BUFF 4096

int main(int argc, char *argv[]) {
	int sockfd = atoi(argv[1]);
	uint8_t mask;
	uint8_t frame;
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
		int ret = recv(sockfd, &frame, sizeof(frame), 0);
		if(ret == -1) {
			perror("recv");
		}

		if(frame & (1 << 0)) {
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

	return 0;

}


