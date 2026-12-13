#include "n32g45x_regs.h"

typedef struct {
    volatile uint32_t CHCFG;      /* 0x00 */
    volatile uint32_t TXNUM;      /* 0x04 */
    volatile uint32_t PADDR;      /* 0x08 */
    volatile uint32_t MADDR;      /* 0x0C */
} DMA_ChannelType;

typedef struct {
    volatile uint32_t INTSTS;     /* 0x00 */
    volatile uint32_t INTCLR;     /* 0x04 */
} DMA_Module;

void BKP_WriteBkpData(uint16_t BKP_Dat, uint16_t Data) {
    volatile uint32_t tmp = 0;
    tmp = 0x40006C00UL;
    tmp += BKP_Dat;
    *(volatile uint32_t *)tmp = Data;
}

void DMA_EnableChannel(DMA_ChannelType *DMAyChx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        DMAyChx->CHCFG |= 0x00000001UL;
    } else {
        DMAyChx->CHCFG &= (uint16_t)~0x0001U;
    }
}

void DMA_ConfigInt(DMA_ChannelType *DMAyChx, uint32_t DMAInt, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        DMAyChx->CHCFG |= DMAInt;
    } else {
        DMAyChx->CHCFG &= ~DMAInt;
    }
}

void DMA_SetCurrDataCounter(DMA_ChannelType *DMAyChx, uint16_t DataNumber) {
    DMAyChx->TXNUM = DataNumber;
}

uint16_t DMA_GetCurrDataCounter(DMA_ChannelType *DMAyChx) {
    return (uint16_t)(DMAyChx->TXNUM);
}

void DMA_ClearFlag(uint32_t DMAFlag, DMA_Module *DMAy) {
    DMAy->INTCLR = DMAFlag;
}
