#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memmap.h"

void mmapInit(MemMap *map)
{
    map->head = NULL;
}

void mmapPut(MemMap *map, uint32_t addr, uint32_t len, uint8_t *data)
{
    MemBlock *p = map->head;

    while (p != NULL) {
        if (addr >= p->start && addr < p->start + 1024)
            break;
        p = p->next;
    }

    if (p != NULL) {
        uint32_t end = p->start + 1024;
        uint32_t nlen;
        if (addr + len <= end)
            nlen = len;
        else
            nlen = end - addr;
        memcpy(p->data + (addr - p->start), data, nlen);
        p->end = addr + nlen;
        if (len > nlen) {
            printf("recusive, len=%d, nlen=%d\n", len, nlen);
            mmapPut(map, end, len - nlen, data + nlen);
        }
    } else {
        MemBlock *blk = (MemBlock *)malloc(sizeof(MemBlock));
        blk->next = NULL;
        blk->start = addr;
        blk->end = addr;
        memset(blk->data, 0xff, 1024);

        if (map->head == NULL) {
            map->head = blk;
        } else {
            MemBlock *cur = map->head;
            while (cur->next != NULL)
                cur = cur->next;
            cur->next = blk;
        }

        mmapPut(map, addr, len, data);
    }
}

void mmapDelete(MemMap *map)
{
    MemBlock *p = map->head;

    while (p != NULL) {
        MemBlock *next = p->next;
        free(p);
        p = next;
    }
}

void mmapDump(MemMap *map)
{
    MemBlock *p = map->head;

    while (p != NULL) {
        printf("Address:%08X(%08X)\n  ", p->start, p->end);
        for (uint32_t i = 0; i < p->end - p->start; i++) {
            printf("%02X", p->data[i]);
            if ((i + 1) % 16 == 0)
                printf("\n  ");
        }
        printf("\n");
        p = p->next;
    }
}
