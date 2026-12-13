#include <stddef.h>
#include <stdint.h>

/* newlib-nano string helpers (compiled with -Os in libc_nano.a) */

// ADDRESS: MCU 0x08007ac0
/* newlib-nano memcpy (28 B, LIBRARY) */
__attribute__((optimize("Os", "reorder-blocks-algorithm=simple")))
void *memcpy(void *dst0, const void *src0, size_t len0) {
    char *dst = (char *)dst0;
    const char *src = (const char *)src0;
    void *save = dst0;
    while (len0--) {
        *dst++ = *src++;
    }
    return save;
}

// ADDRESS: MCU 0x08007adc
/* newlib-nano memmove (52 B, LIBRARY) */
__attribute__((optimize("Os", "reorder-blocks-algorithm=simple")))
void *memmove(void *dst_void, const void *src_void, size_t length) {
    char *dst = (char *)dst_void;
    const char *src = (const char *)src_void;
    if (src < dst && dst < src + length) {
        src += length;
        dst += length;
        while (length--) {
            *--dst = *--src;
        }
    } else {
        while (length--) {
            *dst++ = *src++;
        }
    }
    return dst_void;
}

// ADDRESS: MCU 0x08007b10
/* newlib-nano memset (16 B, LIBRARY) */
__attribute__((optimize("Os", "reorder-blocks-algorithm=simple")))
void *memset(void *m, int c, size_t n) {
    char *s = (char *)m;
    while (n--) {
        *s++ = (char)c;
    }
    return m;
}
