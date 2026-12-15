#include <stddef.h>
#include <stdint.h>
// TU boundary (consolidation review): single library TU, already
// consolidated; -O3 cflags differ from the -O2 project default, do
// not merge with crc32.c/inflate.c despite VA proximity.
// Verified in firmwareExe .symtab: adler32_z 0x2a6224 (0x2f2 B);
// adler32 0x2a6518 stays tracked in lib_batch8_zlib_minizip.c
// (-O2 binding); combine wrappers anchored below (see TU layout).
// TU layout: zlib adler32.c (-O3 LIBRARY TU, zlib 1.2.11).
// Anchored here: adler32_z 0x002a6224 (754B, EXACT). Consolidated
// 2026-12-14: adler32_combine 0x002a651c + adler32_combine64
// 0x002a65b0 (upstream adler32.c wrappers over adler32_combine_)
// moved from match-lib-only rows (no source file) into this TU;
// adler32 0x2a6518 wrapper stays in lib_batch8_zlib_minizip.c
// (-O2 binding). Bodies below must match at -O3 -D_LARGEFILE64_SOURCE=1.
// Attribution: all 3 anchored rows are kind="LIBRARY" in
// rebrew-functions.toml (zlib 1.2.11; adler32_z EXACT with file=
// this TU, combine/64 RELOC sourceless match rows updated_by=match).
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run
// --source-dir third_party/zlib/adler32.c
// --cflags="-O3 -D_LARGEFILE64_SOURCE=1"): 4 matched (1 EXACT
// adler32_z + 3 RELOC incl. adler32 @0x2a6518 4B wrapper, which
// stays bound in lib_batch8_zlib_minizip.c -- do not rebind here).
// This TU --dry-run at toml cflags: 3 matched (no adler32 wrapper,
// by design). Plain -O2/-O3 without _LARGEFILE64 drops combine*.
// Consolidation re-probed 2026-12-15: consolidate plan for
// STT_FILE adler32.c is conflicted (mixed -O3 here vs -O2 wrapper
// @0x2a6518 in lib_batch8_zlib_minizip.c, movable=1) -- never
// merge across opt levels; wrapper stays in its -O2 TU.
// LIBRARY re-audit 2026-12-15 (lane 28): upstream --source-dir
// zlib/adler32.c -O3 -D_LARGEFILE64_SOURCE=1 --dry-run still
// 4 matched (1 EXACT + 3 RELOC, 1052B incl. adler32 wrapper);
// whole-zlib -O3 29 matched; all already LIBRARY in toml.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef size_t z_size_t;
typedef long z_off_t;
typedef long long z_off64_t;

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

static uLong adler32_combine_(uLong adler1, uLong adler2, z_off64_t len2)
{
    unsigned long sum1;
    unsigned long sum2;
    unsigned rem;

    if (len2 < 0)
        return 0xffffffffUL;

    MOD63(len2);
    rem = (unsigned)len2;
    sum1 = adler1 & 0xffff;
    sum2 = rem * sum1;
    MOD(sum2);
    sum1 += (adler2 & 0xffff) + BASE - 1;
    sum2 += ((adler1 >> 16) & 0xffff) + ((adler2 >> 16) & 0xffff) + BASE - rem;
    if (sum1 >= BASE) sum1 -= BASE;
    if (sum1 >= BASE) sum1 -= BASE;
    if (sum2 >= ((unsigned long)BASE << 1)) sum2 -= ((unsigned long)BASE << 1);
    if (sum2 >= BASE) sum2 -= BASE;
    return sum1 | (sum2 << 16);
}

// ADDRESS: FIRMWAREEXE 0x002a651c
// SYMBOL: adler32_combine
uLong adler32_combine(uLong adler1, uLong adler2, z_off_t len2)
{
    return adler32_combine_(adler1, adler2, (z_off64_t)len2);
}

// ADDRESS: FIRMWAREEXE 0x002a65b0
// SYMBOL: adler32_combine64
uLong adler32_combine64(uLong adler1, uLong adler2, z_off64_t len2)
{
    return adler32_combine_(adler1, adler2, len2);
}
