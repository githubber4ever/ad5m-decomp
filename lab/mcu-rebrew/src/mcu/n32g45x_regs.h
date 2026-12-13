#ifndef N32G45X_REGS_H
#define N32G45X_REGS_H

#include <stdint.h>

typedef enum {
    DISABLE = 0,
    ENABLE = !DISABLE
} FunctionalState;

typedef enum {
    RESET = 0,
    SET = !RESET
} FlagStatus, INTStatus;

typedef enum {
    FLASH_BUSY = 1,
    FLASH_RESERVED_PG = 2,
    FLASH_ERR_PG = 3,
    FLASH_ERR_PV = 4,
    FLASH_ERR_WRP = 5,
    FLASH_COMPL = 6,
    FLASH_ERR_EV = 7,
    FLASH_ERR_ADD = 9,
    FLASH_TIMEOUT = 10
} FLASH_STS;

typedef struct {
    volatile uint32_t PL_CFG;     /* 0x00 */
    volatile uint32_t PH_CFG;     /* 0x04 */
    volatile uint32_t PID;        /* 0x08 */
    volatile uint32_t POD;        /* 0x0C */
    volatile uint32_t PBSC;       /* 0x10 */
    volatile uint32_t PBC;        /* 0x14 */
    volatile uint32_t PLOCK_CFG;  /* 0x18 */
} GPIO_Module;

typedef struct {
    uint16_t Pin;
    uint8_t GPIO_Speed;
    uint8_t GPIO_Mode;
} GPIO_InitType;

typedef struct {
    volatile uint32_t ECFG;       /* 0x00 */
    volatile uint32_t RMP_CFG;    /* 0x04 */
    volatile uint32_t EXTI_CFG[4];/* 0x08..0x14 */
    volatile uint32_t RESERVED0;  /* 0x18 */
    volatile uint32_t RMP_CFG3;   /* 0x1C */
    volatile uint32_t RMP_CFG4;   /* 0x20 */
    volatile uint32_t RMP_CFG5;   /* 0x24 */
} AFIO_Module;

typedef struct {
    volatile uint32_t CTRL;       /* 0x00 */
    volatile uint32_t CFG;        /* 0x04 */
    volatile uint32_t CLKINT;     /* 0x08 */
    volatile uint32_t APB2PRST;   /* 0x0C */
    volatile uint32_t APB1PRST;   /* 0x10 */
    volatile uint32_t AHBPCLKEN;  /* 0x14 */
    volatile uint32_t APB2PCLKEN; /* 0x18 */
    volatile uint32_t APB1PCLKEN; /* 0x1C */
    volatile uint32_t BDCTRL;     /* 0x20 */
    volatile uint32_t CTRLSTS;    /* 0x24 */
    volatile uint32_t AHBPRST;    /* 0x28 */
    volatile uint32_t CFG2;       /* 0x2C */
    volatile uint32_t CFG3;       /* 0x30 */
} RCC_Module;

typedef struct {
    volatile uint16_t STS;        /* 0x00 */
    uint16_t RESERVED0;
    volatile uint16_t DAT;        /* 0x04 */
    uint16_t RESERVED1;
    volatile uint16_t BRCF;       /* 0x08 */
    uint16_t RESERVED2;
    volatile uint16_t CTRL1;      /* 0x0C */
    uint16_t RESERVED3;
    volatile uint16_t CTRL2;      /* 0x10 */
    uint16_t RESERVED4;
    volatile uint16_t CTRL3;      /* 0x14 */
    uint16_t RESERVED5;
    volatile uint16_t GTP;        /* 0x18 */
    uint16_t RESERVED6;
} USART_Module;

typedef struct {
    volatile uint32_t STS;        /* 0x00 */
    volatile uint32_t CTRL1;      /* 0x04 */
    volatile uint32_t CTRL2;      /* 0x08 */
    volatile uint32_t SAMPT1;     /* 0x0C */
    volatile uint32_t SAMPT2;     /* 0x10 */
    volatile uint32_t JOFFSET1;   /* 0x14 */
    volatile uint32_t JOFFSET2;   /* 0x18 */
    volatile uint32_t JOFFSET3;   /* 0x1C */
    volatile uint32_t JOFFSET4;   /* 0x20 */
    volatile uint32_t WDGHIGH;    /* 0x24 */
    volatile uint32_t WDGLOW;     /* 0x28 */
    volatile uint32_t RSEQ1;      /* 0x2C */
    volatile uint32_t RSEQ2;      /* 0x30 */
    volatile uint32_t RSEQ3;      /* 0x34 */
    volatile uint32_t JSEQ;       /* 0x38 */
    volatile uint32_t JDAT1;      /* 0x3C */
    volatile uint32_t JDAT2;      /* 0x40 */
    volatile uint32_t JDAT3;      /* 0x44 */
    volatile uint32_t JDAT4;      /* 0x48 */
    volatile uint32_t DAT;        /* 0x4C */
    volatile uint32_t DIFSEL;     /* 0x50 */
    volatile uint32_t CALFACT;    /* 0x54 */
    volatile uint32_t CTRL3;      /* 0x58 */
    volatile uint32_t SAMPT3;     /* 0x5C */
} ADC_Module;

typedef struct {
    volatile uint32_t CTRL1;      /* 0x00 */
    volatile uint32_t CTRL2;      /* 0x04 */
    volatile uint32_t SMCTRL;     /* 0x08 */
    volatile uint16_t DINTEN;     /* 0x0C */
    uint16_t RESERVED0;
    volatile uint32_t STS;        /* 0x10 */
    volatile uint16_t EVTGEN;     /* 0x14 */
    uint16_t RESERVED1;
} TIM_Module;

typedef struct {
    volatile uint32_t AC;         /* 0x00 */
    volatile uint32_t KEY;        /* 0x04 */
    volatile uint32_t OPTKEY;     /* 0x08 */
    volatile uint32_t STS;        /* 0x0C */
    volatile uint32_t CTRL;       /* 0x10 */
    volatile uint32_t ADD;        /* 0x14 */
} FLASH_Module;

typedef struct {
    volatile uint32_t ISER[8];    /* 0x000 */
    uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];    /* 0x080 */
    uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];    /* 0x100 */
    uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];    /* 0x180 */
    uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];    /* 0x200 */
    uint32_t RESERVED4[56];
    volatile uint8_t  IP[240];    /* 0x300 */
} NVIC_Type;

typedef struct {
    uint8_t NVIC_IRQChannel;
    uint8_t NVIC_IRQChannelPreemptionPriority;
    uint8_t NVIC_IRQChannelSubPriority;
    FunctionalState NVIC_IRQChannelCmd;
} NVIC_InitType;

typedef struct {
    volatile uint32_t CPUID;      /* 0x00 */
    volatile uint32_t ICSR;       /* 0x04 */
    volatile uint32_t VTOR;       /* 0x08 */
    volatile uint32_t AIRCR;      /* 0x0C */
    volatile uint32_t SCR;        /* 0x10 */
    volatile uint32_t CCR;        /* 0x14 */
    volatile uint8_t  SHP[12];    /* 0x18..0x23 */
    volatile uint32_t SHCSR;      /* 0x24 */
    uint32_t RESERVED0[53];
    volatile uint32_t DEMCR;      /* 0xFC (CoreDebug->DEMCR @ 0xE000EDFC) */
} SCB_Type;

typedef struct {
    volatile uint32_t CTRL;       /* 0x00 (0xE000E010) */
    volatile uint32_t LOAD;       /* 0x04 (0xE000E014) */
    volatile uint32_t VAL;        /* 0x08 (0xE000E018) */
    volatile uint32_t CALIB;      /* 0x0C (0xE000E01C) */
} SysTick_Type;

typedef struct {
    volatile uint32_t CTRL;       /* 0x00 */
    volatile uint32_t CYCCNT;     /* 0x04 */
} DWT_Type;

typedef struct {
    volatile uint32_t RESERVED0[4];
    volatile uint32_t SYST_CTRL;  /* 0x10 */
    volatile uint32_t SYST_LOAD;  /* 0x14 */
    volatile uint32_t SYST_VAL;   /* 0x18 */
    volatile uint32_t SYST_CALIB; /* 0x1C */
} SCS_Type;

typedef struct {
    volatile uint32_t IMASK;      /* 0x00 */
    volatile uint32_t EMASK;      /* 0x04 */
    volatile uint32_t RT_CFG;     /* 0x08 */
    volatile uint32_t FT_CFG;     /* 0x0C */
    volatile uint32_t SWIE;       /* 0x10 */
    volatile uint32_t PEND;       /* 0x14 */
} EXTI_Module;

#define AFIO       ((AFIO_Module *)0x40010000UL)
#define EXTI       ((EXTI_Module *)0x40010400UL)
#define RCC        ((RCC_Module *)0x40021000UL)
#define FLASH      ((FLASH_Module *)0x40022000UL)
#define PWR_BB     ((volatile uint32_t *)0x420E0000UL)
#define PWR_CTRL_DBKP_BB (PWR_BB[8])

#define DWT        ((DWT_Type *)0xE0001000UL)
#define SCS        ((SCS_Type *)0xE000E000UL)
#define SysTick    ((SysTick_Type *)0xE000E010UL)
#define NVIC       ((NVIC_Type *)0xE000E100UL)
#define SCB        ((SCB_Type *)0xE000ED00UL)

#endif /* N32G45X_REGS_H */
