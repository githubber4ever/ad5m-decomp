// Canonical layout: include/classes/NetworkMode.h (SMO @0x003e5210
// 16B .rodata, _ZTI @0x003e52f4 12B, _ZTV @0x003e5300 0x108 (264B),
// super QDialog).
// STT_FILE note (this run): .symtab lists 2 FUNCs under
// 'moc_networkMode.cpp' (_GLOBAL__sub_I @0x3a810 148B +
// qt_static_metacall @0x270304 24B; 172B total, tombstone).
// Consolidation clamp: both metacall bodies are matched in
// src/firmwareexe/ff_batch9_moc15.cpp (@0x270304 .part.1 RELOC,
// @0x27031c EXACT; toml rows), so the stale @0x270304 entry is
// dropped -- sole remaining unmatched row is _GLOBAL__sub_I.
// Moc TU stays separate from networkMode.cpp class TU.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here
// (first-party FUNCTION moc/tu-init only; Qt 4.8.6 is DT_NEEDED, its weak/template rows live
// sourceless in toml); toolchain archives (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0) touch none of this TU's VAs. Do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'moc_networkMode.cpp'
 * Total: 6 funcs (282 B), unmatched: 1 funcs (sole _GLOBAL__sub_I entry below; metacall tombstone dropped) */

// VA 0x0003a810 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Demangled _GLOBAL__sub_I__ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv  (148 B)
