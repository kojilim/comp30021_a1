#include "address.h"
#include "memory.h"
#include "tlb.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char *filename = NULL;
    char *task = NULL;

    // Expected command line: ./translate -f <input_file> -t <task>
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            filename = argv[++i];
        } else if (strcmp(argv[i], "-t") == 0 && i + 1 < argc) {
            task = argv[++i];
        }
    }

    if (filename == NULL) {
        fprintf(stderr, "Error: No input file specified.\n");
        return EXIT_FAILURE;
    }
    if (task == NULL) {
        fprintf(stderr, "Error: No task specified.\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char buffer[256];
    if (strcmp(task, "task1") == 0) {
        // Task 1: Only parse and print the logical address components.
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            // Remove newline if present.
            char *newline = strchr(buffer, '\n');
            if (newline)
                *newline = '\0';
            // Skip empty or whitespace-only lines.
            char *line = buffer;
            while (*line && isspace((unsigned char)*line))
                line++;
            if (*line == '\0')
                continue;
            uint32_t logicalAddress = (uint32_t)strtoul(line, NULL, 10);
            uint32_t page, offset;
            parseAddress(logicalAddress, &page, &offset);
        }
    } else if (strcmp(task, "task2") == 0) {
        // Task 2: Initialize memory system and translate addresses.
        initMemory();
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            char *newline = strchr(buffer, '\n');
            if (newline)
                *newline = '\0';
            char *line = buffer;
            while (*line && isspace((unsigned char)*line))
                line++;
            if (*line == '\0')
                continue;
            uint32_t logicalAddress = (uint32_t)strtoul(line, NULL, 10);
            translateAddress(logicalAddress);
        }
    } else if (strcmp(task, "task3") == 0) {
        // Task 3: Initialize memory system and translate addresses using FIFO page replacement.
        initMemory();
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            char *newline = strchr(buffer, '\n');
            if (newline)
                *newline = '\0';
            char *line = buffer;
            while (*line && isspace((unsigned char)*line))
                line++;
            if (*line == '\0')
                continue;
            uint32_t logicalAddress = (uint32_t)strtoul(line, NULL, 10);
            translateAddressFIFO(logicalAddress);
        }
    } else if (strcmp(task, "task4") == 0) {
        // Task 4: Initialize memory and TLB, then translate addresses using TLB with LRU.
        initMemory();
        initTLB();
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            char *newline = strchr(buffer, '\n');
            if (newline)
                *newline = '\0';
            char *line = buffer;
            while (*line && isspace((unsigned char)*line))
                line++;
            if (*line == '\0')
                continue;
            uint32_t logicalAddress = (uint32_t)strtoul(line, NULL, 10);
            translateAddressTLB(logicalAddress);
        }
    } else {
        fprintf(stderr,
                "Error: This commit supports only task1, task2, task3, and task4.\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    return 0;
}
