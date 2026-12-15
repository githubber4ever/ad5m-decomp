#include <stdio.h>
#include <stdlib.h>
#include "hexfile.h"

typedef struct {
    uint8_t count;
    int addr;
    uint8_t type;
    uint8_t *data;
    uint8_t checksum;
} HexRecord;

static int readHexLine(FILE *fp, HexRecord *rec)
{
    uint32_t tmp;
    uint8_t sum = 0;

    if ((uint8_t)fgetc(fp) != ':')
        return 0;

    fscanf(fp, "%02X", &tmp);
    rec->count = tmp;
    sum += rec->count;
    rec->data = (uint8_t *)malloc(tmp);

    fscanf(fp, "%04X", &tmp);
    rec->addr = tmp;
    sum += (rec->addr & 0xff) + (rec->addr >> 8);

    fscanf(fp, "%02X", &tmp);
    rec->type = tmp;
    sum += rec->type;

    for (int i = 0; i < rec->count; i++) {
        fscanf(fp, "%02X", &tmp);
        rec->data[i] = tmp;
        sum += rec->data[i];
    }

    fscanf(fp, "%02X\n", &tmp);
    rec->checksum = tmp;
    if ((uint8_t)(sum + tmp) != 0)
        return 0;

    return 1;
}

int fillPacket(MemMap *map)
{
    MemBlock *p = map->head;
    uint8_t idx = 0;

    while (p != NULL) {
        p->packetNum = idx++;
        p->len = p->end - p->start;
        p->crc = crc16(p->data, 1024);
        p = p->next;
    }
    return 0;
}

int readHexFile(const char *filename, MemMap *map)
{
    mmapInit(map);
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        uint32_t baseAddr = 0;
        HexRecord rec;
        while (readHexLine(fp, &rec)) {
            if (rec.type == 4) {
                baseAddr = ((rec.data[0] << 8) + rec.data[1]) << 16;
            } else if (rec.type == 0) {
                mmapPut(map, baseAddr + (uint16_t)rec.addr, rec.count, rec.data);
            }
            free(rec.data);
        }
        fclose(fp);
        return 1;
    }
    return 0;
}

uint16_t crc16(uint8_t *buf, unsigned int len)
{
    uint16_t crc = 0;

    while (len--) {
        crc ^= (*buf++) << 8;
        for (int i = 0; i < 8; i++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}
