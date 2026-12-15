#ifndef REBREW_SCAFFOLD_NETWORKMODE_H
#define REBREW_SCAFFOLD_NETWORKMODE_H

#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <stddef.h>

// TU boundary (consolidation review): types-only header, no
// ownership. Bound bodies stay in their current TUs (no VA moved;
// rehome needs a toml rebind + destination edit out of scope):
// networkMode.cpp app bodies in ff_batch7_ui.cpp (sole owner of
// Ui::NetworkMode::switchMode per ff_batch9_moc15.cpp header;
// tu-coverage.txt networkMode.cpp 5/12), moc_networkMode.cpp
// (5/6, 148B) qt_static_metacall @0x00270304(.part.1)/0x0027031c +
// IPA-edge qt_metacall in ff_batch9_moc15.cpp, qt_metacast in
// moc_metacast.cpp, tracked qt_metacall @0x00270350 in
// moc_metacall.cpp, metaObject @0x002702f0 in moc_meta_object.cpp.
// All -O2; keep moc_* separated by method, do not merge -O0 TUs.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e52f4, 12B OBJECT sec15
// (.rodata)) & vtable (_ZTV @ 0x003e5300, 264B OBJECT sec15 (.rodata)).
// Qt4 meta-object: staticMetaObject @0x003e5210 (16B, sec15) =
// {super _ZN7QDialog16staticMetaObjectE, stringdata
// _ZL30qt_meta_stringdata_NetworkMode @0x003e5220 (74B, sec15),
// data _ZL24qt_meta_data_NetworkMode @0x003e526c (120B, sec15;
// rev6, methodCount 3, signalCount 0), extraData
// _ZN11NetworkMode25staticMetaObjectExtraDataE @0x003e5408 (8B)}.
class NetworkMode : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5210, super=QDialog)
    // .symtab: instNetworkMode @0x6a239c 4B .bss sec26; staticMetaObject
    // @0x3e5210 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8 .bss sec26, in imported Qt lib); declared-only.
    static NetworkMode *instNetworkMode;
    static const QMetaObject staticMetaObject;
public:
    // Verified layout (canonical TUs: ff_batch7_ui.cpp
    // UiNetworkMode sole owner + ff_batch9_moc15.cpp
    // Ui::NetworkMode, both from Ui_NetworkMode::setupUi
    // @0x1e6f34 store order; settings_ui.cpp ctor records the
    // 32B Ui alloc (new 32) @0x1e6a9a; QDialog base 0x14B, ui
    // ptr at +0x14). Field types proven by ctor PLT + store
    // order in @0x1e6f34 (r4=Ui this): +0x00 QWidgetC1 PLT
    // 0x313e8; +0x04 QLabelC1 PLT 0x30cd8; +0x08 QPushButtonC1
    // PLT 0x322c8 ("title" @0x398a84); +0x0c QPushButtonC1
    // ("label" @0x39ed8c, same PUSHBUTTON stylesheet); +0x10
    // QToolButtonC1 PLT 0x2efc8 ("switchMode" @0x3c422c) --
    // enableSwitch @0x1e68a0 loads [ui,#0x10] for setEnabled;
    // +0x14 QPushButtonC1 ("title_2" @0x3bc0fc); +0x18
    // QPushButtonC1 ("code" @0x3c7c58); +0x1c QToolButtonC1
    // ("reflash" @0x3c42bc; QPushButton stylesheet
    // @0x3c42c4 applied after). Supersedes QLabel guesses
    // for @+0x0c/+0x1c in ff_batch9_moc15.cpp (out of lane).
    struct Ui {
        QWidget *heatWidget;      // +0x00 objectName "heatWidget" (QWidgetC1 0x313e8)
        QLabel *description;      // +0x04 objectName "description" (QLabelC1 0x30cd8)
        QPushButton *title;       // +0x08 objectName "title" (QPushButtonC1 0x322c8)
        QPushButton *label;       // +0x0c objectName "label" (QPushButtonC1 0x322c8)
        QToolButton *switchMode;  // +0x10 objectName "switchMode" (QToolButtonC1 0x2efc8)
        QPushButton *title_2;     // +0x14 objectName "title_2" (QPushButtonC1 0x322c8)
        QPushButton *code;        // +0x18 objectName "code" (QPushButtonC1 0x322c8)
        QToolButton *reflash;     // +0x1c objectName "reflash" (QToolButtonC1 0x2efc8)
    };  // sizeof 0x20 (32B alloc in ctor @0x1e6a9a)
    Ui *ui;                       // +0x14 allocated in ctor
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_switchMode_clicked()
    //   slot:   on_reflash_clicked()
    //   slot:   enableSwitch()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002702f0: NetworkMode::metaObject() const
    // slot[ 1] @ 0x00270324: NetworkMode::qt_metacast(char const*)
    // slot[ 2] @ 0x00270350: NetworkMode::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001e68b0: NetworkMode::~NetworkMode()
    // slot[ 4] @ 0x001e6a58: NetworkMode::~NetworkMode()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()
    // Secondary QPaintDevice vtable group (offset-to-top -8, for
    // the QWidget subobject at +8; _ZTV11NetworkMode @0x003e5300
    // 264B OBJECT sec15 (.rodata) = 8B header + 57 primary +
    // 8B secondary header + 5 entries):
    // slot[57] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e52f4: _ZTI11NetworkMode
    // slot[59] @ 0x001e6a50: non-virtual thunk to NetworkMode::~NetworkMode() [D1] (_ZThn8_N11NetworkModeD1Ev)
    // slot[60] @ 0x001e6a6c: non-virtual thunk to NetworkMode::~NetworkMode() [D0] (_ZThn8_N11NetworkModeD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001e63a0 (414 B) _ZN11NetworkMode13createPrintIdEv
    //   NetworkMode::createPrintId();
    // 0x001e6540 (862 B) _ZN11NetworkMode21on_switchMode_clickedEv
    //   NetworkMode::on_switchMode_clicked();
    // 0x001e68a0 (10 B) _ZN11NetworkMode12enableSwitchEv
    //   NetworkMode::enableSwitch();
    // 0x001e68ac (4 B) _ZN11NetworkMode18on_reflash_clickedEv
    //   NetworkMode::on_reflash_clicked();
    // 0x001e68b0 (416 B) _ZN11NetworkModeD1Ev
    //   NetworkMode::~NetworkMode();
    // 0x001e68b0 (416 B) _ZN11NetworkModeD2Ev
    //   NetworkMode::~NetworkMode();
    // 0x001e6a58 (18 B) _ZN11NetworkModeD0Ev
    //   NetworkMode::~NetworkMode();
    // 0x001e6a50 (8 B) _ZThn8_N11NetworkModeD1Ev
    //   non-virtual thunk to NetworkMode::~NetworkMode();
    // 0x001e6a6c (8 B) _ZThn8_N11NetworkModeD0Ev
    //   non-virtual thunk to NetworkMode::~NetworkMode();
    // 0x001e6a74 (1216 B) _ZN11NetworkModeC2EP7QWidget
    //   NetworkMode::NetworkMode(QWidget*);
    // 0x001e6a74 (1216 B) _ZN11NetworkModeC1EP7QWidget
    //   NetworkMode::NetworkMode(QWidget*);
    // 0x002702f0 (20 B) _ZNK11NetworkMode10metaObjectEv
    //   NetworkMode::metaObject() const;
    // 0x00270304 (24 B) _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   NetworkMode::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0027031c (8 B) _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NetworkMode::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00270324 (44 B) _ZN11NetworkMode11qt_metacastEPKc
    //   NetworkMode::qt_metacast(char const*);
    // 0x00270350 (38 B) _ZN11NetworkMode11qt_metacallEN11QMetaObject4CallEiPPv
    //   NetworkMode::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified layout pins (staged Qt 4.8.6 headers, ARM32):
// QDialog base 0x14 + Ui* = sizeof 0x18 (settings_ui.cpp
// _Znwj #24 in showNetworkMode @0x78236); Ui 8 pointers = 0x20
// (32B alloc in ctor). ILP32-only: LP64 hosts widen pointers.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char nm_assert_size[(sizeof(NetworkMode) == 0x18) ? 1 : -1];
typedef char nm_assert_ui_size[(sizeof(NetworkMode::Ui) == 0x20) ? 1 : -1];
typedef char nm_assert_ui_off[(offsetof(NetworkMode, ui) == 0x14) ? 1 : -1];
typedef char nm_assert_switch[(offsetof(NetworkMode::Ui, switchMode) == 0x10) ? 1 : -1];
typedef char nm_assert_heat[(offsetof(NetworkMode::Ui, heatWidget) == 0x00) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_NETWORKMODE_H
// LIBRARY re-audit 2026-12-15: Qt 4.8.6 DT_NEEDED, staged headers emit no LIBRARY rows for this TU; bound moc/app bodies are first-party FUNCTION.

