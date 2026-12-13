#include "n32g45x_regs.h"

typedef struct {
    volatile uint32_t RESERVED[8];
    volatile uint32_t DBKP;
} PWR_BB_Module;

// ADDRESS: MCU 0x08007614
// ADDRESS: EBOARD 0x080163dc
/* Nationstech N32G45x StdPeriph SDK (12 B, LIBRARY) */
void PWR_BackupAccessEnable(FunctionalState Cmd) {
    ((PWR_BB_Module *)0x420E0000UL)->DBKP = (uint32_t)Cmd;
}

// ADDRESS: MCU 0x08007620
// ADDRESS: EBOARD 0x080163e8
void FLASH_Unlock(void) {
    FLASH->KEY = 0x45670123UL;
    FLASH->KEY = 0xCDEF89ABUL;
}

// ADDRESS: MCU 0x08007638
// ADDRESS: EBOARD 0x08016400
void FLASH_Lock(void) {
    FLASH->CTRL |= 0x00000080UL;
}

// ADDRESS: MCU 0x08007648
// ADDRESS: EBOARD 0x08016410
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

static FLASH_STS FLASH_WaitForLastOpt(uint32_t Timeout) {
    FLASH_STS status = FLASH_COMPL;

    status = FLASH_GetSTS();
    while ((status == FLASH_BUSY) && (Timeout != 0x00)) {
        status = FLASH_GetSTS();
        Timeout--;
    }
    if (Timeout == 0x00) {
        status = FLASH_TIMEOUT;
    }
    return status;
}

// ADDRESS: MCU 0x08007684
// ADDRESS: EBOARD 0x0801644c
FLASH_STS FLASH_EraseOnePage(uint32_t Page_Address) {
    FLASH_STS status = FLASH_COMPL;

    FLASH->STS |= 0x0000007CUL;
    status = FLASH_WaitForLastOpt(0x000B0000UL);

    if (status == FLASH_COMPL) {
        FLASH->CTRL |= 0x00000002UL;
        FLASH->ADD = Page_Address;
        FLASH->CTRL |= 0x00000040UL;
        status = FLASH_WaitForLastOpt(0x000B0000UL);
        FLASH->CTRL &= 0x00003FFDUL;
    }
    return status;
}

// ADDRESS: MCU 0x08007764
// ADDRESS: EBOARD 0x0801652c
FLASH_STS FLASH_ProgramWord(uint32_t Address, uint32_t Data) {
    FLASH_STS status = FLASH_COMPL;
    volatile uint32_t tmp = 0;

    if ((Address & 0x03UL) != 0) {
        return FLASH_ERR_ADD;
    }

    FLASH->STS |= 0x0000007CUL;
    status = FLASH_WaitForLastOpt(0x00002000UL);

    if (status == FLASH_COMPL) {
        FLASH->CTRL |= 0x00000001UL;
        *(volatile uint32_t *)(uintptr_t)Address = Data;
        status = FLASH_WaitForLastOpt(0x00002000UL);
        FLASH->CTRL &= 0x00003FFEUL;
    }
    return status;
}
