#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

#define PAGE_TABLE_SIZE 1024
#define MAX_FRAMES 256

// Structure representing a page table entry.
typedef struct {
    int present; // 1 if the page is in physical memory, 0 otherwise.
    int frame;   // Frame number if present.
} PageTableEntry;

extern PageTableEntry pageTable[PAGE_TABLE_SIZE];
extern int nextFrame;

// FIFO variables for page replacement.
extern int fifoQueue[MAX_FRAMES]; // Stores page numbers in the order they were loaded.
extern int fifoCount;      // The number of pages currently in memory.
extern int fifoHead;       // The index of the oldest page in the FIFO queue.

// Initializes the page table and FIFO variables.
void initMemory(void);

// Translates a logical address using the page table (Task 2).
void translateAddress(uint32_t logicalAddress);

// Translates a logical address using FIFO replacement (Task 3)
void translateAddressFIFO(uint32_t logicalAddress);

#endif
