/*
 * n32g45x_sdk_v1.c - Nationstech N32G45x StdPeriph SDK v1.x overrides
 *
 * The stock AD5M Pro Eboard IAP bootloader was built against N32G45x SDK v1.x
 * (2020/2021), which differs slightly from the v2.2 SDK in third_party/n32g45x-sdk
 * in 9 functions:
 *   - DMA_DeInit          (0x08000890): uses |= on INTCLR instead of =
 *   - FLASH_ClearFlag     (0x08000ac0): uses |= on FLASH->STS instead of =
 *   - FLASH_EraseOnePage  (0x08000ad0): v1.x sequence (no OBPG check)
 *   - FLASH_ProgramWord   (0x08000b88): v1.x sequence with alignment check
 *   - FLASH_WaitForLastOpt(0x08000bfc): v1.x busy-wait loop
 *   - SetSysClock         (0x08000f38): 72 MHz HSE/2 * 12 PLL setup
 *   - SystemInit          (0x08001094): v1.x init (FPU CPACR + PWR + FLASH->AC)
 *   - TIM_ClrIntPendingBit(0x0800117c): uses &= ~TIM_IT instead of = ~TIM_IT
 *   - USART_Init          (0x080013d8): v1.x 32-bit baud-rate formula
 */

#include "n32g45x.h"

#define DMA1_CH1_INT_MASK ((uint32_t)0x0000000FU)
#define DMA1_CH2_INT_MASK ((uint32_t)0x000000F0U)
#define DMA1_CH3_INT_MASK ((uint32_t)0x00000F00U)
#define DMA1_CH4_INT_MASK ((uint32_t)0x0000F000U)
#define DMA1_CH5_INT_MASK ((uint32_t)0x000F0000U)
#define DMA1_CH6_INT_MASK ((uint32_t)0x00F00000U)
#define DMA1_CH7_INT_MASK ((uint32_t)0x0F000000U)
#define DMA1_CH8_INT_MASK ((uint32_t)0xF0000000U)

#define DMA2_CH1_INT_MASK ((uint32_t)0x0000000FU)
#define DMA2_CH2_INT_MASK ((uint32_t)0x000000F0U)
#define DMA2_CH3_INT_MASK ((uint32_t)0x00000F00U)
#define DMA2_CH4_INT_MASK ((uint32_t)0x0000F000U)
#define DMA2_CH5_INT_MASK ((uint32_t)0x000F0000U)
#define DMA2_CH6_INT_MASK ((uint32_t)0x00F00000U)
#define DMA2_CH7_INT_MASK ((uint32_t)0x0F000000U)
#define DMA2_CH8_INT_MASK ((uint32_t)0xF0000000U)

#define EraseTimeout      ((uint32_t)0x000B0000U)
#define ProgramTimeout    ((uint32_t)0x00002000U)

uint32_t SystemCoreClock = 72000000U; /* 72 MHz system clock (12 MHz HSE / 2 * 12) */

/** @brief Reset a DMA1/DMA2 channel and clear its interrupt flags (SDK v1.x |=). */
// ADDRESS: IAP 0x08000890
void DMA_DeInit(DMA_ChannelType *DMAyChx) {
    DMAyChx->CHCFG &= (uint16_t)(~DMA_CHCFG1_CHEN);
    DMAyChx->CHCFG = 0;
    DMAyChx->TXNUM = 0;
    DMAyChx->PADDR = 0;
    DMAyChx->MADDR = 0;

    if (DMAyChx == DMA1_CH1) {
        DMA1->INTCLR |= DMA1_CH1_INT_MASK;
    } else if (DMAyChx == DMA1_CH2) {
        DMA1->INTCLR |= DMA1_CH2_INT_MASK;
    } else if (DMAyChx == DMA1_CH3) {
        DMA1->INTCLR |= DMA1_CH3_INT_MASK;
    } else if (DMAyChx == DMA1_CH4) {
        DMA1->INTCLR |= DMA1_CH4_INT_MASK;
    } else if (DMAyChx == DMA1_CH5) {
        DMA1->INTCLR |= DMA1_CH5_INT_MASK;
    } else if (DMAyChx == DMA1_CH6) {
        DMA1->INTCLR |= DMA1_CH6_INT_MASK;
    } else if (DMAyChx == DMA1_CH7) {
        DMA1->INTCLR |= DMA1_CH7_INT_MASK;
    } else if (DMAyChx == DMA1_CH8) {
        DMA1->INTCLR |= DMA1_CH8_INT_MASK;
    } else if (DMAyChx == DMA2_CH1) {
        DMA2->INTCLR |= DMA2_CH1_INT_MASK;
    } else if (DMAyChx == DMA2_CH2) {
        DMA2->INTCLR |= DMA2_CH2_INT_MASK;
    } else if (DMAyChx == DMA2_CH3) {
        DMA2->INTCLR |= DMA2_CH3_INT_MASK;
    } else if (DMAyChx == DMA2_CH4) {
        DMA2->INTCLR |= DMA2_CH4_INT_MASK;
    } else if (DMAyChx == DMA2_CH5) {
        DMA2->INTCLR |= DMA2_CH5_INT_MASK;
    } else if (DMAyChx == DMA2_CH6) {
        DMA2->INTCLR |= DMA2_CH6_INT_MASK;
    } else if (DMAyChx == DMA2_CH7) {
        DMA2->INTCLR |= DMA2_CH7_INT_MASK;
    } else if (DMAyChx == DMA2_CH8) {
        DMA2->INTCLR |= DMA2_CH8_INT_MASK;
    }
}

/** @brief Clear pending FLASH status flags (SDK v1.x uses |= on FLASH->STS). */
// ADDRESS: IAP 0x08000ac0
void FLASH_ClearFlag(uint32_t FLASH_FLAG) {
    FLASH->STS |= FLASH_FLAG;
}

/** @brief Read current FLASH controller status register. */
FLASH_STS FLASH_GetSTS(void) {
    FLASH_STS flashstatus = FLASH_COMPL;

    if ((FLASH->STS & FLASH_FLAG_BUSY) == FLASH_FLAG_BUSY) {
        flashstatus = FLASH_BUSY;
    } else if ((FLASH->STS & FLASH_FLAG_PGERR) != 0) {
        flashstatus = FLASH_ERR_PG;
    } else if ((FLASH->STS & FLASH_FLAG_PVERR) != 0) {
        flashstatus = FLASH_ERR_PV;
    } else if ((FLASH->STS & FLASH_FLAG_WRPERR) != 0) {
        flashstatus = FLASH_ERR_WRP;
    } else if ((FLASH->STS & FLASH_FLAG_EVERR) != 0) {
        flashstatus = FLASH_ERR_EV;
    } else {
        flashstatus = FLASH_COMPL;
    }
    return flashstatus;
}

/** @brief Erase a single 2-KiB flash page at @p Page_Address (SDK v1.x). */
// ADDRESS: IAP 0x08000ad0
FLASH_STS FLASH_EraseOnePage(uint32_t Page_Address) {
    FLASH_STS status = FLASH_COMPL;

    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR |
                    FLASH_FLAG_EVERR | FLASH_FLAG_PVERR);
    status = FLASH_WaitForLastOpt(EraseTimeout);
    if (status == FLASH_COMPL) {
        FLASH->CTRL |= FLASH_CTRL_PER;
        FLASH->ADD = Page_Address;
        FLASH->CTRL |= FLASH_CTRL_START;
        status = FLASH_WaitForLastOpt(EraseTimeout);
        FLASH->CTRL &= (~FLASH_CTRL_PER) & 0x3FFFU;
    }
    return status;
}

/** @brief Program a 32-bit word at 4-byte-aligned flash @p Address (SDK v1.x). */
// ADDRESS: IAP 0x08000b88
FLASH_STS FLASH_ProgramWord(uint32_t Address, uint32_t Data) {
    FLASH_STS status = FLASH_COMPL;
    __IO uint32_t tmp = 0;

    if ((Address & 0x03U) != 0) {
        status = FLASH_ERR_ADD;
        return status;
    }
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR |
                    FLASH_FLAG_EVERR | FLASH_FLAG_PVERR);
    status = FLASH_WaitForLastOpt(ProgramTimeout);
    if (status == FLASH_COMPL) {
        FLASH->CTRL |= FLASH_CTRL_PG;
        *(__IO uint32_t *)Address = Data;
        status = FLASH_WaitForLastOpt(ProgramTimeout);
        FLASH->CTRL &= (~FLASH_CTRL_PG) & 0x3FFFU;
    }
    return status;
}

/** @brief Poll FLASH_GetSTS() until no longer busy or @p Timeout expires. */
// ADDRESS: IAP 0x08000bfc
FLASH_STS FLASH_WaitForLastOpt(uint32_t Timeout) {
    FLASH_STS status = FLASH_COMPL;

    status = FLASH_GetSTS();
    while ((status == FLASH_BUSY) && (Timeout != 0x00U)) {
        status = FLASH_GetSTS();
        Timeout--;
    }
    if (Timeout == 0x00U) {
        status = FLASH_TIMEOUT;
    }
    return status;
}

/** @brief Lock the FLASH control register. */
void FLASH_Lock(void) {
    FLASH->CTRL |= FLASH_CTRL_LOCK;
}

/** @brief Unlock the FLASH control register using standard FPEC key sequence. */
void FLASH_Unlock(void) {
    FLASH->KEY = 0x45670123U;
    FLASH->KEY = 0xCDEF89ABU;
}

/**
 * @brief Configure PLL from 12 MHz HSE (HSE/2 * 12 = 72 MHz SYSCLK),
 *        2 flash wait states, AHB=72 MHz, APB2=72 MHz, APB1=36 MHz.
 */
// ADDRESS: IAP 0x08000f38
static void SetSysClock(void) {
    uint32_t rcc_cfgr = 0;
    uint32_t hse_status = 0;
    uint32_t startup_counter = 0;

    RCC->CTRL |= RCC_CTRL_HSEEN;
    do {
        hse_status = (RCC->CTRL & RCC_CTRL_HSERDF) >> 17;
        startup_counter++;
    } while ((hse_status == 0) && (startup_counter != 0x8000U));

    hse_status = (RCC->CTRL & RCC_CTRL_HSERDF) >> 17;
    if (hse_status == 0) {
        SystemCoreClock = 8000000U;
        return;
    }

    FLASH->AC &= ~(uint32_t)0x03U;
    FLASH->AC |= FLASH_AC_LATENCY_2;

    RCC->CFG |= RCC_CFG_AHBPRES_DIV1;
    RCC->CFG |= RCC_CFG_APB2PRES_DIV1;
    RCC->CFG |= RCC_CFG_APB1PRES_DIV2;

    RCC->CFG &= (uint32_t)0xF7C0FFFFU;
    rcc_cfgr = RCC->CFG;
    rcc_cfgr |= RCC_CFG_PLLSRC;
    rcc_cfgr |= RCC_CFG_PLLHSEPRES;
    rcc_cfgr |= 0x00280000U; /* PLLMUL = 12 */
    RCC->CFG = rcc_cfgr;

    RCC->CTRL |= RCC_CTRL_PLLEN;
    while ((RCC->CTRL & RCC_CTRL_PLLRDF) == 0) {
    }

    RCC->CFG &= ~RCC_CFG_SCLKSW;
    RCC->CFG |= RCC_CFG_SCLKSW_PLL;
    while ((RCC->CFG & RCC_CFG_SCLKSTS) != RCC_CFG_SCLKSTS_PLL) {
    }
}

/**
 * @brief Early CMSIS system initialization called from startup_n32g45x.s:
 *        enables Cortex-M4 FPU, resets RCC, configures PWR->CTRL3 + FLASH->AC,
 *        switches SYSCLK to 72 MHz PLL, and sets SCB->VTOR = FLASH_BASE.
 */
// ADDRESS: IAP 0x08001094
void SystemInit(void) {
    SCB->CPACR |= ((3UL << 10 * 2) | (3UL << 11 * 2));

    RCC->CTRL |= (uint32_t)0x00000001U;
    RCC->CFG &= (uint32_t)0xF8FFC000U;
    RCC->CTRL &= (uint32_t)0xFEF6FFFFU;
    RCC->CTRL &= (uint32_t)0xFFFBFFFFU;
    RCC->CFG &= (uint32_t)0xF700FFFFU;
    RCC->CFG2 = 0x00000000U;
    RCC->CFG3 = 0x00000000U;
    RCC->CLKINT = 0x009F0000U;

    RCC->APB1PCLKEN |= RCC_APB1PCLKEN_PWREN;
    PWR->CTRL3 |= 0x00000001U;
    RCC->APB1PCLKEN &= ~RCC_APB1PCLKEN_PWREN;

    FLASH->AC |= (uint32_t)0x00000090U;

    SetSysClock();

    SCB->VTOR = FLASH_BASE;
}

/** @brief Clear TIM interrupt pending bit (SDK v1.x uses &= ~TIM_IT). */
// ADDRESS: IAP 0x0800117c
void TIM_ClrIntPendingBit(TIM_Module *TIMx, uint32_t TIM_IT) {
    TIMx->STS &= (uint32_t)~TIM_IT;
}

/** @brief Initialize USART framing, flow control, and 32-bit BRCF baud divider (SDK v1.x). */
// ADDRESS: IAP 0x080013d8
void USART_Init(USART_Module *USARTx, USART_InitType *USART_InitStruct) {
    uint32_t tmpregister = 0x00, apbclock = 0x00;
    uint32_t integerdivider = 0x00;
    uint32_t fractionaldivider = 0x00;
    uint32_t usartxbase = 0;
    RCC_ClocksType RCC_ClocksStatus;

    if (USART_InitStruct->HardwareFlowControl != USART_HFCTRL_NONE) {
        assert_param(IS_USART_123_PERIPH(USARTx));
    }

    usartxbase = (uint32_t)USARTx;

    tmpregister = USARTx->CTRL2;
    tmpregister &= (uint16_t)0xCFFFU;
    tmpregister |= (uint32_t)USART_InitStruct->StopBits;
    USARTx->CTRL2 = (uint16_t)tmpregister;

    tmpregister = USARTx->CTRL1;
    tmpregister &= (uint16_t)0xE9F3U;
    tmpregister |= (uint32_t)USART_InitStruct->WordLength | USART_InitStruct->Parity |
                   USART_InitStruct->Mode;
    USARTx->CTRL1 = (uint16_t)tmpregister;

    tmpregister = USARTx->CTRL3;
    tmpregister &= (uint16_t)0xFCFFU;
    tmpregister |= USART_InitStruct->HardwareFlowControl;
    USARTx->CTRL3 = (uint16_t)tmpregister;

    RCC_GetClocksFreqValue(&RCC_ClocksStatus);
    if ((usartxbase == USART1_BASE) || (usartxbase == UART6_BASE) || (usartxbase == UART7_BASE)) {
        apbclock = RCC_ClocksStatus.Pclk2Freq;
    } else {
        apbclock = RCC_ClocksStatus.Pclk1Freq;
    }

    integerdivider = ((25 * apbclock) / (4 * (USART_InitStruct->BaudRate)));
    tmpregister = (integerdivider / 100) << 4;
    fractionaldivider = integerdivider - (100 * (tmpregister >> 4));
    tmpregister |= ((((fractionaldivider * 16) + 50) / 100)) & ((uint8_t)0x0F);

    USARTx->BRCF = (uint16_t)tmpregister;
}
