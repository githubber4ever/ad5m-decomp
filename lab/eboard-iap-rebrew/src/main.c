/**
 * @file main.c
 * @brief Entry point and XMODEM-1K IAP state machine for the AD5M Pro
 *        Eboard 64-KiB Bootloader (0x08000000).
 */
#include "bsp_iap.h"

/**
 * @brief Validate the application vector table and jump to the app at appxaddr.
 *
 * Checks that the initial MSP word at @p appxaddr points to top-of-SRAM
 * (0x20020000 on N32G455 with 128/144 KiB SRAM), masks interrupts, loads MSP,
 * and branches to the application's Reset_Handler at (appxaddr + 4).
 */
// ADDRESS: IAP 0x08002070
void iap_load_app(uint32_t appxaddr) {
    uint32_t jump_addr;
    if (((*(volatile uint32_t *)appxaddr) & 0x2FFE0000U) == 0x20020000U) {
        __set_PRIMASK(1);
        __disable_irq();
        jump_addr = *(volatile uint32_t *)(appxaddr + 4);
        g_jump2app = (iapfun)jump_addr;
        __set_MSP(*(volatile uint32_t *)appxaddr);
        g_jump2app();
    }
}

/**
 * @brief Bootloader entry point.
 *
 * 1. Warm-reset fast path: if the Klipper application wrote BKP_MAGIC_BOOT_APP
 *    (0x1234) into backup register BKP_DAT1 before NVIC_SystemReset(), clear
 *    BKP_DAT1, pause briefly, and jump straight to APP_FLASH_ADDR (0x08010000).
 * 2. Cold boot / IAP mode: initialize USART1 + DMA1 CH4/CH5 and run the state
 *    machine driven by USART1_IRQHandler() (IDLE-line frame reception).
 */
// ADDRESS: IAP 0x080020ac
int main(void) {
    uint32_t write_addr = 0;
    int i = 0;
    uint32_t banner_cnt = 0;

    __nop();
    __nop();
    __nop();
    g_iap_state = IAP_STATE_IDLE;
    write_addr = APP_FLASH_ADDR;

    /* Check backup domain register BKP_DAT1 for warm-reset direct-boot request */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR | RCC_APB1_PERIPH_BKP, ENABLE);
    PWR_BackupAccessEnable(ENABLE);
    if (BKP_ReadBkpData(BKP_DAT1) == BKP_MAGIC_BOOT_APP) {
        BKP_WriteBkpData(BKP_DAT1, 0);
        __nop();
        for (; i < IAP_RESET_DELAY_LOOP; i++) {
        }
        iap_load_app(APP_FLASH_ADDR);
    }

    /* Stay resident in IAP mode and initialize USART1 + DMA */
    BSP_Init();
    uart_iap_init(1);

    while (1) {
        switch (g_iap_state) {
        case IAP_STATE_IDLE:
            /* Periodically transmit "Ready.\r\n" until host sends 'A' or 'C' */
            if (++banner_cnt > IAP_BANNER_INTERVAL) {
                banner_cnt = 0;
                usart1_printf_str("Ready.\r\n");
            }
            break;

        case IAP_STATE_ERASE:
            /* Host sent 'C': ACK and erase 80 x 2 KiB pages (160 KiB) at 0x08010000 */
            send_uart_byte(XMODEM_ACK);
            FLASH_Unlock();
            FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR | FLASH_FLAG_BUSY);
            for (i = 0; i < IAP_ERASE_PAGES; i++) {
                g_flash_status = (uint8_t)FLASH_EraseOnePage(APP_FLASH_ADDR + IAP_PAGE_SIZE * i);
            }
            g_iap_state = IAP_STATE_RECV;
            break;

        case IAP_STATE_RECV:
            /* Validate 1,030-byte SOH frame CRC-16 (LE) and program 1,024 payload bytes */
            if (g_frame_ready == 1) {
                g_rx_crc = (int16_t)(g_frame_buf[1028] | (g_frame_buf[1029] << 8));
                g_calc_crc = (int16_t)Xmodem_Crc16(&g_frame_buf[4], IAP_PAYLOAD_LEN);
                if (g_calc_crc == g_rx_crc) {
                    for (i = 4; i <= IAP_PAYLOAD_LEN; i += 4) {
                        g_flash_word = ((uint32_t)g_frame_buf[i + 3] << 24) |
                                       ((uint32_t)g_frame_buf[i + 2] << 16) |
                                       ((uint32_t)g_frame_buf[i + 1] << 8) |
                                       ((uint32_t)g_frame_buf[i]);
                        g_flash_status = (uint8_t)FLASH_ProgramWord(write_addr - 4 + i, g_flash_word);
                    }
                    write_addr += IAP_PAYLOAD_LEN;
                    g_frame_ready = 0;
                    send_uart_byte(XMODEM_ACK);
                } else {
                    send_uart_byte(XMODEM_NAK);
                }
            }
            break;

        case IAP_STATE_EOT:
            /* Host sent EOT (0x04): ACK and advance to flash lock + system reset */
            send_uart_byte(XMODEM_ACK);
            g_cmd_eot_flag = 0;
            g_iap_state = IAP_STATE_RESET;
            break;

        case IAP_STATE_RESET:
            /* Send final ACK, lock flash, wait for TX drain, and reset the MCU */
            send_uart_byte(XMODEM_ACK);
            FLASH_Lock();
            for (i = 0; i < IAP_RESET_DELAY_LOOP; i++) {
            }
            __set_PRIMASK(1);
            __disable_irq();
            NVIC_SystemReset();
            break;

        case IAP_STATE_BOOT:
            /* Host sent 'A': ACK, wait for TX drain, and jump to application */
            send_uart_byte(XMODEM_ACK);
            for (i = 0; i < IAP_RESET_DELAY_LOOP; i++) {
            }
            iap_load_app(APP_FLASH_ADDR);
            break;

        case IAP_STATE_DONE:
            break;

        default:
            break;
        }
    }
}
