/* Auto-scaffolded TU skeleton from STT_FILE 'showFirmwareLogs.cpp'
 * Total: 9 funcs (4,558 B), unmatched: 5 funcs
 *
 * TU boundary (consolidation review): stock showFirmwareLogs.cpp
 * is 4/9 matched (4,520/4,558B, tu-coverage.txt). Bound siblings
 * stay where bound (no VA moved; rehome needs a toml rebind +
 * destination edit out of scope): ~ShowFirmwareLogs D0
 * @0x00184d70 in ff_batch7_dtors.cpp, on_back_clicked in
 * ff_batch7_ui.cpp, qt_static_metacall/qt_metacall in
 * ff_batch7_moc.cpp, qt_metacast in moc_metacast.cpp.
 * Unmatched below (ctor @0x00184d8c, setDescription @0x00184fb0,
 * Ui_ShowFirmwareLogs::setupUi @0x001851c0 + _GLOBAL__sub_I
 * @0x00037f4c) are this TU's -O2 Qt bodies; consolidate only
 * via rehome.
 *
 * LIBRARY re-audit 2026-12-15: D1 @0x00184ba8 has no toml row
 * (staged unanchored in ff_batch9_moc12.cpp; do not anchor here);
 * Qt 4.8.6 is DT_NEEDED, staged headers emit no LIBRARY rows for
 * this TU. Archive probes hit only already-bound rows. */

// ADDRESS: FIRMWAREEXE 0x00037f4c
// SYMBOL: _GLOBAL__sub_I__ZN16ShowFirmwareLogs20instShowFirmwareLogsE
// DEMANGLED: _GLOBAL__sub_I__ZN16ShowFirmwareLogs20instShowFirmwareLogsE  (54 B)

// ADDRESS: FIRMWAREEXE 0x00184ba8
// SYMBOL: _ZN16ShowFirmwareLogsD1Ev
// DEMANGLED: ShowFirmwareLogs::~ShowFirmwareLogs()  (448 B; nm -S .symtab D1/D2 @0x00184ba8 size 0x1c0, D0 @0x00184d70 -- VA even, Thumb LSB in value only)

// ADDRESS: FIRMWAREEXE 0x00184d8c
// SYMBOL: _ZN16ShowFirmwareLogsC1EP7QWidget
// DEMANGLED: ShowFirmwareLogs::ShowFirmwareLogs(QWidget*)  (548 B)

// ADDRESS: FIRMWAREEXE 0x00184fb0
// SYMBOL: _ZN16ShowFirmwareLogs14setDescriptionE7QString
// DEMANGLED: ShowFirmwareLogs::setDescription(QString)  (528 B)

// ADDRESS: FIRMWAREEXE 0x001851c0
// SYMBOL: _ZN19Ui_ShowFirmwareLogs7setupUiEP7QDialog
// DEMANGLED: Ui_ShowFirmwareLogs::setupUi(QDialog*)  (2942 B)
