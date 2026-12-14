#include <stddef.h>
#include <stdint.h>
// TU boundary (consolidation review): single library TU, already
// consolidated; -O3 cflags differ from the -O2 project default, do
// not merge with crc32.c/inflate.c despite VA proximity.
// Verified in firmwareExe .symtab: adler32_z 0x2a6224 (0x2f2 B)
// is the sole function from adler32.c here; adler32 0x2a6518 /
// adler32_combine 0x2a651c / adler32_combine64 0x2a65b0 are
// tracked in lib_batch8_zlib_minizip.c, not this TU.
// TU layout: zlib adler32.c (-O3 LIBRARY TU, zlib 1.2.11).
// Single function adler32_z 0x002a6224 (754B, EXACT) -- see above.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef size_t z_size_t;

#define BASE 65521U
#define NMAX 5552

#define DO1(buf,i)  {adler += (buf)[i]; sum2 += adler;}
#define DO2(buf,i)  DO1(buf,i); DO1(buf,i+1);
#define DO4(buf,i)  DO2(buf,i); DO2(buf,i+2);
#define DO8(buf,i)  DO4(buf,i); DO4(buf,i+4);
#define DO16(buf)   DO8(buf,0); DO8(buf,8);

#define MOD(a) a %= BASE
#define MOD28(a) a %= BASE
#define MOD63(a) a %= BASE

// ADDRESS: FIRMWAREEXE 0x002a6224
// SYMBOL: adler32_z
uLong adler32_z(uLong adler, const Bytef *buf, z_size_t len)
{
    unsigned long sum2;
    unsigned n;

    sum2 = (adler >> 16) & 0xffff;
    adler &= 0xffff;

    if (len == 1) {
        adler += buf[0];
        if (adler >= BASE)
            adler -= BASE;
        sum2 += adler;
        if (sum2 >= BASE)
            sum2 -= BASE;
        return adler | (sum2 << 16);
    }

    if (buf == NULL)
        return 1L;

    if (len < 16) {
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        if (adler >= BASE)
            adler -= BASE;
        MOD28(sum2);
        return adler | (sum2 << 16);
    }

    while (len >= NMAX) {
        len -= NMAX;
        n = NMAX / 16;
        do {
            DO16(buf);
            buf += 16;
        } while (--n);
        MOD(adler);
        MOD(sum2);
    }

    if (len) {
        while (len >= 16) {
            len -= 16;
            DO16(buf);
            buf += 16;
        }
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        MOD(adler);
        MOD(sum2);
    }

    return adler | (sum2 << 16);
}
