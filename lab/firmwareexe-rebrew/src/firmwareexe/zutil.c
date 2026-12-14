#include <stddef.h>

// TU layout: original zutil.c (STT_FILE in firmwareExe, zlib 1.2.11,
// -O2 project-default cflags; bound LIBRARY row, EXACT 4B). No body
// can move in from a sibling fragment within this run's scope
// without duplicating a definition or orphaning a toml row:
// zlibCompileFlags (0x002a61fc, 4 B) sits contiguously between
// zlibVersion (0x2a61f0, 0xa B) and zError (0x2a6200, 0x12 B), whose
// bodies live in lib_batch7_zlib_minizip.c (with zcalloc/zcfree at
// 0x002a6214/0x002a621c; bound there at -O2, LIBRARY, RELOC).
// Consolidation recheck 2026-12-14 (rebrew 6.154.0, toolchain overlay
// set): rebind of each sibling VA here still fails dry-run with
// "must compile one unambiguous definition of '<name>'" while the
// sibling body stays in lib_batch7_zlib_minizip.c, `source rehome`
// would write rebrew-functions.toml (outside writable scope), and
// lib_batch7_zlib_minizip.c itself is outside this lane's writable
// scope; the five-function zutil.c TU therefore stays split until
// both files move together in one toml-lane change.

// ADDRESS: FIRMWAREEXE 0x002a61fc
// SYMBOL: zlibCompileFlags
unsigned long zlibCompileFlags(void)
{
    unsigned long flags = 0;

    switch ((int)sizeof(unsigned int)) {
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
