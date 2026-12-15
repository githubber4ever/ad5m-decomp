// .symtab evidence (no code in this skeleton): singleton
// _ZN12LoadFilament16instLoadFilamentE @0x6a207c 4B OBJECT GLOBAL
// sec26 (.bss) = LoadFilament* (zero-init).
// _ZTV12LoadFilament @0x3db900 252B, _ZTI12LoadFilament @0x3db8f0
// 12B .rodata; staticMetaObject @0x3db738 16B .rodata;
// qt_meta_stringdata_LoadFilament @0x3db748 187B,
// qt_meta_data_LoadFilament @0x3db804 220B (rev6, methodCount 8
// slots); ExtraData @0x3db9fc 8B OBJECT GLOBAL .rodata.

/* Auto-scaffolded TU skeleton from STT_FILE 'loadFilament.cpp'
 * Total: 17 funcs (9,684 B), unmatched: 7 funcs
 * Consolidation audit (tu-coverage: loadFilament.cpp 10/17 matched;
 * moc_loadFilament.cpp 4/5): rows stay in this skeleton -- no hand
 * body to move in this lane, and bound siblings must not merge
 * across TUs: showFilamentType/doLoadProgress/Ui setupUi are
 * unmatched first-party bodies (firmwareexe-firstparty-matching
 * owns them); LoadFilament::closeWidget @0x11b3e0 already has an
 * unanchored candidate body in ff_batch11_dialogs.cpp (380B, no
 * ADDRESS anchor -- anchoring needs a binding-owned toml row,
 * never hand-edit rebrew-functions.toml); only D0 @0x11bb4c is
 * bound in ff_batch7_dtors.cpp -- D1/D2 @0x11b968 (476B) have no
 * toml row; real D1 candidate (qDebug/disconnect/delete timer/
 * ui, inst=0) staged unanchored in ff_batch11_kb_temp.cpp.
 * Class TU stays separate from
 * moc_loadFilament.cpp (-O2 moc emitters in moc_* TUs); do not
 * merge with -O0 ffsdk or -fPIC library TUs. */

// ADDRESS: FIRMWAREEXE 0x000374c8
// SYMBOL: _GLOBAL__sub_I__ZN12LoadFilament16instLoadFilamentE
// DEMANGLED: _GLOBAL__sub_I__ZN12LoadFilament16instLoadFilamentE  (148 B)

// ADDRESS: FIRMWAREEXE 0x0011a5fc
// SYMBOL: _ZN12LoadFilament16showFilamentTypeE13Filament_Typeb
// DEMANGLED: LoadFilament::showFilamentType(Filament_Type, bool)  (1384 B)

// ADDRESS: FIRMWAREEXE 0x0011ad54
// SYMBOL: _ZN12LoadFilament14doLoadProgressEv
// DEMANGLED: LoadFilament::doLoadProgress()  (1676 B)

// ADDRESS: FIRMWAREEXE 0x0011b3e0
// SYMBOL: _ZN12LoadFilament11closeWidgetEv
// DEMANGLED: LoadFilament::closeWidget()  (380 B)

// ADDRESS: FIRMWAREEXE 0x0011b968
// SYMBOL: _ZN12LoadFilamentD2Ev
// DEMANGLED: LoadFilament::~LoadFilament()  (476 B)

// ADDRESS: FIRMWAREEXE 0x0011bb68
// SYMBOL: _ZN12LoadFilamentC2E12ExtruderTypeP7QWidget
// DEMANGLED: LoadFilament::LoadFilament(ExtruderType, QWidget*)  (648 B)

// ADDRESS: FIRMWAREEXE 0x0011bdf0
// SYMBOL: _ZN15Ui_LoadFilament7setupUiEP7QWidget
// DEMANGLED: Ui_LoadFilament::setupUi(QWidget*)  (3416 B)
