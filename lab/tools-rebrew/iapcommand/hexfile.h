#ifndef HEXFILE_H
#define HEXFILE_H

#include "memmap.h"

int fillPacket(MemMap *map);
int readHexFile(const char *filename, MemMap *map);
uint16_t crc16(uint8_t *buf, unsigned int len);

#endif
