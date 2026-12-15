#include <stddef.h>

// zlib 1.2.11 type spellings (third_party/zlib/zconf.h:403-404
// uInt/uLong, :419 voidpf under STDC with FAR empty on this target,
// :540-541 z_off_t defaults to long when neither off_t nor a 64-bit
// file-offset type is selected -- cf. :513 off_t path and :558
// z_off64_t path, neither taken here; upstream zutil.c uses
// uInt/uLong/voidpf/z_off_t). On this ARM32 target all four are
// 4 bytes, so zlibCompileFlags returns
// 1 | 1<<2 | 1<<4 | 1<<6 = 0x55 (stock: movs r0,#85; bx lr at
// 0x002a61fc). Local typedefs only: including zlib.h here would
// pull in the full z_stream surface this TU does not need.
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef void *voidpf;
typedef long z_off_t;

// Compile-time pins for the 0x55 claim above (ARM32: all 4B).
// Typedefs only: no object emitted, anchored codegen unchanged.
// ILP32-only: LP64 hosts widen uLong/voidpf/z_off_t to 8B.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char UIntSizePin[sizeof(uInt) == 4 ? 1 : -1];
typedef char ULongSizePin[sizeof(uLong) == 4 ? 1 : -1];
typedef char VoidpfSizePin[sizeof(voidpf) == 4 ? 1 : -1];
typedef char ZOffTSizePin[sizeof(z_off_t) == 4 ? 1 : -1];
#endif // ILP32

// Stock zutil.c TU data dependency (not a function in this TU):
// z_errmsg[10] is a 40B GLOBAL DEFAULT OBJECT in .rodata @0x61542c
// (upstream zutil.c:34 `ZLIB_INTERNAL z_const char * const
// z_errmsg[10]`, zutil.h:169; stock GLOBAL DEFAULT proves
// HAVE_HIDDEN was not taken (ZLIB_INTERNAL=hidden, zutil.h:17);
// ZLIB_CONST (z_const, zconf.h:249) leaves no binary trace -- either
// expansion, `char *const` or `const char *const` below, has the
// same 4B-stride layout, and this TU shares the latter spelling
// with lib_batch7_zlib_minizip.c for the zError body; referenced by
// zError, whose body stays in lib_batch7_zlib_minizip.c -- see TU
// layout note below). Declared extern here to pin the TU's data
// surface without emitting an object or a second definition; no
// anchored codegen changes.
extern const char *const z_errmsg[10];

// Size pin for the claim above: 10 pointers x 4B (ARM32) == the
// 40B .symtab size at 0x61542c. Typedef only: no object emitted,
// anchored codegen unchanged; a size drift in the extern spelling
// above fails the build instead of silently changing TU layout.
// ILP32-only: LP64 hosts hold 80B here.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char ZErrmsgSizePin[sizeof(z_errmsg) == 40 ? 1 : -1];
#endif // ILP32

// TU layout: original zutil.c (STT_FILE in firmwareExe, zlib 1.2.11,
// -O2 project-default cflags; bound LIBRARY row, EXACT 4B). No body
// can move in from a sibling fragment within this run's scope
// without duplicating a definition or orphaning a toml row:
// zlibCompileFlags (0x002a61fc, 4 B) sits contiguously between
// zlibVersion (0x2a61f0, 0xa B) and zError (0x2a6200, 0x12 B), whose
// bodies live in lib_batch7_zlib_minizip.c (with zcalloc/zcfree at
// 0x002a6214/0x002a621c; bound there at -O2, LIBRARY, RELOC).
// Consolidation recheck 2026-12-15 (rebrew 6.154.0, toolchain overlay
// set; planner `consolidate --filter zutil`: 5 matched, 4 movable,
// 1 already home, all -O2): `source rehome
// 0x002a61f0=src/firmwareexe/zutil.c --dry-run` errors "does not
// define zlibVersion" (and likewise for the other three sibling
// VAs) because the bodies are not in this TU; copying them in
// would duplicate the four VAs anchored in
// lib_batch7_zlib_minizip.c. The toml rehome that would finish
// the merge lies outside this lane's writable scope, and
// lib_batch7_zlib_minizip.c itself is outside scope; the
// five-function zutil.c TU therefore stays split until both
// files move together in one toml-lane change.
// Consolidation recheck 2026-12-14 (rebrew 6.154.0, toolchain overlay
// set): rebind of each sibling VA here still fails dry-run with
// "must compile one unambiguous definition of '<name>'" while the
// sibling body stays in lib_batch7_zlib_minizip.c, `source rehome`
// would write rebrew-functions.toml (outside writable scope), and
// lib_batch7_zlib_minizip.c itself is outside this lane's writable
// scope; the five-function zutil.c TU therefore stays split until
// both files move together in one toml-lane change.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): the
// single row bound here is LIBRARY (EXACT 4B, note 'zlib 1.2.11
// (zutil.c)'), zero FUNCTION -- correct. Fresh upstream probe:
// third_party/zlib/zutil.c at -O2 matches all five zutil bodies
// (zlibVersion/zlibCompileFlags/zError/zcalloc/zcfree, 46B) already
// LIBRARY (only zlibCompileFlags bound in this TU; siblings in
// lib_batch7_zlib_minizip.c); whole zlib --flag-grid dry-run
// 29/-O3 and toolchain archives (libstdc++.a 5/170B already
// LIBRARY, libc_nonshared.a 5/96B matchable via match-lib
// --apply (toml outside scope, still untomled), libgcc.a 0) touch no
// other VA here. Do not hand-edit toml.

// ADDRESS: FIRMWAREEXE 0x002a61fc
// SYMBOL: zlibCompileFlags
uLong zlibCompileFlags(void)
{
    uLong flags = 0;

    switch ((int)sizeof(uInt)) {
        case 2: break;
        case 4: flags += 1; break;
        case 8: flags += 2; break;
        default: flags += 3;
    }
    switch ((int)(sizeof(uLong))) {
        case 2: break;
        case 4: flags += 1 << 2; break;
        case 8: flags += 2 << 2; break;
        default: flags += 3 << 2;
    }
    switch ((int)(sizeof(voidpf))) {
        case 2: break;
        case 4: flags += 1 << 4; break;
        case 8: flags += 2 << 4; break;
        default: flags += 3 << 4;
    }
    switch ((int)(sizeof(z_off_t))) {
        case 2: break;
        case 4: flags += 1 << 6; break;
        case 8: flags += 2 << 6; break;
        default: flags += 3 << 6;
    }
    return flags;
}
