/**
 * @file crc16.c
 * @brief XMODEM / CCITT CRC-16 implementation (polynomial 0x1021, init 0x0000).
 */
#include "bsp_iap.h"

/**
 * @brief Compute 16-bit XMODEM CRC-16 (poly 0x1021, init 0x0000, MSB-first,
 *        no reflection, no final XOR) over @p len bytes at @p data.
 */
// ADDRESS: IAP 0x08001698
uint16_t Xmodem_Crc16(uint8_t *data, int len) {
    uint16_t crc = 0;
    int i;
    while (len--) {
        crc ^= (uint16_t)(*data++) << 8;
        for (i = 0; i < 8; i++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1021;
            } else {
                crc = crc << 1;
            }
        }
    }
    return crc;
}
