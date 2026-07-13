CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGETS = client server

all: $(TARGETS)

client: client.o crc_naive.o
	$(CC) $(CFLAGS) -o client client.o crc_naive.o

server: server.o crc_naive.o
	$(CC) $(CFLAGS) -o server server.o crc_naive.o


client.o: client.c crc_naive.h
	$(CC) $(CFLAGS) -c client.c

server.o: server.c crc_naive.h
	$(CC) $(CFLAGS) -c server.c

crc_naive.o: crc_naive.c crc_naive.h
	$(CC) $(CFLAGS) -c crc_naive.c


clean:
	rm -f *.o $(TARGETS)