#ifndef STM32_H
#define STM32_H

#include "memmap.h"

int stm32Close(void);
int stm32UpdateFLag(int value);
int stm32Unexport(void);
int stm32Reboot(void);
int stm32Write(MemMap *map);
int stm32Sync(void);
int stm32Connected(void);
int stm32Init(const char *port, int baudrate);

#endif
