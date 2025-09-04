#include "memory.h"
#include "address.h"
#include <stdio.h>

PageTableEntry pageTable[PAGE_TABLE_SIZE];
int nextFrame = 0;

int fifoQueue[MAX_FRAMES];
int fifoCount = 0;
int fifoHead = 0;

void initMemory(void) {
    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        pageTable[i].present = 0;
        pageTable[i].frame = -1;
    }
    nextFrame = 0;
    fifoCount = 0;
    fifoHead = 0;
}

void translateAddress(uint32_t logicalAddress) {
    uint32_t page, offset;
    parseAddress(logicalAddress, &page, &offset);

    int pageFault = 0;
    int frame;
    if (!pageTable[page].present) {
        pageFault = 1;
        frame = nextFrame;
        nextFrame++;
        pageTable[page].present = 1;
        pageTable[page].frame = frame;
    } else {
        frame = pageTable[page].frame;
    }
    uint32_t physicalAddress = (frame << 12) | offset;
    printf("page-number=%u,page-fault=%d,frame-number=%d,physical-address=%u\n",
           page, pageFault, frame, physicalAddress);
}

// Function to parse a logical address into page number and offset.
void translateAddressFIFO(uint32_t logicalAddress) {
    uint32_t page, offset;
    parseAddress(logicalAddress, &page, &offset);

    int pageFault = 0;
    int frame;
    if (!pageTable[page].present) {
        pageFault = 1;
        if (nextFrame < MAX_FRAMES) {
            // Free frame available.
            frame = nextFrame;
            nextFrame++;
            fifoQueue[fifoCount++] = page;
        } else {
            // No free frame available: perform FIFO eviction.
            int evictedPage = fifoQueue[fifoHead];
            frame = pageTable[evictedPage].frame;
            printf("evicted-page=%d,freed-frame=%d\n", evictedPage, frame);
            pageTable[evictedPage].present = 0;
            pageTable[evictedPage].frame = -1;
            fifoQueue[fifoHead] = page;
            fifoHead = (fifoHead + 1) % MAX_FRAMES;
        }
        pageTable[page].present = 1;
        pageTable[page].frame = frame;
    } else {
        frame = pageTable[page].frame;
    }
    uint32_t physicalAddress = (frame << 12) | offset;
    printf("page-number=%u,page-fault=%d,frame-number=%d,physical-address=%u\n",
           page, pageFault, frame, physicalAddress);
}
