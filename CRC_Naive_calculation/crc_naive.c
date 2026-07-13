#include "crc_naive.h"

uint8_t crcNaive(uint8_t const message)
{
    uint8_t remainder;

    remainder = message;

    for (uint8_t bit = 8; bit > 0; --bit )
    {
        if (remainder & 0x80){
            remainder ^= POLYNOMIAL;
        }

        remainder = remainder << 1;

    }

    return (remainder >> 4);
}

