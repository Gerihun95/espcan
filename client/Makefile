CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = 

platform ?= generic

ifeq ($(PLATFORM),rpi)
	CFLAGS += -DRASPBERRY_PI
	LDLIBS += -lgpiod
endif

all: tcp_client can_receive

tcp_client: tcp_client.c
	$(CC) $(CFLAGS) tcp_client.c -o tcp_client

can_receive: can_receive.c
	$(CC) $(CFLAGS) can_receive.c -o can_receive -lgpiod

clean:
	rm -f tcp_client can_receive


