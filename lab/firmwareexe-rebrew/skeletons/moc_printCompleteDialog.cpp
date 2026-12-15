
// Canonical layout: include/classes/PrintCompleteDialog.h (SMO
// @0x3d8768); distinct from CompletePrintDialog (ui +0x14,
// _ZTI19CompletePrintDialog) -- do not conflate the two dialogs.
// PrintCompleteDialog ctor @0xd1684 also stores its Ui alloc
// (24B) at [this,#20] @0xd16ac, i.e. ui +0x14 (prior +0x18 claim
// contradicted that store).
// .symtab/.rodata evidence (.symtab-verified, no code in this skeleton):
// _ZN19PrintCompleteDialog16staticMetaObjectE @0x3d8768 16B OBJECT GLOBAL
// sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8
// (16B sec26 .bss, Qt-core side), stringdata _ZL38qt_meta_stringdata_PrintCompleteDialog @0x3d8778 (117B),
// data _ZL32qt_meta_data_PrintCompleteDialog @0x3d87f0 (180B: rev6,
// methodCount 6 = 3 signals + 3 slots), extradata
// _ZN19PrintCompleteDialog25staticMetaObjectExtraDataE @0x3d89d0 (8B)}.
// _ZTV19PrintCompleteDialog @0x3d88c8 264B (57 primary + QPaintDevice
// secondary group, offset -8). Singleton
// _ZN19PrintCompleteDialog23instPrintCompleteDialogE @0x6a1de8 4B OBJECT
// GLOBAL sec26 (.bss) = PrintCompleteDialog* (zero-init).

/* Auto-scaffolded TU skeleton from STT_FILE 'moc_printCompleteDialog.cpp'
 * Total: 8 funcs (292 B), unmatched: 1 funcs
 * LIBRARY attribution (2026-12-14, re-verified 2026-12-15, lane 28): no LIBRARY rows here; libstdc++.a 5/170B, libgcc.a 0 touch neither VA.
 * _GLOBAL__sub_I @0x399ec (54B, nm) is first-party FUNCTION glue,
 * not LIBRARY; no toml row/anchor yet. Qt 4.8.6 is DT_NEEDED --
 * do not match-lib its symbols here. */

// ADDRESS: 0x000399ec
// SYMBOL: _GLOBAL__sub_I__ZN19PrintCompleteDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// DEMANGLED: _GLOBAL__sub_I__ZN19PrintCompleteDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv  (54 B)
