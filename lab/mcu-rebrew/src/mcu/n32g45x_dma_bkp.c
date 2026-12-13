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

// ADDRESS: MCU 0x08007854
// ADDRESS: EBOARD 0x0801661c
void BKP_WriteBkpData(uint16_t BKP_Dat, uint16_t Data) {
    volatile uint32_t tmp = 0;
    tmp = 0x40006C00UL;
    tmp += BKP_Dat;
    *(volatile uint32_t *)tmp = Data;
}

typedef struct {
    uint32_t PeriphAddr;
    uint32_t MemAddr;
    uint32_t Direction;
    uint32_t BufSize;
    uint32_t PeriphInc;
    uint32_t DMA_MemoryInc;
    uint32_t PeriphDataSize;
    uint32_t MemDataSize;
    uint32_t CircularMode;
    uint32_t Priority;
    uint32_t Mem2Mem;
} DMA_InitType;

#define DMA1_PTR     ((DMA_Module *)0x40020000UL)
#define DMA2_PTR     ((DMA_Module *)0x40020400UL)
#define DMA1_CH1_PTR ((DMA_ChannelType *)0x40020008UL)
#define DMA1_CH2_PTR ((DMA_ChannelType *)0x4002001CUL)
#define DMA1_CH3_PTR ((DMA_ChannelType *)0x40020030UL)
#define DMA1_CH4_PTR ((DMA_ChannelType *)0x40020044UL)
#define DMA1_CH5_PTR ((DMA_ChannelType *)0x40020058UL)
#define DMA1_CH6_PTR ((DMA_ChannelType *)0x4002006CUL)
#define DMA1_CH7_PTR ((DMA_ChannelType *)0x40020080UL)
#define DMA1_CH8_PTR ((DMA_ChannelType *)0x40020094UL)
#define DMA2_CH1_PTR ((DMA_ChannelType *)0x40020408UL)
#define DMA2_CH2_PTR ((DMA_ChannelType *)0x4002041CUL)
#define DMA2_CH3_PTR ((DMA_ChannelType *)0x40020430UL)
#define DMA2_CH4_PTR ((DMA_ChannelType *)0x40020444UL)
#define DMA2_CH5_PTR ((DMA_ChannelType *)0x40020458UL)
#define DMA2_CH6_PTR ((DMA_ChannelType *)0x4002046CUL)
#define DMA2_CH7_PTR ((DMA_ChannelType *)0x40020480UL)
#define DMA2_CH8_PTR ((DMA_ChannelType *)0x40020494UL)

// ADDRESS: MCU 0x08007870
void DMA_DeInit(DMA_ChannelType *DMAyChx) {
    DMAyChx->CHCFG &= (uint16_t)(~0x0001U);
    DMAyChx->CHCFG = 0;
    DMAyChx->TXNUM = 0;
    DMAyChx->PADDR = 0;
    DMAyChx->MADDR = 0;

    if (DMAyChx == DMA1_CH1_PTR) {
        DMA1_PTR->INTCLR |= 0x0000000FUL;
    } else if (DMAyChx == DMA1_CH2_PTR) {
        DMA1_PTR->INTCLR |= 0x000000F0UL;
    } else if (DMAyChx == DMA1_CH3_PTR) {
        DMA1_PTR->INTCLR |= 0x00000F00UL;
    } else if (DMAyChx == DMA1_CH4_PTR) {
        DMA1_PTR->INTCLR |= 0x0000F000UL;
    } else if (DMAyChx == DMA1_CH5_PTR) {
        DMA1_PTR->INTCLR |= 0x000F0000UL;
    } else if (DMAyChx == DMA1_CH6_PTR) {
        DMA1_PTR->INTCLR |= 0x00F00000UL;
    } else if (DMAyChx == DMA1_CH7_PTR) {
        DMA1_PTR->INTCLR |= 0x0F000000UL;
    } else if (DMAyChx == DMA1_CH8_PTR) {
        DMA1_PTR->INTCLR |= 0xF0000000UL;
    } else if (DMAyChx == DMA2_CH1_PTR) {
        DMA2_PTR->INTCLR |= 0x0000000FUL;
    } else if (DMAyChx == DMA2_CH2_PTR) {
        DMA2_PTR->INTCLR |= 0x000000F0UL;
    } else if (DMAyChx == DMA2_CH3_PTR) {
        DMA2_PTR->INTCLR |= 0x00000F00UL;
    } else if (DMAyChx == DMA2_CH4_PTR) {
        DMA2_PTR->INTCLR |= 0x0000F000UL;
    } else if (DMAyChx == DMA2_CH5_PTR) {
        DMA2_PTR->INTCLR |= 0x000F0000UL;
    } else if (DMAyChx == DMA2_CH6_PTR) {
        DMA2_PTR->INTCLR |= 0x00F00000UL;
    } else if (DMAyChx == DMA2_CH7_PTR) {
        DMA2_PTR->INTCLR |= 0x0F000000UL;
    } else if (DMAyChx == DMA2_CH8_PTR) {
        DMA2_PTR->INTCLR |= 0xF0000000UL;
    }
}

// ADDRESS: MCU 0x080079f0
void DMA_Init(DMA_ChannelType *DMAyChx, DMA_InitType *DMA_InitParam) {
    uint32_t tmpregister = 0;

    tmpregister = DMAyChx->CHCFG;
    tmpregister &= 0xFFFF800FUL;
    tmpregister |= DMA_InitParam->Direction | DMA_InitParam->CircularMode | DMA_InitParam->PeriphInc |
                   DMA_InitParam->DMA_MemoryInc | DMA_InitParam->PeriphDataSize | DMA_InitParam->MemDataSize |
                   DMA_InitParam->Priority | DMA_InitParam->Mem2Mem;
    DMAyChx->CHCFG = tmpregister;

    DMAyChx->TXNUM = DMA_InitParam->BufSize;
    DMAyChx->PADDR = DMA_InitParam->PeriphAddr;
    DMAyChx->MADDR = DMA_InitParam->MemAddr;
}

// ADDRESS: MCU 0x08007a30
void DMA_EnableChannel(DMA_ChannelType *DMAyChx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        DMAyChx->CHCFG |= 0x00000001UL;
    } else {
        DMAyChx->CHCFG &= (uint16_t)~0x0001U;
    }
}

// ADDRESS: MCU 0x08007a48
void DMA_ConfigInt(DMA_ChannelType *DMAyChx, uint32_t DMAInt, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        DMAyChx->CHCFG |= DMAInt;
    } else {
        DMAyChx->CHCFG &= ~DMAInt;
    }
}

// ADDRESS: MCU 0x08007a5c
void DMA_SetCurrDataCounter(DMA_ChannelType *DMAyChx, uint16_t DataNumber) {
    DMAyChx->TXNUM = DataNumber;
}

// ADDRESS: MCU 0x08007a60
uint16_t DMA_GetCurrDataCounter(DMA_ChannelType *DMAyChx) {
    return (uint16_t)(DMAyChx->TXNUM);
}

// ADDRESS: MCU 0x08007a68
FlagStatus DMA_GetFlagStatus(uint32_t DMAyFlag, DMA_Module *DMAy) {
    uint32_t flag = DMAyFlag;
    uint32_t tmpreg = DMAy->INTSTS;
    return (FlagStatus)((flag & tmpreg) != 0);
}

// ADDRESS: MCU 0x08007a74
void DMA_ClearFlag(uint32_t DMAFlag, DMA_Module *DMAy) {
    DMAy->INTCLR = DMAFlag;
}
