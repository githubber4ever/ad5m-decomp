// TU boundary (consolidation review): single-function zlib crc32 TU
// (crc32_combine_ @0x002a33b8, -O3 per rebrew-functions.toml). Already
// Consolidated upstream crc32.c-owned file; do not merge with
// lib_batch7_zlib_minizip.c (per-function -O2/-O0 bindings) or
// zutil.c -- splitting zlib by the -O3/-O2/-O0 boundary is required.
// The gf2_matrix_* helpers are TU-local statics of crc32_combine_
// (verified by rebrew test on this file alone: EXACT 400/400B).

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
