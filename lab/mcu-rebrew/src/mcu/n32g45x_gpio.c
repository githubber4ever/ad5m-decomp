#include "n32g45x_regs.h"

/* Stock AFIO has RMP_CFG3/4/5 only (SDK AFIO_Module/reserved1). The
 * 4th word here is stock RESERVED1 reused as RMP_CFG6 by GPIO_ConfigPinRemap
 * for the 0x10000000 remap class; keep offset 0x28, do not drop it. */
typedef struct {
    volatile uint32_t ECFG;
    volatile uint32_t RMP_CFG;
    volatile uint32_t EXTI_CFG[4];
    volatile uint32_t RESERVED0;
    volatile uint32_t RMP_CFG3;
    volatile uint32_t RMP_CFG4;
    volatile uint32_t RMP_CFG5;
    volatile uint32_t RMP_CFG6;
} AFIO_FullModule;

#define AFIO_FULL ((AFIO_FullModule *)0x40010000UL)

// ADDRESS: MCU 0x08006ca8
// ADDRESS: EBOARD 0x08015ec8
void GPIO_InitPeripheral(GPIO_Module *GPIOx, GPIO_InitType *GPIO_InitStruct) {
    uint32_t currentmode = 0x00, currentpin = 0x00, pinpos = 0x00, pos = 0x00;
    uint32_t tmpreg = 0x00, pinmask = 0x00;

    currentmode = ((uint32_t)GPIO_InitStruct->GPIO_Mode) & ((uint32_t)0x0F);
    if ((((uint32_t)GPIO_InitStruct->GPIO_Mode) & ((uint32_t)0x10)) != 0x00) {
        currentmode |= (uint32_t)GPIO_InitStruct->GPIO_Speed;
    }

    if (((uint32_t)GPIO_InitStruct->Pin & ((uint32_t)0x00FF)) != 0x00) {
        tmpreg = GPIOx->PL_CFG;
        for (pinpos = 0x00; pinpos < 0x08; pinpos++) {
            pos = ((uint32_t)0x01) << pinpos;
            currentpin = (GPIO_InitStruct->Pin) & pos;
            if (currentpin == pos) {
                pos = pinpos << 2;
                pinmask = ((uint32_t)0x0F) << pos;
                tmpreg &= ~pinmask;
                tmpreg |= (currentmode << pos);
                if (GPIO_InitStruct->GPIO_Mode == 0x28) {
                    GPIOx->PBC = (((uint32_t)0x01) << pinpos);
                } else {
                    if (GPIO_InitStruct->GPIO_Mode == 0x48) {
                        GPIOx->PBSC = (((uint32_t)0x01) << pinpos);
                    }
                }
            }
        }
        GPIOx->PL_CFG = tmpreg;
    }

    if (GPIO_InitStruct->Pin > 0x00FF) {
        tmpreg = GPIOx->PH_CFG;
        for (pinpos = 0x00; pinpos < 0x08; pinpos++) {
            pos = (((uint32_t)0x01) << (pinpos + 0x08));
            currentpin = ((GPIO_InitStruct->Pin) & pos);
            if (currentpin == pos) {
                pos = pinpos << 2;
                pinmask = ((uint32_t)0x0F) << pos;
                tmpreg &= ~pinmask;
                tmpreg |= (currentmode << pos);
                if (GPIO_InitStruct->GPIO_Mode == 0x28) {
                    GPIOx->PBC = (((uint32_t)0x01) << (pinpos + 0x08));
                } else {
                    if (GPIO_InitStruct->GPIO_Mode == 0x48) {
                        GPIOx->PBSC = (((uint32_t)0x01) << (pinpos + 0x08));
                    }
                }
            }
        }
        GPIOx->PH_CFG = tmpreg;
    }
}

// ADDRESS: MCU 0x08006d68
void GPIO_ConfigPinRemap(uint32_t RmpPin, FunctionalState Cmd) {
    uint32_t tmp = 0x00, tmp1 = 0x00, tmpregister = 0x00, tmpmask = 0x00, tmp2 = 0x00;

    if ((RmpPin & 0x80000000U) == 0x80000000U) {
        tmpregister = AFIO_FULL->RMP_CFG3;
    } else if ((RmpPin & 0x40000000U) == 0x40000000U) {
        tmpregister = AFIO_FULL->RMP_CFG4;
    } else if ((RmpPin & 0x20000000U) == 0x20000000U) {
        tmpregister = AFIO_FULL->RMP_CFG5;
    } else if ((RmpPin & 0x10000000U) == 0x10000000U) {
        tmpregister = AFIO_FULL->RMP_CFG6;
    } else {
        tmpregister = AFIO_FULL->RMP_CFG;
    }

    tmpmask = (RmpPin & 0x000F0000U) >> 16;
    tmp     = RmpPin & 0x0000FFFFU;

    if ((RmpPin & 0x70300000U) == 0x00300000U) {
        tmpregister &= 0xF0FFFFFFU;
        AFIO_FULL->RMP_CFG &= 0xF0FFFFFFU;
    } else if ((RmpPin & 0x00100000U) == 0x00100000U) {
        if ((RmpPin & 0x00200000U) == 0x00200000U) {
            tmp1 = (((uint32_t)0x03) << tmpmask) << 16;
        } else {
            tmp1 = ((uint32_t)0x03) << tmpmask;
        }
        tmpregister &= ~tmp1;
        if ((RmpPin & 0x70000000U) == 0x00000000U) {
            tmpregister |= ~0xF0FFFFFFU;
        }
    } else {
        if ((RmpPin & 0x01000000U) == 0x01000000U) {
            if ((RmpPin & 0x00000004U) == 0x00000004U) {
                if ((RmpPin & 0x02000000U) == 0x02000000U) {
                    tmpregister &= ~(tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
                    if (Cmd != DISABLE) {
                        tmp2 = AFIO_FULL->RMP_CFG;
                        tmp2 |= 0x00000001U;
                        tmp2 |= ~0xF0FFFFFFU;
                        AFIO_FULL->RMP_CFG = tmp2;
                    } else {
                        tmp2 = AFIO_FULL->RMP_CFG;
                        tmp2 &= 0xFFFFFFFEU;
                        tmp2 |= ~0xF0FFFFFFU;
                        AFIO_FULL->RMP_CFG = tmp2;
                    }
                } else {
                    tmpregister &= ~(tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 &= 0xFFFFFFFEU;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                }
            } else {
                tmpregister &= ~((tmp | 0x00000004U) << (((RmpPin & 0x00200000U) >> 21) * 16));
                if (Cmd != DISABLE) {
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 |= 0x00000001U;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                } else {
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 &= 0xFFFFFFFEU;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                }
            }
        } else if ((RmpPin & 0x04000000U) == 0x04000000U) {
            if ((RmpPin & 0x00000008U) == 0x00000008U) {
                if ((RmpPin & 0x02000000U) == 0x02000000U) {
                    tmpregister &= ~(tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
                    if (Cmd != DISABLE) {
                        tmp2 = AFIO_FULL->RMP_CFG;
                        tmp2 |= 0x00000008U;
                        tmp2 |= ~0xF0FFFFFFU;
                        AFIO_FULL->RMP_CFG = tmp2;
                    } else {
                        tmp2 = AFIO_FULL->RMP_CFG;
                        tmp2 &= 0xFFFFFFF7U;
                        tmp2 |= ~0xF0FFFFFFU;
                        AFIO_FULL->RMP_CFG = tmp2;
                    }
                } else {
                    tmpregister &= ~(tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 &= 0xFFFFFFF7U;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                }
            } else {
                tmpregister &= ~((tmp | 0x00000008U) << (((RmpPin & 0x00200000U) >> 21) * 16));
                if (Cmd != DISABLE) {
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 |= 0x00000008U;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                } else {
                    tmp2 = AFIO_FULL->RMP_CFG;
                    tmp2 &= 0xFFFFFFF7U;
                    tmp2 |= ~0xF0FFFFFFU;
                    AFIO_FULL->RMP_CFG = tmp2;
                }
            }
        } else {
            tmpregister &= ~(tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
            if ((RmpPin & 0x70000000U) == 0x00000000U) {
                tmpregister |= ~0xF0FFFFFFU;
            }
        }
    }

    if (Cmd != DISABLE) {
        tmpregister |= (tmp << (((RmpPin & 0x00200000U) >> 21) * 16));
    }

    if ((RmpPin & 0x80000000U) == 0x80000000U) {
        AFIO_FULL->RMP_CFG3 = tmpregister;
    } else if ((RmpPin & 0x40000000U) == 0x40000000U) {
        AFIO_FULL->RMP_CFG4 = tmpregister;
    } else if ((RmpPin & 0x20000000U) == 0x20000000U) {
        AFIO_FULL->RMP_CFG5 = tmpregister;
    } else if ((RmpPin & 0x10000000U) == 0x10000000U) {
        AFIO_FULL->RMP_CFG6 = tmpregister;
    } else {
        AFIO_FULL->RMP_CFG = tmpregister;
    }
}

// ADDRESS: MCU 0x08006ee0
void GPIO_ConfigEXTILine(uint8_t PortSource, uint8_t PinSource) {
    uint32_t tmp = 0x00;

    tmp = ((uint32_t)0x0F) << (0x04 * (PinSource & (uint8_t)0x03));
    AFIO->EXTI_CFG[PinSource >> 0x02] &= ~tmp;
    AFIO->EXTI_CFG[PinSource >> 0x02] |= (((uint32_t)PortSource) << (0x04 * (PinSource & (uint8_t)0x03)));
}

#ifdef BOARD_EBOARD
// ADDRESS: EBOARD 0x08015f88
void GPIO_SetBits(GPIO_Module *GPIOx, uint16_t Pin) {
    GPIOx->PBSC = Pin;
}

// ADDRESS: EBOARD 0x08015f8c
void GPIO_ResetBits(GPIO_Module *GPIOx, uint16_t Pin) {
    GPIOx->PBC = Pin;
}
#endif
