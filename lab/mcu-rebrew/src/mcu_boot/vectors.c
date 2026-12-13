/**
 * vectors.c - Nationstech N32G455 ARM Cortex-M4F Vector Table (400 B)
 *
 * Matches Mainboard-20230831.bin (0x08000000..0x0800018f, 18 active vectors)
 * and Eboard-20231012.bin (0x08010000..0x0801018f, 12 active vectors).
 */

#include <stdint.h>

extern uint32_t _estack;

extern void Reset_Handler(void);
extern void Default_Handler(void);

extern void NMI_Handler(void);
extern void HardFault_Handler(void);
extern void MemManage_Handler(void);
extern void BusFault_Handler(void);
extern void UsageFault_Handler(void);
extern void SVC_Handler(void);
extern void DebugMon_Handler(void);
extern void SysTick_Handler(void);

/* Shared active peripheral IRQs (Mainboard + Eboard) */
extern void TIM4_IRQHandler(void);
extern void USART1_IRQHandler(void);
extern void EXTI15_10_IRQHandler(void);

#ifndef BOARD_EBOARD
/* Mainboard-only active peripheral IRQs (UART4/5 + DMA1/2) */
extern void DMA1_Channel1_IRQHandler(void);
extern void UART4_IRQHandler(void);
extern void UART5_IRQHandler(void);
extern void DMA2_Channel3_IRQHandler(void);
extern void DMA2_Channel5_IRQHandler(void);
extern void DMA1_Channel8_IRQHandler(void);
#endif

typedef void (*vector_fn)(void);

#ifdef BOARD_EBOARD
extern void ff_uart_noop(void);
#define VEC_NMI      ff_uart_noop
#define VEC_SVC      NMI_Handler
#define VEC_DEBUGMON SVC_Handler
#define VEC_TRAILER ((vector_fn)0xFFFFFFFFUL)
#else
#define VEC_NMI      NMI_Handler
#define VEC_SVC      SVC_Handler
#define VEC_DEBUGMON DebugMon_Handler
#define VEC_TRAILER ((vector_fn)0x00000000UL)
#endif

__attribute__((section(".isr_vector"), used))
const vector_fn g_pfnVectors[100] = {
    /* Cortex-M4 Core Exceptions (0..15) */
    (vector_fn)(&_estack),          /*  0: Initial Stack Pointer (0x20020000) */
    Reset_Handler,                  /*  1: Reset_Handler */
    VEC_NMI,                        /*  2: NMI_Handler */
    HardFault_Handler,              /*  3: HardFault_Handler */
    MemManage_Handler,              /*  4: MemManage_Handler */
    BusFault_Handler,               /*  5: BusFault_Handler */
    UsageFault_Handler,             /*  6: UsageFault_Handler */
    0,                              /*  7: Reserved */
    0,                              /*  8: Reserved */
    0,                              /*  9: Reserved */
    0,                              /* 10: Reserved */
    VEC_SVC,                        /* 11: SVC_Handler */
    VEC_DEBUGMON,                   /* 12: DebugMon_Handler */
    0,                              /* 13: Reserved */
    Default_Handler,                /* 14: PendSV_Handler */
    SysTick_Handler,                /* 15: SysTick_Handler */

    /* N32G45x External Interrupts (IRQ 0..81 -> vec[16..97]) */
    Default_Handler,                /* 16: IRQ  0 WWDG */
    Default_Handler,                /* 17: IRQ  1 PVD */
    Default_Handler,                /* 18: IRQ  2 TAMPER */
    Default_Handler,                /* 19: IRQ  3 RTC */
    Default_Handler,                /* 20: IRQ  4 FLASH */
    Default_Handler,                /* 21: IRQ  5 RCC */
    Default_Handler,                /* 22: IRQ  6 EXTI0 */
    Default_Handler,                /* 23: IRQ  7 EXTI1 */
    Default_Handler,                /* 24: IRQ  8 EXTI2 */
    Default_Handler,                /* 25: IRQ  9 EXTI3 */
    Default_Handler,                /* 26: IRQ 10 EXTI4 */
#ifdef BOARD_EBOARD
    Default_Handler,                /* 27: IRQ 11 DMA1_Channel1 (unused on Eboard) */
#else
    DMA1_Channel1_IRQHandler,       /* 27: IRQ 11 DMA1_Channel1 */
#endif
    Default_Handler,                /* 28: IRQ 12 DMA1_Channel2 */
    Default_Handler,                /* 29: IRQ 13 DMA1_Channel3 */
    Default_Handler,                /* 30: IRQ 14 DMA1_Channel4 */
    Default_Handler,                /* 31: IRQ 15 DMA1_Channel5 */
    Default_Handler,                /* 32: IRQ 16 DMA1_Channel6 */
    Default_Handler,                /* 33: IRQ 17 DMA1_Channel7 */
    Default_Handler,                /* 34: IRQ 18 ADC1_2 */
    Default_Handler,                /* 35: IRQ 19 USB_HP_CAN1_TX */
    Default_Handler,                /* 36: IRQ 20 USB_LP_CAN1_RX0 */
    Default_Handler,                /* 37: IRQ 21 CAN1_RX1 */
    Default_Handler,                /* 38: IRQ 22 CAN1_SCE */
    Default_Handler,                /* 39: IRQ 23 EXTI9_5 */
    Default_Handler,                /* 40: IRQ 24 TIM1_BRK */
    Default_Handler,                /* 41: IRQ 25 TIM1_UP */
    Default_Handler,                /* 42: IRQ 26 TIM1_TRG_COM */
    Default_Handler,                /* 43: IRQ 27 TIM1_CC */
    Default_Handler,                /* 44: IRQ 28 TIM2 */
    Default_Handler,                /* 45: IRQ 29 TIM3 */
    TIM4_IRQHandler,                /* 46: IRQ 30 TIM4 */
    Default_Handler,                /* 47: IRQ 31 I2C1_EV */
    Default_Handler,                /* 48: IRQ 32 I2C1_ER */
    Default_Handler,                /* 49: IRQ 33 I2C2_EV */
    Default_Handler,                /* 50: IRQ 34 I2C2_ER */
    Default_Handler,                /* 51: IRQ 35 SPI1 */
    Default_Handler,                /* 52: IRQ 36 SPI2 */
    USART1_IRQHandler,              /* 53: IRQ 37 USART1 */
    Default_Handler,                /* 54: IRQ 38 USART2 */
    Default_Handler,                /* 55: IRQ 39 USART3 */
    EXTI15_10_IRQHandler,           /* 56: IRQ 40 EXTI15_10 */
    Default_Handler,                /* 57: IRQ 41 RTCAlarm */
    Default_Handler,                /* 58: IRQ 42 USBWakeUp */
    Default_Handler,                /* 59: IRQ 43 TIM8_BRK */
    Default_Handler,                /* 60: IRQ 44 TIM8_UP */
    Default_Handler,                /* 61: IRQ 45 TIM8_TRG_COM */
    Default_Handler,                /* 62: IRQ 46 TIM8_CC */
    Default_Handler,                /* 63: IRQ 47 ADC3_4 */
    Default_Handler,                /* 64: IRQ 48 Reserved */
    Default_Handler,                /* 65: IRQ 49 SDIO */
    Default_Handler,                /* 66: IRQ 50 TIM5 */
    Default_Handler,                /* 67: IRQ 51 SPI3 */
#ifdef BOARD_EBOARD
    Default_Handler,                /* 68: IRQ 52 UART4 (unused on Eboard) */
    Default_Handler,                /* 69: IRQ 53 UART5 (unused on Eboard) */
#else
    UART4_IRQHandler,               /* 68: IRQ 52 UART4 */
    UART5_IRQHandler,               /* 69: IRQ 53 UART5 */
#endif
    Default_Handler,                /* 70: IRQ 54 TIM6 */
    Default_Handler,                /* 71: IRQ 55 TIM7 */
    Default_Handler,                /* 72: IRQ 56 DMA2_Channel1 */
    Default_Handler,                /* 73: IRQ 57 DMA2_Channel2 */
#ifdef BOARD_EBOARD
    Default_Handler,                /* 74: IRQ 58 DMA2_Channel3 (unused on Eboard) */
#else
    DMA2_Channel3_IRQHandler,       /* 74: IRQ 58 DMA2_Channel3 */
#endif
    Default_Handler,                /* 75: IRQ 59 DMA2_Channel4 */
#ifdef BOARD_EBOARD
    Default_Handler,                /* 76: IRQ 60 DMA2_Channel5 (unused on Eboard) */
#else
    DMA2_Channel5_IRQHandler,       /* 76: IRQ 60 DMA2_Channel5 */
#endif
    Default_Handler,                /* 77: IRQ 61 ETH */
    Default_Handler,                /* 78: IRQ 62 ETH_WKUP */
    Default_Handler,                /* 79: IRQ 63 CAN2_TX */
    Default_Handler,                /* 80: IRQ 64 CAN2_RX0 */
    Default_Handler,                /* 81: IRQ 65 CAN2_RX1 */
    Default_Handler,                /* 82: IRQ 66 CAN2_SCE */
    Default_Handler,                /* 83: IRQ 67 QSPI */
    Default_Handler,                /* 84: IRQ 68 DMA2_Channel6 */
    Default_Handler,                /* 85: IRQ 69 DMA2_Channel7 */
    Default_Handler,                /* 86: IRQ 70 I2C3_EV */
    Default_Handler,                /* 87: IRQ 71 I2C3_ER */
    Default_Handler,                /* 88: IRQ 72 I2C4_EV */
    Default_Handler,                /* 89: IRQ 73 I2C4_ER */
    Default_Handler,                /* 90: IRQ 74 UART6 */
    Default_Handler,                /* 91: IRQ 75 UART7 */
#ifdef BOARD_EBOARD
    Default_Handler,                /* 92: IRQ 76 DMA1_Channel8 (unused on Eboard) */
#else
    DMA1_Channel8_IRQHandler,       /* 92: IRQ 76 DMA1_Channel8 */
#endif
    Default_Handler,                /* 93: IRQ 77 DMA2_Channel8 */
    Default_Handler,                /* 94: IRQ 78 DVP */
    Default_Handler,                /* 95: IRQ 79 SAC */
    Default_Handler,                /* 96: IRQ 80 MMU */
    Default_Handler,                /* 97: IRQ 81 TSC */

    /* Trailing 8-byte alignment trailer (400 B total = 0x190) */
    VEC_TRAILER,                    /* 98 */
    VEC_TRAILER,                    /* 99 */
};
