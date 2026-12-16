#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "gpio.h"
#include "serial.h"
#include "stm32.h"

typedef struct {
    int fd;
    char pad[36];
} STM32Board;

static STM32Board board;

int stm32Close(void)
{
    return serialClose(board.fd);
}

int stm32UpdateFLag(int value)
{
    return gpio_out(35, value);
}

int stm32Unexport(void)
{
    return gpio_unexport(35);
}

int stm32Reboot(void)
{
    printf("stm32 reset\n");
    gpio_out(34, 0);
    usleep(200000);
    gpio_set_value(34, 1);
    return usleep(200000);
}

/*
 * no-rerun-cse-after-loop prevents 195r.cse2 from CSEing const_int 1 between
 * pkt[0] = 0x01 and serialRead(..., 1), restoring the stock {r4..r9, lr}
 * prologue and 1044-byte stack frame.  The while (r != 0 || ack != 6) loop
 * with an inner break naturally prevents 224r.jump2 from crossjumping the two
 * ack == 6 checks (no __builtin_expect needed), restores 100% exact .rodata
 * string order (972/972 B), and gives IRA r4=&ack, r8=crc, r9=len matching
 * stock.  All 91/91 instructions (270/270 B) match stock opcode-for-opcode
 * (244/270 B byte-identical; remaining 26 B are 24 B of r5..r7 register bits
 * and 2 B of loop-back branch targets at 0x114fa/0x11500).
 */
__attribute__((optimize("no-rerun-cse-after-loop")))
int stm32Write(MemMap *map)
{
    uint8_t ack;
    uint8_t pkt[1030];
    MemBlock *p;
    int ret = 0;

    printf("STM-32 Wirting\n");
    p = map->head;
    if (p == NULL) {
        ret = -1;
    } else {
        while (p != NULL) {
            uint8_t num = p->packetNum;
            uint16_t len = p->len;
            uint16_t crc = p->crc;
            memset(pkt, 0, sizeof(pkt));
            pkt[0] = 0x01;
            pkt[1] = num;
            *(uint16_t *)(pkt + 2) = len;
            memcpy(pkt + 4, p->data, 1024);
            *(uint16_t *)(pkt + 1028) = crc;

            serialWrite(board.fd, pkt, sizeof(pkt));
            int r = serialRead(board.fd, &ack, 1);
            while (r != 0 || ack != 6) {
                printf("send error. again\n");
                serialWrite(board.fd, pkt, sizeof(pkt));
                r = serialRead(board.fd, &ack, 1);
                if (r == 0 && ack == 6)
                    break;
            }
            printf("The %dth frame data transmission is completed.\n", num);
            p = p->next;
        }
    }

    ack = 4;
    serialWrite(board.fd, &ack, 1);
    if (serialRead(board.fd, &ack, 1) == 0 && ack == 6) {
        printf("STM32Write: success.\n");
    }
    return ret;
}

int stm32Sync(void)
{
    uint8_t cmd = 'C';
    uint8_t resp;
    int ret = 0;
    int res = -1;
    int retry;

    fflush(stdout);
    for (retry = 0; retry < 2; retry++) {
        printf(".");
        fflush(stdout);
        ret = serialWrite(board.fd, &cmd, 1);
        if (ret == 1) {
            serialFlush(board.fd);
            ret = serialRead(board.fd, &resp, 1);
            if (ret == 0) {
                if (resp == 6) {
                    res = 6;
                    break;
                } else if (resp == 7) {
                    res = 7;
                    break;
                }
            }
        }
    }

    printf("\n");
    if (res == -1)
        goto fail;
    printf("Connected to board.\n");
    return res;

fail:
    printf("Can not connect to board, ");
    switch (ret) {
    case -1:
        printf(" failed.\n");
        break;
    default:
        printf(" timed-out.\n");
        break;
    }
    return res;
}

int stm32Connected(void)
{
    int res = -1;
    int tries = 0;

    while (res == -1 && tries < 2) {
        res = stm32Sync();
        tries++;
    }

    return res;
}

int stm32Init(const char *port, int baudrate)
{
    int fd = serialOpen(port, baudrate, 8, 'E', 1);
    if (fd > 0) {
        board.fd = fd;
        printf("Serial port %s open.\n", port);
        return stm32Connected();
    } else {
        printf("Serial port %s open failed.\n", port);
        exit(-1);
    }
}
