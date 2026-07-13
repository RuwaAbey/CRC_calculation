#include <stdint.h>

#define POLYNOMIAL 0xD8 /* 11011 followed by 0's */

uint8_t crcNaive(uint8_t const message);