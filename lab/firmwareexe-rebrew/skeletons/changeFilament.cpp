// Canonical layout (ff_batch11_dialogs.cpp / include/classes/
// ChangeFilament.h SMO @0x3e2c00): QWidget head +0x14, ui +0x14,
// m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20, m_retryCount
// +0x24, m_elapsedSec +0x28, m_isIdle +0x2c, pad_2d +0x2d..0x33,
// m_filType (Filament_Type) +0x34, m_state +0x38, m_extrudeAmount
// +0x3c, m_feedRate +0x40; ctor (ExtruderType,QWidget*) @0x1a6cb4,
// setupUi @0x1a6f34. .symtab: _ZN14ChangeFilament18instChangeFilamentE
// @0x6a22c0 4B OBJECT GLOBAL sec26 (.bss) = ChangeFilament*.
// _ZTV14ChangeFilament @0x3e2dd0 (QWidget-derived).
/* Auto-scaffolded TU skeleton from STT_FILE 'changeFilament.cpp'
 * Total: 17 funcs (9,764 B), unmatched: 7 funcs */

// ADDRESS: FIRMWAREEXE 0x000385c0
// SYMBOL: _GLOBAL__sub_I__ZN14ChangeFilament18instChangeFilamentE
// DEMANGLED: _GLOBAL__sub_I__ZN14ChangeFilament18instChangeFilamentE  (148 B)

// ADDRESS: FIRMWAREEXE 0x001a5800
// SYMBOL: _ZN14ChangeFilament16showFilamentTypeE13Filament_Typeb
// DEMANGLED: ChangeFilament::showFilamentType(Filament_Type, bool)  (1384 B)

// ADDRESS: FIRMWAREEXE 0x001a5ee4
// SYMBOL: _ZN14ChangeFilament14doLoadProgressEv
// DEMANGLED: ChangeFilament::doLoadProgress()  (1676 B)

// ADDRESS: FIRMWAREEXE 0x001a6570
// SYMBOL: _ZN14ChangeFilament11closeWidgetEv
// DEMANGLED: ChangeFilament::closeWidget()  (380 B)

// ADDRESS: FIRMWAREEXE 0x001a6ab4
// SYMBOL: _ZN14ChangeFilamentD1Ev
// DEMANGLED: ChangeFilament::~ChangeFilament()  (476 B)

// ADDRESS: FIRMWAREEXE 0x001a6cb4
// SYMBOL: _ZN14ChangeFilamentC1E12ExtruderTypeP7QWidget
// DEMANGLED: ChangeFilament::ChangeFilament(ExtruderType, QWidget*)  (640 B)

// ADDRESS: FIRMWAREEXE 0x001a6f34
// SYMBOL: _ZN17Ui_ChangeFilament7setupUiEP7QWidget
// DEMANGLED: Ui_ChangeFilament::setupUi(QWidget*)  (3688 B)

// Consolidation cross-ref (STT_FILE changeFilament.cpp, 10/17 matched):
// RELOC-bound siblings (all even VAs per .symtab; nm odd Thumb adds 1):
// initWidget @0x001a5d68 (ff_batch11_dialogs.cpp), on_start_clicked
// @0x001a66ec, moveCenter @0x001a68f8 (ff_batch11_dialogs.cpp),
// on_close_clicked @0x001a69f8 (ff_batch7_ui.cpp),
// on_showFilamentType_clicked @0x001a69fc (ff_batch8_ui_dialogs.cpp),
// confirmType(Filament_Type,int) @0x001a6a58 (ff_batch7_extra.cpp),
// on_again_clicked @0x001a6a90 (ff_batch7_ui2.cpp), and the
// D1/D0 thunk cluster: _ZThn8_ D1 @0x001a6c90, D0 @0x001a6c98,
// _ZThn8_ D0 @0x001a6cac (sibling batch TUs). closeWidget @0x001a6570
// candidate body lives unanchored in ff_batch11_qt_core.cpp (372B vs
// 380B stock, kept unanchored there; no toml row at this VA).
// Skeleton UNMATCHED rows here: _GLOBAL__sub_I @0x000385c0,
// showFilamentType @0x001a5800, doLoadProgress @0x001a5ee4,
// closeWidget @0x001a6570, D1 @0x001a6ab4, C1 @0x001a6cb4,
// Ui setupUi @0x001a6f34. moc_changeFilament.cpp (4/5) stays separate.
