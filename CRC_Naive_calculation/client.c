#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "crc_naive.h"

#define POLYNOMIAL 0xD8
#define PORT 9090

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    uint8_t data = 0xAB;
    uint8_t crc = crcNaive(data);

    uint16_t packet = (data << 4) | crc;

    printf("[SENDER]\n");

    printf("Data: 0x%02X, CRC: 0x%X, Packet: 0x%03X\n", data, crc, packet);

    // Send correct packet
    sendto(sock, &packet, sizeof(packet), 0,
           (struct sockaddr*)&server_addr, sizeof(server_addr));

    sleep(1);

    // Send corrupted packet
    packet ^= 0x0010; // flip one bit

    printf("[SENDER] Sending corrupted packet: 0x%03X\n", packet);

    sendto(sock, &packet, sizeof(packet), 0,
           (struct sockaddr*)&server_addr, sizeof(server_addr));

    close(sock);
    return 0; 
  
}

