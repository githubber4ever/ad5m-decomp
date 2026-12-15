#ifndef REBREW_SCAFFOLD_GUIDERPRINTSTATE_H
#define REBREW_SCAFFOLD_GUIDERPRINTSTATE_H

// Consolidation note (2026-12-14): QDialog TU (guiderPrintState.cpp
// STT_FILE). Bodies are split across batch TUs, not one TU here:
// setLabelText @0x0019736c RELOC in ff_batch7_ui.cpp,
// on_home/on_again_clicked @0x00197374/@0x00197390 RELOC in
// ff_batch7_ui2.cpp, D0 @0x00197554 RELOC in ff_batch7_dtors.cpp,
// secondary thunks @0x0019754c/@0x00197568 RELOC in
// ff_batch9_qwidget_thunks.cpp, metaObject @0x0026d788 RELOC in
// moc_meta_object.cpp, qt_static_metacall(.part.0) @0x0026d79c/
// @0x0026d7ac RELOC/EXACT in moc_guider_print_state.cpp,
// qt_metacast @0x0026d7b4 RELOC in moc_metacast.cpp, qt_metacall
// @0x0026d7e0 RELOC in moc_metacast.cpp (moc_metacast.cpp rows
// carry -ffunction-sections, unlike the -O2 project rows -- do
// not merge with the -O2 Qt TU without flag compat check);
// D1/D2 @0x001973ac (416 B)
// and C1/C2 @0x00197570 (568 B) have no source binding yet
// (firstparty-matching lane). Header stays scaffold-only.
// Stock Ui_GuiderPrintState @0x001977a8 (_ZN19Ui_GuiderPrintState7setupUiEP7QDialog,
// WEAK): slots per ff_batch7_ui.cpp UiGuiderPrintState (setupUi
// store + setObjectName at each slot; setLabelText @0x19736c loads
// ui+0x20 showMessage). Spelled as the stock class (not Ui::
// struct) per the mangled symbol.
#include <stddef.h>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_GuiderPrintState {
public:
    QWidget *errorWidget;   // +0x00 "errorWidget" (QWidget)
    QLabel *msg;            // +0x04 "msg"
    QToolButton *again;     // +0x08 "again"
    QLabel *title;          // +0x0c "title"
    QWidget *successWidget; // +0x10 "successWidget"
    QToolButton *home;      // +0x14 "home"
    QLabel *title_2;        // +0x18 "title_2"
    QLabel *label;          // +0x1c "label"
    QLabel *showMessage;    // +0x20 "showMessage" (setLabelText loads [ui,#0x20])
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e1348, 12B OBJECT GLOBAL sec15 .rodata) & vtable (_ZTV @ 0x003e1358, 264B OBJECT GLOBAL sec15 .rodata: primary 57 slots + secondary +8 group below)
class GuiderPrintState : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e1288, super=QDialog via _ZN7QDialog16staticMetaObjectE @ 0x006a14c8 16B .bss; qt_meta_stringdata_GuiderPrintState @ 0x003e1298 56B LOCAL .rodata, qt_meta_data_GuiderPrintState @ 0x003e12d0 100B LOCAL .rodata; 2 slots on_home_clicked=0/on_again_clicked=1 per qt_metacall @ 0x0026d7e0)
public:
    // _ZN16GuiderPrintState16staticMetaObjectE @0x003e1288, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL35qt_meta_stringdata_GuiderPrintState
    // @0x003e1298 (56B), data _ZL29qt_meta_data_GuiderPrintState
    // @0x003e12d0 (100B), extradata
    // _ZN16GuiderPrintState25staticMetaObjectExtraDataE @0x003e1460 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN16GuiderPrintState20instGuiderPrintStateE
    // @0x006a2250, 4B OBJECT GLOBAL sec26 (.bss) (decl-only here).
    static GuiderPrintState *instGuiderPrintState;
    // QDialog head ends +0x14; ctor @0x197570 news Ui (0x24) ->
    // str [this,#0x14] (ff_batch7_ui.cpp / ff_batch10_ui_core.cpp
    // GuiderPrintState: ui +0x14, sizeof 0x18).
    Ui_GuiderPrintState *ui; // +0x14
    GuiderPrintState(QWidget *parent = 0, bool flag = false);
    ~GuiderPrintState();
    void setLabelText(QString text);
    // Qt4 moc trio redeclared (vtable slots 0-2; bodies in
    // moc_meta_object/moc_metacast/moc_guider_print_state TUs.
    // Without these a vtable-emitting includer inherits
    // QDialog/QObject slots; moc_guider_print_state.cpp already
    // spells this trio on its TU-local class for the same reason).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_home_clicked()
    //   slot:   on_again_clicked()
    void on_home_clicked();
    void on_again_clicked();

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d788: GuiderPrintState::metaObject() const
    // slot[ 1] @ 0x0026d7b4: GuiderPrintState::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d7e0: GuiderPrintState::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001973ac: GuiderPrintState::~GuiderPrintState()
    // slot[ 4] @ 0x00197554: GuiderPrintState::~GuiderPrintState()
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
    // --- Secondary vtable group (+8, QWidget/QPaintDevice, offset-to-top -8 @ 0x003e1444) ---
    // slot[0] @ 0x0019754c: _ZThn8_N16GuiderPrintStateD1Ev (non-virtual thunk to GuiderPrintState::~GuiderPrintState())
    // slot[1] @ 0x00197568: _ZThn8_N16GuiderPrintStateD0Ev (non-virtual thunk to GuiderPrintState::~GuiderPrintState())
    // slot[2] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv (UND thunk to QWidget::devType() const)
    // slot[3] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv (UND thunk to QWidget::paintEngine() const)
    // slot[4] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE (UND thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const)

    // --- Discovered methods (.symtab) ---
    // 0x0019736c (8 B) _ZN16GuiderPrintState12setLabelTextE7QString
    //   GuiderPrintState::setLabelText(QString);
    // 0x00197374 (28 B) _ZN16GuiderPrintState15on_home_clickedEv
    //   GuiderPrintState::on_home_clicked();
    // 0x00197390 (28 B) _ZN16GuiderPrintState16on_again_clickedEv
    //   GuiderPrintState::on_again_clicked();
    // 0x001973ac (416 B) _ZN16GuiderPrintStateD1Ev
    //   GuiderPrintState::~GuiderPrintState();
    // 0x001973ac (416 B) _ZN16GuiderPrintStateD2Ev
    //   GuiderPrintState::~GuiderPrintState();
    // 0x0019754c (8 B) _ZThn8_N16GuiderPrintStateD1Ev
    //   non-virtual thunk to GuiderPrintState::~GuiderPrintState();
    // 0x00197554 (18 B) _ZN16GuiderPrintStateD0Ev
    //   GuiderPrintState::~GuiderPrintState();
    // 0x00197568 (8 B) _ZThn8_N16GuiderPrintStateD0Ev
    //   non-virtual thunk to GuiderPrintState::~GuiderPrintState();
    // 0x00197570 (568 B) _ZN16GuiderPrintStateC2EP7QWidgetb
    //   GuiderPrintState::GuiderPrintState(QWidget*, bool);
    // 0x00197570 (568 B) _ZN16GuiderPrintStateC1EP7QWidgetb
    //   GuiderPrintState::GuiderPrintState(QWidget*, bool);
    // 0x0026d788 (20 B) _ZNK16GuiderPrintState10metaObjectEv
    //   GuiderPrintState::metaObject() const;
    // 0x0026d79c (16 B) _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   GuiderPrintState::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d7ac (8 B) _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderPrintState::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d7b4 (44 B) _ZN16GuiderPrintState11qt_metacastEPKc
    //   GuiderPrintState::qt_metacast(char const*);
    // 0x0026d7e0 (42 B) _ZN16GuiderPrintState11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderPrintState::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset pins (fail compile on drift; emit no code): ui str
// [this,#0x14] (ctor @0x197570, Ui new 0x24), setLabelText loads
// [ui,#0x20] @0x19736c. Spelled offsetof (identical constant;
// -Winvalid-offsetof still fires on polymorphic type).
typedef char guiderprintstate_assert_ui[(offsetof(GuiderPrintState, ui) == 0x14) ? 1 : -1];
typedef char guiderprintstate_assert_size[(sizeof(GuiderPrintState) == 0x18) ? 1 : -1];
typedef char guiderprintstate_assert_showmessage[(offsetof(Ui_GuiderPrintState, showMessage) == 0x20) ? 1 : -1];
typedef char guiderprintstate_assert_ui_size[(sizeof(Ui_GuiderPrintState) == 0x24) ? 1 : -1];

#endif // REBREW_SCAFFOLD_GUIDERPRINTSTATE_H
