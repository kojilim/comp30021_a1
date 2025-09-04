#include "tlb.h"
#include "address.h"
#include "memory.h"
#include <stdio.h>

TLBEntry tlb[TLB_SIZE];
int tlb_counter = 0;

void initTLB(void) {
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb[i].valid = 0;
        tlb[i].page = -1;
        tlb[i].frame = -1;
        tlb[i].last_used = 0;
    }
    tlb_counter = 0;
}

void translateAddressTLB(uint32_t logicalAddress) {
    uint32_t page, offset;
    parseAddress(logicalAddress, &page, &offset);

    int tlb_hit = 0;
    int frame = -1;
    // TLB Lookup:
    for (int i = 0; i < TLB_SIZE; i++) {
        if (tlb[i].valid && tlb[i].page == page) {
            tlb_hit = 1;
            frame = tlb[i].frame;
            tlb[i].last_used = tlb_counter++;
            break;
        }
    }
    if (tlb_hit) {
        uint32_t physAddr = (frame << 12) | offset;
        printf("tlb-hit=1,page-number=%u,frame=%d,physical-address=%u\n", page,
               frame, physAddr);
        return; // On a TLB hit, do not continue.
    } else {
        printf("tlb-hit=0,page-number=%u,frame=none,physical-address=none\n",
               page);
    }

    // TLB miss: perform page table lookup with FIFO replacement (from Task 3).
    int pageFault = 0;
    if (!pageTable[page].present) {
        pageFault = 1;
        if (nextFrame < MAX_FRAMES) {
            frame = nextFrame;
            nextFrame++;
            fifoQueue[fifoCount++] = page;
        } else {
            int evictedPage = fifoQueue[fifoHead];
            int freedFrame = pageTable[evictedPage].frame;
            printf("evicted-page=%d,freed-frame=%d\n", evictedPage, freedFrame);
            // Flush TLB entry for evicted page if present.
            for (int i = 0; i < TLB_SIZE; i++) {
                if (tlb[i].valid && tlb[i].page == evictedPage) {
                    tlb[i].valid = 0;
                    int valid_count = 0;
                    for (int j = 0; j < TLB_SIZE; j++) {
                        if (tlb[j].valid)
                            valid_count++;
                    }
                    printf("tlb-flush=%d,tlb-size=%d\n", evictedPage,
                           valid_count);
                    break;
                }
            }
            frame = freedFrame;
            fifoQueue[fifoHead] = page;
            fifoHead = (fifoHead + 1) % MAX_FRAMES;
        }
        pageTable[page].present = 1;
        pageTable[page].frame = frame;
    } else {
        frame = pageTable[page].frame;
    }

    // TLB Update:
    int inserted = 0;
    for (int i = 0; i < TLB_SIZE; i++) {
        if (!tlb[i].valid) {
            tlb[i].valid = 1;
            tlb[i].page = page;
            tlb[i].frame = frame;
            tlb[i].last_used = tlb_counter++;
            inserted = 1;
            printf("tlb-remove=none,tlb-add=%d\n", page);
            break;
        }
    }
    if (!inserted) {
        // TLB is full; remove the LRU entry.
        int lru_index = 0;
        int min_used = tlb[0].last_used;
        for (int i = 1; i < TLB_SIZE; i++) {
            if (tlb[i].last_used < min_used) {
                min_used = tlb[i].last_used;
                lru_index = i;
            }
        }
        int removed_page = tlb[lru_index].page;
        tlb[lru_index].page = page;
        tlb[lru_index].frame = frame;
        tlb[lru_index].last_used = tlb_counter++;
        printf("tlb-remove=%d,tlb-add=%d\n", removed_page, page);
    }

    uint32_t physicalAddress = (frame << 12) | offset;
    printf("page-number=%u,page-fault=%d,frame-number=%d,physical-address=%u\n",
           page, pageFault, frame, physicalAddress);
}
