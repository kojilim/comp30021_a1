#ifndef TLB_H
#define TLB_H

#include <stdint.h>

#define TLB_SIZE 32

// TLB Entry Struct.
typedef struct {
    int valid;
    int page;
    int frame;
    int last_used;
} TLBEntry;

extern TLBEntry tlb[TLB_SIZE];
extern int tlb_counter;

void initTLB(void);
void translateAddressTLB(uint32_t logicalAddress);

#endif
