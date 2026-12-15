/* Auto-scaffolded TU skeleton from STT_FILE 'lcdProtect.cpp'
 * Total: 7 funcs (2,066 B), unmatched: 4 funcs (tu-coverage 3/7)
 * Consolidation (lane-17, re-verified 2026-12-14): ctor @0x1aa0d4 /
 * D1-D2 @0x1a9ef4 have no toml row and no src/ body yet;
 * on_btnClose_clicked @0x1a9d58 body lives in ff_batch10_utils.cpp
 * Qt-gated section (RELOC 412B/31) but its toml row has no
 * file=/kind=/symbol= bind (cflags -O2 -std=gnu++11
 * -ffunction-sections -IQt include), so `source rehome
 * 0x1a9d58=...` refuses "no function row" and `source register`
 * (dry-run 11 functions) writes rebrew-functions.toml, outside
 * this lane's scope. D0 @0x1aa0b8 is file-bound in
 * ff_batch7_dtors.cpp; showLcdProtect caller lives in
 * ff_batch11_mainwindow.cpp. _GLOBAL__sub_I below is static-init
 * glue. First-party-matching lane owns the missing bodies;
 * moc_lcdProtect.cpp TU (4/5 matched) methods -- metaObject
 * @0x26e07c (moc_meta_object.cpp), qt_static_metacall @0x26e090
 * (ff_batch7_moc.cpp), qt_metacast @0x26e09c
 * (moc_metacast.cpp), qt_metacall @0x26e0c8 (ff_batch7_moc.cpp,
 * not moc_metacall.cpp) per toml -- keep the moc_* split TUs
 * separate from this class TU.
 * Re-verified lane-17 2026-12-15: toml binds metaObject @0x26e07c
 * (moc_meta_object.cpp), qt_static_metacall @0x26e090 +
 * qt_metacall @0x26e0c8 (ff_batch7_moc.cpp), qt_metacast
 * @0x26e09c (moc_metacast.cpp); ctor/D1 still rowless. No move. */

// ADDRESS: FIRMWAREEXE 0x00038738
// SYMBOL: _GLOBAL__sub_I__ZN10LcdProtect14instLcdProtectE
// DEMANGLED: _GLOBAL__sub_I__ZN10LcdProtect14instLcdProtectE  (54 B)

// ADDRESS: FIRMWAREEXE 0x001a9d58
// SYMBOL: _ZN10LcdProtect19on_btnClose_clickedEv
// DEMANGLED: LcdProtect::on_btnClose_clicked()  (412 B)

// ADDRESS: FIRMWAREEXE 0x001a9ef4
// SYMBOL: _ZN10LcdProtectD2Ev
// DEMANGLED: LcdProtect::~LcdProtect()  (444 B)

// ADDRESS: FIRMWAREEXE 0x001aa0d4
// SYMBOL: _ZN10LcdProtectC1EP7QWidget
// DEMANGLED: LcdProtect::LcdProtect(QWidget*)  (1122 B)
