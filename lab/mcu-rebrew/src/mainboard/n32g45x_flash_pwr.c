#include "n32g45x_regs.h"

typedef struct {
    volatile uint32_t RESERVED[8];
    volatile uint32_t DBKP;
} PWR_BB_Module;

// ADDRESS: MCU 0x08007614
/* Nationstech N32G45x StdPeriph SDK (12 B, LIBRARY) */
void PWR_BackupAccessEnable(FunctionalState Cmd) {
    ((PWR_BB_Module *)0x420E0000UL)->DBKP = (uint32_t)Cmd;
}

void FLASH_Unlock(void) {
    FLASH->KEY = 0x45670123UL;
    FLASH->KEY = 0xCDEF89ABUL;
}

void FLASH_Lock(void) {
    FLASH->CTRL |= 0x00000080UL;
}

FLASH_STS FLASH_GetSTS(void) {
    FLASH_STS flashstatus = FLASH_COMPL;
    if ((FLASH->STS & 0x00000001UL) == 0x00000001UL) {
        flashstatus = FLASH_BUSY;
    } else if ((FLASH->STS & 0x00000004UL) != 0) {
        flashstatus = FLASH_ERR_PG;
    } else if ((FLASH->STS & 0x00000008UL) != 0) {
        flashstatus = FLASH_ERR_PV;
    } else if ((FLASH->STS & 0x00000010UL) != 0) {
        flashstatus = FLASH_ERR_WRP;
    } else if ((FLASH->STS & 0x00000040UL) != 0) {
        flashstatus = FLASH_ERR_EV;
    } else {
        flashstatus = FLASH_COMPL;
    }
    return flashstatus;
}
