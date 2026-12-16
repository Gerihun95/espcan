CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = 

PLATFORM ?= generic

ifeq ($(PLATFORM),rpi)
	CFLAGS += -DRASPBERRY_PI
	LDLIBS += -lgpiod
endif

all: tcp_client can_receive frame_handling

tcp_client: tcp_client.c
	$(CC) $(CFLAGS) tcp_client.c -o tcp_client

can_receive: can_receive.c
	$(CC) $(CFLAGS) can_receive.c -o can_receive -lgpiod

frame_handling: frame_handling.c
	$(CC) $(CFLAGS) frame_handling.c -o frame_handling $(LDLIBS)

clean:
	rm -f tcp_client can_receive frame_handling

.PHONY: all clean


