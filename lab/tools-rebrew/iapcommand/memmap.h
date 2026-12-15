#ifndef MEMMAP_H
#define MEMMAP_H

#include <stdint.h>

typedef struct MemBlock {
    uint32_t start;
    uint32_t end;
    uint8_t data[1024];
    uint8_t packetNum;
    uint16_t crc;
    uint16_t len;
    struct MemBlock *next;
} MemBlock;

typedef struct MemMap {
    MemBlock *head;
} MemMap;

void mmapInit(MemMap *map);
void mmapPut(MemMap *map, uint32_t addr, uint32_t len, uint8_t *data);
void mmapDelete(MemMap *map);
void mmapDump(MemMap *map);

#endif
