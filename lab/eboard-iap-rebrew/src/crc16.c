#include "bsp_iap.h"

// ADDRESS: IAP 0x08001698
uint16_t Xmodem_Crc16(uint8_t *data, int len) {
    uint16_t crc = 0;
    int i;
    while (len--) {
        crc ^= (uint16_t)(*data++) << 8;
        for (i = 0; i < 8; i++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc = crc << 1;
        }
    }
    return crc;
}
