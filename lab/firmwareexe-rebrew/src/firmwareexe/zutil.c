#include <stddef.h>

// TU layout: original zutil.c (STT_FILE in firmwareExe, zlib 1.2.11,
// -O2 project-default cflags; no per-row pin). Single-function TU by
// design: zlibCompileFlags (0x002a61fc, 4 B, verified in .symtab)
// sits contiguously between zlibVersion (0x2a61f0, 0xa B) and zError
// (0x2a6200, 0x12 B), whose bindings live in
// lib_batch7_zlib_minizip.c (with zcalloc/zcfree at 0x002a6214/
// 0x002a621c); merging them here would duplicate those VAs.
// Verified: consolidating the five zutil.c functions into one
// TU is blocked by file scope and would need a
// rebrew-functions.toml rebind.

// ADDRESS: FIRMWAREEXE 0x002a61fc
unsigned long zlibCompileFlags(void)
{
    unsigned long flags = 0;

    switch ((int)(sizeof(unsigned int))) {
        case 2: break;
        case 4: flags += 1; break;
        case 8: flags += 2; break;
        default: flags += 3;
    }
    switch ((int)(sizeof(unsigned long))) {
        case 2: break;
        case 4: flags += 1 << 2; break;
        case 8: flags += 2 << 2; break;
        default: flags += 3 << 2;
    }
    switch ((int)(sizeof(void *))) {
        case 2: break;
        case 4: flags += 1 << 4; break;
        case 8: flags += 2 << 4; break;
        default: flags += 3 << 4;
    }
    switch ((int)(sizeof(long))) {
        case 2: break;
        case 4: flags += 1 << 6; break;
        case 8: flags += 2 << 6; break;
        default: flags += 3 << 6;
    }
    return flags;
}
