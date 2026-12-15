// TU boundary (consolidation review): single-function zlib crc32 TU
// (crc32_combine_ @0x002a33b8, -O3 per rebrew-functions.toml). Already
// Consolidated upstream crc32.c-owned file; do not merge with
// lib_batch7_zlib_minizip.c (per-function -O2/-O0 bindings) or
// zutil.c -- splitting zlib by the -O3/-O2/-O0 boundary is required.
// The gf2_matrix_* helpers are TU-local statics of crc32_combine_
// (verified by rebrew test on this file alone: EXACT 400/400B).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): 1
// LIBRARY row bound here (crc32_combine_ @0x002a33b8, EXACT 400B,
// note "zlib 1.2.11 (crc32.c)", -O3; never FUNCTION/GAME). Upstream
// third_party/zlib --flag-grid dry-run (29 matched 15392B, -O3)
// does not return this VA (crc32_combine_ has no upstream symbol
// match there; the TU-local binding above is the match, verified
// EXACT 400/400B by `rebrew test` on this file alone). Toolchain-
// archive probes (libstdc++.a 5/170B already LIBRARY, ctype pair
// mis-noted "Qt 4.8.6" -- archive member 0073_ctype.o proves
// libstdc++; libc_nonshared.a 5/96B matchable via match-lib
// --apply (5 rows: __libc_csu_init/fini, __stat/__fstat/stat64;
// toml write outside this lane's scope, still untomled), libgcc.a/
// libsupc++.a 0) touch none of this TU's VAs. Do not hand-edit toml.

#include <stddef.h>
#include <stdint.h>

typedef unsigned long uLong;
typedef long z_off_t;
typedef int64_t z_off64_t;

#define GF2_DIM 32

static unsigned long gf2_matrix_times(unsigned long *mat, unsigned long vec)
{
    unsigned long sum;

    sum = 0;
    while (vec) {
        if (vec & 1)
            sum ^= *mat;
        vec >>= 1;
        mat++;
    }
    return sum;
}

static void gf2_matrix_square(unsigned long *square, unsigned long *mat)
{
    int n;

    for (n = 0; n < GF2_DIM; n++)
        square[n] = gf2_matrix_times(mat, mat[n]);
}

// ADDRESS: FIRMWAREEXE 0x002a33b8
// SYMBOL: crc32_combine_
uLong crc32_combine_(uLong crc1, uLong crc2, z_off64_t len2)
{
    int n;
    unsigned long row;
    unsigned long even[GF2_DIM];
    unsigned long odd[GF2_DIM];

    if (len2 <= 0)
        return crc1;

    odd[0] = 0xedb88320UL;
    row = 1;
    for (n = 1; n < GF2_DIM; n++) {
        odd[n] = row;
        row <<= 1;
    }

    gf2_matrix_square(even, odd);
    gf2_matrix_square(odd, even);

    do {
        gf2_matrix_square(even, odd);
        if (len2 & 1)
            crc1 = gf2_matrix_times(even, crc1);
        len2 >>= 1;

        if (len2 == 0)
            break;

        gf2_matrix_square(odd, even);
        if (len2 & 1)
            crc1 = gf2_matrix_times(odd, crc1);
        len2 >>= 1;
    } while (len2 != 0);

    crc1 ^= crc2;
    return crc1;
}
