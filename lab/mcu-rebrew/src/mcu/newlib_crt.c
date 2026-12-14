#include <stddef.h>
#include <stdint.h>

/* Attribution: __libc_init_array/memcpy/memmove/memset/memcmp below
 * are LIBRARY rows (note "newlib-nano" in
 * lab/mcu-rebrew/rebrew-functions.toml), not first-party FUNCTION
 * rows. newlib-nano CRT and string helpers (compiled with -Os in
 * libc_nano.a). Comment only; bodies unchanged. */

extern void (*__preinit_array_start[])(void);
extern void (*__preinit_array_end[])(void);
extern void (*__init_array_start[])(void);
extern void (*__init_array_end[])(void);
extern void _init(void);

// ADDRESS: MCU 0x08007a78
// ADDRESS: EBOARD 0x08016638
void __libc_init_array(void) {
    size_t count;
    size_t i;

    count = __preinit_array_end - __preinit_array_start;
    for (i = 0; i < count; i++) {
        __preinit_array_start[i]();
    }

    _init();

    count = __init_array_end - __init_array_start;
    for (i = 0; i < count; i++) {
        __init_array_start[i]();
    }
}

// ADDRESS: MCU 0x08007ac0
// ADDRESS: EBOARD 0x080166a0
/* newlib-nano memcpy (28 B) */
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
// ADDRESS: EBOARD 0x080166bc
/* newlib-nano memmove (52 B) */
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
// ADDRESS: EBOARD 0x080166f0
/* newlib-nano memset (16 B) */
__attribute__((optimize("Os", "reorder-blocks-algorithm=simple")))
void *memset(void *m, int c, size_t n) {
    char *s = (char *)m;
    while (n--) {
        *s++ = (char)c;
    }
    return m;
}

#ifdef BOARD_EBOARD
// ADDRESS: EBOARD 0x08016680
/* newlib-nano memcmp (32 B) */
__attribute__((optimize("Os", "no-shrink-wrap", "reorder-blocks-algorithm=simple")))
int memcmp(const void *m1, const void *m2, size_t n) {
    unsigned char *s1 = (unsigned char *)m1;
    unsigned char *s2 = (unsigned char *)m2;
    while (n--) {
        if (*s1 != *s2) {
            return *s1 - *s2;
        }
        s1++;
        s2++;
    }
    return 0;
}
#endif
