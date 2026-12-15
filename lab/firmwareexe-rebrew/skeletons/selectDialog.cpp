/* Auto-scaffolded TU skeleton from STT_FILE 'selectDialog.cpp'
 * Total: 12 funcs (4,612 B), unmatched: 6 funcs
 * Consolidation (2026-12-14): already class-owned in src/ apart from
 * these 6 unmatched rows. Matched siblings: setLabelText/on_close in
 * ff_batch7_ui.cpp (@0xcf164/@0xcf184), on_confirm_clicked in
 * ff_batch7_ui2.cpp (@0xcf16c), dtor in ff_batch7_dtors.cpp (@0xcf330),
 * moc @0x2698c4.. in ff_batch9_moc13.cpp/moc_metacast.cpp. Remaining 6
 * (ctor @0xcf11c-class cluster, dtor @0xcf188 UNIQUE + @0xcf34c/@0xcf9f0/
 * @0xcfa14, _GLOBAL__sub_I @0x3624c) have no toml row/anchor; keep
 * separate until bodies exist.
 * LIBRARY attribution (2026-12-14): @0xcf11c (70B LOCAL .isra.10) QList
 * free + @0xcf9f0 (36B WEAK QStringList dtor) are Qt 4.8.6 LIBRARY,
 * never FUNCTION; register via match-lib only (cf. main.cpp .isra.27
 * sibling @0xd37dc LIBRARY Qt 4.8.6). Remaining rows FUNCTION.
 * Re-probed 2026-12-15 (AUTO_FIX, Linaro 4.9.4 -O2, staged Qt 4.8.6
 * headers): a QStringList copy+dtor TU emits the 70B QList<QString>::
 * free isra clone + 36B QList<QString> D1/D2 (match-lib RELOCs the
 * bound @0x3cf48 D2 sibling, already LIBRARY Qt 4.8.6); the
 * .isra.10 LOCAL clone and the QStringListD1/D2 WEAK alias at
 * @0xcf9f0 are not emitted as named symbols by a user TU, so both
 * rows stay toml-pending (no toml row today) for the toml-owning
 * lane's match-lib --apply from such a TU, never FUNCTION anchors.
 * Layout: include/classes/SelectDialog.h (QDialog, ui@+0x14 in
 * canonical TUs); the Ui_* setupUi symbol below is the stock
 * generated class, distinct from the Ui::* pointer spelling. */

// ADDRESS: FIRMWAREEXE 0x0003624c
// SYMBOL: _GLOBAL__sub_I__ZN12SelectDialog16instSelectDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN12SelectDialog16instSelectDialogE  (148 B)

// LIBRARY Qt 4.8.6 QList<QString>::free clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x000cf11c
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.10
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.10]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000cf188
// SYMBOL: _ZN12SelectDialogD2Ev
// DEMANGLED: SelectDialog::~SelectDialog()  (416 B)

// ADDRESS: FIRMWAREEXE 0x000cf34c
// SYMBOL: _ZN12SelectDialogC1E9Icon_Type7QStringS1_S1_P7QWidget
// DEMANGLED: SelectDialog::SelectDialog(Icon_Type, QString, QString, QString, QWidget*)  (1700 B)

// LIBRARY Qt 4.8.6 QStringList::~QStringList (WEAK D1/D2) -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x000cf9f0
// SYMBOL: _ZN11QStringListD1Ev
// DEMANGLED: QStringList::~QStringList()  (36 B)

// ADDRESS: FIRMWAREEXE 0x000cfa14
// SYMBOL: _ZN15Ui_SelectDialog7setupUiEP7QDialog
// DEMANGLED: Ui_SelectDialog::setupUi(QDialog*)  (2174 B)
