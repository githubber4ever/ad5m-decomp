#include "n32g45x_regs.h"

typedef struct {
    volatile uint32_t CTRL1;      /* 0x00 */
    volatile uint32_t CTRL2;      /* 0x04 */
    volatile uint32_t SMCTRL;     /* 0x08 */
    volatile uint16_t DINTEN;     /* 0x0C */
    uint16_t RESERVED0;
    volatile uint32_t STS;        /* 0x10 */
    volatile uint16_t EVTGEN;     /* 0x14 */
    uint16_t RESERVED1;
    volatile uint32_t CCMOD1;     /* 0x18 */
    volatile uint32_t CCMOD2;     /* 0x1C */
    volatile uint32_t CCEN;       /* 0x20 */
    volatile uint16_t CNT;        /* 0x24 */
    uint16_t RESERVED2;
    volatile uint16_t PSC;        /* 0x28 */
    uint16_t RESERVED3;
    volatile uint16_t AR;         /* 0x2C */
    uint16_t RESERVED4;
    volatile uint16_t REPCNT;     /* 0x30 */
    uint16_t RESERVED5;
} TIM_FullModule;

typedef struct {
    uint16_t Prescaler;
    uint16_t CntMode;
    uint16_t Period;
    uint16_t ClkDiv;
    uint8_t RepetCnt;
    uint8_t CapCh1FromCompEn;
    uint8_t CapCh2FromCompEn;
    uint8_t CapCh3FromCompEn;
    uint8_t CapCh4FromCompEn;
    uint8_t CapEtrFromCompEn;
    uint8_t CapEtrSelFromTscEn;
} TIM_TimeBaseInitType;

#define TIM1_PTR ((TIM_FullModule *)0x40012C00UL)
#define TIM2_PTR ((TIM_FullModule *)0x40000000UL)
#define TIM3_PTR ((TIM_FullModule *)0x40000400UL)
#define TIM4_PTR ((TIM_FullModule *)0x40000800UL)
#define TIM5_PTR ((TIM_FullModule *)0x40000C00UL)
#define TIM6_PTR ((TIM_FullModule *)0x40001000UL)
#define TIM7_PTR ((TIM_FullModule *)0x40001400UL)
#define TIM8_PTR ((TIM_FullModule *)0x40013400UL)

// ADDRESS: MCU 0x08007414
// ADDRESS: EBOARD 0x080161dc
void TIM_InitTimeBase(TIM_FullModule *TIMx, TIM_TimeBaseInitType *TIM_TimeBaseInitStruct) {
    uint32_t tmpctrl1 = 0;
    uint32_t tmpctrl2 = 0;

    tmpctrl1 = TIMx->CTRL1;

    if ((TIMx == TIM1_PTR) || (TIMx == TIM8_PTR) || (TIMx == TIM2_PTR) || (TIMx == TIM3_PTR) || (TIMx == TIM4_PTR) || (TIMx == TIM5_PTR)) {
        tmpctrl1 &= (uint32_t)(~((uint32_t)(0x0010U | 0x0060U)));
        tmpctrl1 |= (uint32_t)TIM_TimeBaseInitStruct->CntMode;
    }

    if ((TIMx != TIM6_PTR) && (TIMx != TIM7_PTR)) {
        tmpctrl1 &= (uint32_t)(~((uint32_t)0x0300U));
        tmpctrl1 |= (uint32_t)TIM_TimeBaseInitStruct->ClkDiv;
    }

    TIMx->CTRL1 = tmpctrl1;
    TIMx->AR = TIM_TimeBaseInitStruct->Period;
    TIMx->PSC = TIM_TimeBaseInitStruct->Prescaler;

    if ((TIMx == TIM1_PTR) || (TIMx == TIM8_PTR)) {
        TIMx->REPCNT = TIM_TimeBaseInitStruct->RepetCnt;
    }

    TIMx->EVTGEN = 0x0001U;

    tmpctrl1 = TIMx->CTRL1;
    if ((TIMx == TIM1_PTR) || (TIMx == TIM8_PTR) || (TIMx == TIM2_PTR) || (TIMx == TIM3_PTR) || (TIMx == TIM4_PTR) || (TIMx == TIM5_PTR)) {
        if (TIM_TimeBaseInitStruct->CapCh1FromCompEn) {
            tmpctrl1 |= (0x01U << 11);
        } else {
            tmpctrl1 &= ~(0x01U << 11);
        }
    }
    if ((TIMx == TIM2_PTR) || (TIMx == TIM3_PTR) || (TIMx == TIM4_PTR) || (TIMx == TIM5_PTR)) {
        if (TIM_TimeBaseInitStruct->CapCh2FromCompEn) {
            tmpctrl1 |= (0x01U << 12);
        } else {
            tmpctrl1 &= ~(0x01U << 12);
        }
        if (TIM_TimeBaseInitStruct->CapCh3FromCompEn) {
            tmpctrl1 |= (0x01U << 13);
        } else {
            tmpctrl1 &= ~(0x01U << 13);
        }
    }
    if ((TIMx == TIM2_PTR) || (TIMx == TIM3_PTR) || (TIMx == TIM4_PTR)) {
        if (TIM_TimeBaseInitStruct->CapCh4FromCompEn) {
            tmpctrl1 |= (0x01U << 14);
        } else {
            tmpctrl1 &= ~(0x01U << 14);
        }
    }
    if ((TIMx == TIM1_PTR) || (TIMx == TIM8_PTR) || (TIMx == TIM2_PTR) || (TIMx == TIM3_PTR) || (TIMx == TIM4_PTR)) {
        if (TIM_TimeBaseInitStruct->CapEtrFromCompEn) {
            tmpctrl1 |= (0x01U << 15);
        } else {
            tmpctrl1 &= ~(0x01U << 15);
        }
    }
    TIMx->CTRL1 = tmpctrl1;

    tmpctrl2 = TIMx->CTRL2;
    if ((TIMx == TIM2_PTR) || (TIMx == TIM4_PTR)) {
        if (TIM_TimeBaseInitStruct->CapEtrSelFromTscEn) {
            tmpctrl2 |= (0x01U << 8);
        } else {
            tmpctrl2 &= ~(0x01U << 8);
        }
    }
    TIMx->CTRL2 = tmpctrl2;
}

// ADDRESS: MCU 0x080075c8
// ADDRESS: EBOARD 0x08016390
void TIM_Enable(TIM_Module *TIMx, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        TIMx->CTRL1 |= 0x0001U;
    } else {
        TIMx->CTRL1 &= ~0x0001U;
    }
}

// ADDRESS: MCU 0x080075dc
// ADDRESS: EBOARD 0x080163a4
void TIM_ConfigInt(TIM_Module *TIMx, uint16_t TIM_IT, FunctionalState Cmd) {
    if (Cmd != DISABLE) {
        TIMx->DINTEN |= TIM_IT;
    } else {
        TIMx->DINTEN &= (uint16_t)~TIM_IT;
    }
}

// ADDRESS: MCU 0x080075f0
// ADDRESS: EBOARD 0x080163b8
/* Nationstech N32G45x StdPeriph SDK (22 B, LIBRARY) */
INTStatus TIM_GetIntStatus(TIM_Module *TIMx, uint32_t TIM_IT) {
    uint32_t itstatus = TIMx->STS & TIM_IT;
    uint16_t itenable = TIMx->DINTEN & TIM_IT;
    if ((itstatus != 0) && (itenable != 0)) {
        return SET;
    }
    return RESET;
}

// ADDRESS: MCU 0x08007608
// ADDRESS: EBOARD 0x080163d0
void TIM_ClrIntPendingBit(TIM_Module *TIMx, uint16_t TIM_IT) {
    TIMx->STS &= ~TIM_IT;
}
