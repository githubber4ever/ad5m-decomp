#include <stddef.h>

// TU layout: original zutil.c (STT_FILE in firmwareExe, zlib 1.2.11,
// -O2). Single-function TU by design: zlibCompileFlags (0x002a61fc)
// sits contiguously between zlibVersion (0x2a61f1) and zError
// (0x2a6201), whose bindings live in their own zlib TUs; nothing to
// merge here without duplicating those VAs.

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
