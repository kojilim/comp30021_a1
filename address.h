#ifndef ADDRESS_H
#define ADDRESS_H

#include <stdint.h>

void parseAddress(uint32_t logicalAddress, uint32_t *pageNumber,
                  uint32_t *offset);

#endif
