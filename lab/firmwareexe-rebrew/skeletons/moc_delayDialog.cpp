// Canonical layout: include/classes/DelayDialog.h (SMO @0x003e05f8
// 16B .rodata, _ZTI @0x003e06d4, super QDialog).
// STT_FILE note (this run): .symtab lists 2 FUNCs under
// 'moc_delayDialog.cpp' (_GLOBAL__sub_I @0x3a3b0 54B +
// qt_static_metacall @0x26d334 24B; 78B total) -- the 24B body
// is tombstone-size (0 slots), not a missing implementation.
// Consolidation clamp: both metacall bodies are matched in
// src/firmwareexe/ff_batch9_moc06.cpp (@0x26d334 .part.0 RELOC,
// @0x26d34c EXACT; toml rows), so the stale @0x26d334 entry is
// dropped -- sole remaining unmatched row is _GLOBAL__sub_I.
// Moc TU stays separate from delayDialog.cpp class TU.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here
// (first-party FUNCTION moc/tu-init only; cf. include/classes/DelayDialog.h); toolchain
// archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled, libgcc.a 0)
// touch none of this TU's VAs. Do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'moc_delayDialog.cpp'
 * Total: 6 funcs (188 B), unmatched: 1 funcs (sole _GLOBAL__sub_I entry below; metacall tombstone dropped) */

// VA 0x0003a3b0 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Demangled _GLOBAL__sub_I__ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv  (54 B)
