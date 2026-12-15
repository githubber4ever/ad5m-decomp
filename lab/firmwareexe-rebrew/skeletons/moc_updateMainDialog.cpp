// Canonical layout: include/classes/UpdateMainDialog.h (SMO @0x003dfaf0
// 16B .rodata, _ZTI @0x003dfdf0; layout note there: ui +0x20, m_timer +0x28).
// STT_FILE note (this run): .symtab lists 2 FUNCs under
// 'moc_updateMainDialog.cpp' (_GLOBAL__sub_I @0x3a294 148B +
// qt_static_metacall @0x26cf78 138B; 286B total). Bound moc
// bodies live in ff_batch9_moc23 TU (@0x26cf78 .part.1 RELOC,
// @0x26d004 EXACT; toml rows): UpdateMainDialog
// qt_static_metacall cases 0..15 (4 signals + 12 slots per
// qt4-metaobjects.txt), so the stale @0x26cf78 entry is dropped
// -- this skeleton's _GLOBAL__sub_I is the sole unmatched row;
// nothing hand-written to move. Moc TU stays separate from
// updateMainDialog.cpp class TU.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here
// (first-party FUNCTION moc/tu-init only; cf. include/classes/UpdateMainDialog.h); toolchain
// archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled, libgcc.a 0)
// touch none of this TU's VAs. Do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'moc_updateMainDialog.cpp'
 * Total: 10 funcs (460 B), unmatched: 1 funcs (sole _GLOBAL__sub_I entry below; metacall tombstone dropped) */

// VA 0x0003a294 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Demangled _GLOBAL__sub_I__ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv  (148 B)
