CC = gcc
CFLAGS = -Wall -Wextra -g

all: client_accept client_handler esp_engine

client_accept: client_accept.c
	$(CC) $(CFLAGS) client_accept.c -o client_accept

client_handler: client_handler.c
	$(CC) $(CFLAGS) client_handler.c -o client_handler

esp_engine: esp_engine.c
	$(CC) $(CFLAGS) esp_engine.c -o esp_engine -pthread

clean: 
	rm -f client_accept client_handler esp_engine

.PHONY: all clean
