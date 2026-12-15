// Canonical layout: include/classes/GuiderComplete.h (QDialog head
// +0x14, sole member ui +0x14 ::Ui_GuiderComplete*; ctor @0x1982c4
// movs #0x14 Ui alloc; setupUi @0x1984b8 stores ui+0x00..+0x10:
// successWidget QWidget +0x00, home QToolButton +0x04, title_2
// QLabel +0x08, label QLabel +0x0c, showMessage QLabel +0x10).
// .symtab evidence (no code in this skeleton): singleton
// _ZN14GuiderComplete18instGuiderCompleteE @0x6a2264 4B OBJECT GLOBAL
// sec26 (.bss) = GuiderComplete*; SMO @0x3e1468 (slot on_home_clicked).
/* Auto-scaffolded TU skeleton from STT_FILE 'guiderComplete.cpp'
 * Total: 8 funcs (2,578 B), unmatched: 4 funcs */

// ADDRESS: FIRMWAREEXE 0x00038334
// SYMBOL: _GLOBAL__sub_I__ZN14GuiderComplete18instGuiderCompleteE
// DEMANGLED: _GLOBAL__sub_I__ZN14GuiderComplete18instGuiderCompleteE  (148 B)

// ADDRESS: FIRMWAREEXE 0x00198100
// SYMBOL: _ZN14GuiderCompleteD2Ev
// DEMANGLED: GuiderComplete::~GuiderComplete()  (416 B)

// ADDRESS: FIRMWAREEXE 0x001982c4
// SYMBOL: _ZN14GuiderCompleteC2EP7QWidget
// DEMANGLED: GuiderComplete::GuiderComplete(QWidget*)  (500 B)

// ADDRESS: FIRMWAREEXE 0x001984b8
// SYMBOL: _ZN17Ui_GuiderComplete7setupUiEP7QDialog
// DEMANGLED: Ui_GuiderComplete::setupUi(QDialog*)  (1452 B)

// Consolidation cross-ref (STT_FILE guiderComplete.cpp, 4/8 matched):
// RELOC-bound siblings live elsewhere, not duplicated here:
// _ZN14GuiderComplete15on_home_clickedEv @0x001980e4
// (ff_batch7_ui2.cpp) and the D-cluster: _ZThn8_ D1 @0x001982a0,
// D0 @0x001982a8 (ff_batch7_dtors.cpp), _ZThn8_ D0 @0x001982bc.
// 8 TU funcs = on_home/D1/D2/thunk/D0/thunk/C1/C2 (D1/D2 share
// @0x00198100, C1/C2 share @0x001982c4); skeleton lists only the
// unmatched D2/C2 spellings of those shared bodies.
// Skeleton UNMATCHED rows here: _GLOBAL__sub_I @0x00038334, D2 @0x00198100,
// C2 @0x001982c4, Ui setupUi @0x001984b8. moc_guiderComplete.cpp is a
// separate TU (4/5 matched); do not merge its meta-object rows here.
