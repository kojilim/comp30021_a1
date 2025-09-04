#include "address.h"
#include <stdio.h>

#define MASK_22 ((1U << 22) - 1)
#define MASK_12 ((1U << 12) - 1)

void parseAddress(uint32_t logicalAddress, uint32_t *pageNumber,
                  uint32_t *offset) {
    uint32_t addr22 = logicalAddress & MASK_22; // Use only the lower 22 bits.
    *pageNumber = addr22 >> 12;                 // Extract the upper 10 bits.
    *offset = addr22 & MASK_12;                 // Extract the lower 12 bits.

    // Task 1 output.
    printf("logical-address=%u,page-number=%u,offset=%u\n", logicalAddress,
           *pageNumber, *offset);
}
