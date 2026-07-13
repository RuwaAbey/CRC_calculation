
#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POLYNOMIAL 0xD8
#define PORT 9090

#include "crc_naive.h"

int main()
{
    int sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("Listening on 127.0.0.1:%d...\n", PORT);

    while (1)
    {
        uint16_t packet;

        recvfrom(sock, &packet, sizeof(packet), 0,
                 (struct sockaddr*)&client_addr, &len);

        uint8_t data = packet >> 4;
        uint8_t recv_crc = packet & 0x0F;

        uint8_t computed_crc = crcNaive(data);

        printf("\n[RECEIVER]\n");
        printf("Packet: 0x%03X\n", packet);
        printf("Data: 0x%02X\n", data);
        printf("Received CRC: 0x%X | Computed CRC: 0x%X\n",
               recv_crc, computed_crc);

        if (recv_crc == computed_crc) {
            printf("Result: No error \n");
        } else {
            printf("Result: Error detected \n");
        }
    }

    close(sock);
    return  0;
}