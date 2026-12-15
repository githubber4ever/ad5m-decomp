/* Auto-scaffolded TU skeleton from STT_FILE 'polarConfig.cpp'
 * Total: 16 funcs (11,386 B), unmatched: 12 funcs
 *
 * TU boundary (consolidation review): stock polarConfig.cpp is
 * 4/16 matched (11,348/11,386B, tu-coverage.txt), incl. the
 * _M_dispose .part.0 clone below (shared local helper, not a
 * PolarConfig body). Bound siblings stay where bound (no VA
 * moved; rehome needs a toml rebind + destination edit out of
 * scope): ~PolarConfig @0x0015cc20 in ff_batch7_dtors.cpp,
 * on_polarSelectShowBtn_clicked in ff_batch7_ui.cpp,
 * qt_static_metacall (moc_polarConfig.cpp @0x0026c358) in
 * ff_batch11_dialogs.cpp, qt_metacast in moc_metacast.cpp.
 * Unmatched app bodies below (0x0015c2c0..0x0015e038 run +
 * Ui_PolarConfig::setupUi @0x0015e038) are this TU's -O2 Qt bodies;
 * consolidate only via rehome, never into -O0 ffsdk TUs.
 *
 * LIBRARY re-audit 2026-12-15: toolchain archives dry-run --
 * libstdc++.a 5/170B already LIBRARY-bound (no row for
 * 0x000328d0 _M_dispose.part.0 here; register via match-lib
 * --apply in toml lane, never as PolarConfig FUNCTION),
 * libgcc.a 0, libc_nonshared.a 5/96B sourceless (no rows).
 * Upstream source probes (zlib 7/60B, libqrencode 32/3350B,
 * librtmp 56/6798B, paho-C 73/3408B, all dry-run) hit only
 * already-recorded LIBRARY rows -- 0 mis-tags in this skeleton.
 */

// ADDRESS: FIRMWAREEXE 0x000328d0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x000379a0
// SYMBOL: _GLOBAL__sub_I__ZN11PolarConfig15instPolarConfigE
// DEMANGLED: _GLOBAL__sub_I__ZN11PolarConfig15instPolarConfigE  (148 B)

// ADDRESS: FIRMWAREEXE 0x0015c2c0
// SYMBOL: _ZN11PolarConfig21slot_disconnectDialogEv
// DEMANGLED: PolarConfig::slot_disconnectDialog()  (416 B)

// ADDRESS: FIRMWAREEXE 0x0015c460
// SYMBOL: _ZN11PolarConfig11receiveDataE7QString
// DEMANGLED: PolarConfig::receiveData(QString)  (524 B)

// ADDRESS: FIRMWAREEXE 0x0015c66c
// SYMBOL: _ZN11PolarConfig11eventFilterEP7QObjectP6QEvent
// DEMANGLED: PolarConfig::eventFilter(QObject*, QEvent*)  (956 B)

// ADDRESS: FIRMWAREEXE 0x0015ca28
// SYMBOL: _ZN11PolarConfigD1Ev
// DEMANGLED: PolarConfig::~PolarConfig()  (496 B; nm -S .symtab D1/D2 @0x0015ca28 size 0x1f0, D0 @0x0015cc20 -- VA even, Thumb LSB in value only; header ~PolarConfig @0x0015cc20 is D0)

// ADDRESS: FIRMWAREEXE 0x0015cc3c
// SYMBOL: _ZN11PolarConfig22disconnectedPolarCloudEv
// DEMANGLED: PolarConfig::disconnectedPolarCloud()  (572 B)

// ADDRESS: FIRMWAREEXE 0x0015ce78
// SYMBOL: _ZN11PolarConfig19connectedPolarCloudEv
// DEMANGLED: PolarConfig::connectedPolarCloud()  (572 B)

// ADDRESS: FIRMWAREEXE 0x0015d0b4
// SYMBOL: _ZN11PolarConfig15on_save_clickedEv
// DEMANGLED: PolarConfig::on_save_clicked()  (744 B)

// ADDRESS: FIRMWAREEXE 0x0015d39c
// SYMBOL: _ZN11PolarConfig11polarSwitchEv
// DEMANGLED: PolarConfig::polarSwitch()  (1688 B)

// ADDRESS: FIRMWAREEXE 0x0015da34
// SYMBOL: _ZN11PolarConfig29on_polarSelectShowBtn_clickedEv
// DEMANGLED: PolarConfig::on_polarSelectShowBtn_clicked()  (4 B; nm -S @0x0015da34 size 4, bound body in ff_batch7_ui.cpp -- listed so skeleton covers full STT_FILE run)

// ADDRESS: FIRMWAREEXE 0x0015da38
// SYMBOL: _ZN11PolarConfigC1EP7QWidget
// DEMANGLED: PolarConfig::PolarConfig(QWidget*)  (1534 B)

// ADDRESS: FIRMWAREEXE 0x0015e038
// SYMBOL: _ZN14Ui_PolarConfig7setupUiEP7QDialog
// DEMANGLED: Ui_PolarConfig::setupUi(QDialog*)  (3630 B)
