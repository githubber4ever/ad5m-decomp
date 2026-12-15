#ifndef REBREW_SCAFFOLD_SHOWFIRMWARELOGS_H
#define REBREW_SCAFFOLD_SHOWFIRMWARELOGS_H

#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
// LIBRARY attribution (re-verified 2026-12-15): ShowFirmwareLogs::
// bodies are first-party FlashForge FUNCTION, never Qt 4.8.6
// LIBRARY (Qt is DT_NEEDED); header is declaration-only.

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dffac) & vtable (_ZTV @ 0x003dffb8)
class ShowFirmwareLogs : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6: staticMetaObject @ 0x003dff10, qt_meta_data @ 0x003dff48, qt_meta_stringdata @ 0x003dff20, super=QDialog)
public:
    // _ZN16ShowFirmwareLogs16staticMetaObjectE @0x003dff10, 16B OBJECT
    // (.rodata) = {super _ZN7QDialog16staticMetaObjectE @0x006a14c8,
    // stringdata @0x003dff20 (37B), data @0x003dff48 (rev6, methodCount 1,
    // signalCount 0), extradata @0x003e00c0 (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN16ShowFirmwareLogs25staticMetaObjectExtraDataE @0x003e00c0,
    // 8B OBJECT GLOBAL HIDDEN (.rodata): {0, qt_static_metacall
    // @0x0026d0b4}. Declared-only here.
    static const void *const staticMetaObjectExtraData[2];
    // Singleton _ZN16ShowFirmwareLogs20instShowFirmwareLogsE @0x006a21d0,
    // 4B OBJECT GLOBAL (.bss) = ShowFirmwareLogs* (.symtab-verified).
    static ShowFirmwareLogs *instShowFirmwareLogs;
    // --- Canonical member layout (QDialog head 0x14B in canonical
    // TUs: Ui* ui at +0x14, per ff_batch10_ui_core.cpp DelayDialog
    // UiLabel12* ui +0x14 and siblings). Ui_ShowFirmwareLogs::setupUi
    // @0x001851c0 (alloc 0x1cB in ctor @0x00184d8c) stores seven
    // pointer slots in order, each followed by setObjectName with
    // the slot name (movw/movt string VA then str r5,[r4,#off]):
    // +0x00 "widget" (QWidgetC1 @0x313e8), +0x04 "title" (QLabel
    // @0x30cd8), +0x08 "back" (QToolButton @0x2efc8), +0x0c
    // "label" (QLabel), +0x10 "records" (QLabel), +0x14
    // "description" (ctor PLT @0x2f52c), +0x18 "title_3" (QLabel).
    // setDescription @0x00184fb0 loads [this,#0x14] (ui) then
    // [ui,#0x14] and calls QLabel::setText (blx @0x30264) --
    // description is the +0x14 slot setText target, not +0x00.
    // The +0x14 QWidget ctor PLT is undecodable from PLT bytes
    // alone; typed QWidget* (pointer-only, declarations emit no
    // code in this scaffold header). ---
    struct Ui {
        QWidget *widget;     // +0x00 "widget"
        QLabel *title;       // +0x04 "title"
        QToolButton *back;   // +0x08 "back" (on_back_clicked sender)
        QLabel *label;       // +0x0c "label"
        QLabel *records;     // +0x10 "records"
        QWidget *description; // +0x14 "description" (setDescription setText @0x00184fb0)
        QLabel *title_3;     // +0x18 "title_3"
    };
    Ui *ui; // +0x14 (QDialog 20B head: QObject 8B + QWidget/QDialog pad)
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_back_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d0a0: ShowFirmwareLogs::metaObject() const
    // slot[ 1] @ 0x0026d0c0: ShowFirmwareLogs::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d0ec: ShowFirmwareLogs::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00184ba8: ShowFirmwareLogs::~ShowFirmwareLogs()
    // slot[ 4] @ 0x00184d70: ShowFirmwareLogs::~ShowFirmwareLogs()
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
    // Secondary QPaintDevice vtable @ _ZTV16ShowFirmwareLogs+0xec (word59 offset-to-top=-8, word60 ZTI; 264B total):
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003dffac: _ZTI16ShowFirmwareLogs
    // slot[59] @ 0x00184d68: non-virtual thunk to ShowFirmwareLogs::~ShowFirmwareLogs() (_ZThn8_N16ShowFirmwareLogsD1Ev)
    // slot[60] @ 0x00184d84: non-virtual thunk to ShowFirmwareLogs::~ShowFirmwareLogs() (_ZThn8_N16ShowFirmwareLogsD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x00184ba4 (4 B) _ZN16ShowFirmwareLogs15on_back_clickedEv
    //   ShowFirmwareLogs::on_back_clicked();
    // 0x00184ba8 (448 B) _ZN16ShowFirmwareLogsD1Ev
    //   ShowFirmwareLogs::~ShowFirmwareLogs();
    // 0x00184ba8 (448 B) _ZN16ShowFirmwareLogsD2Ev
    //   ShowFirmwareLogs::~ShowFirmwareLogs();
    // 0x00184d68 (8 B) _ZThn8_N16ShowFirmwareLogsD1Ev
    //   non-virtual thunk to ShowFirmwareLogs::~ShowFirmwareLogs();
    // 0x00184d70 (18 B) _ZN16ShowFirmwareLogsD0Ev
    //   ShowFirmwareLogs::~ShowFirmwareLogs();
    // 0x00184d84 (8 B) _ZThn8_N16ShowFirmwareLogsD0Ev
    //   non-virtual thunk to ShowFirmwareLogs::~ShowFirmwareLogs();
    // 0x00184d8c (548 B) _ZN16ShowFirmwareLogsC1EP7QWidget
    //   ShowFirmwareLogs::ShowFirmwareLogs(QWidget*);
    // 0x00184d8c (548 B) _ZN16ShowFirmwareLogsC2EP7QWidget
    //   ShowFirmwareLogs::ShowFirmwareLogs(QWidget*);
    // 0x00184fb0 (528 B) _ZN16ShowFirmwareLogs14setDescriptionE7QString
    //   ShowFirmwareLogs::setDescription(QString);
    // 0x0026d0a0 (20 B) _ZNK16ShowFirmwareLogs10metaObjectEv
    //   ShowFirmwareLogs::metaObject() const;
    // 0x0026d0b4 (10 B) _ZN16ShowFirmwareLogs18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ShowFirmwareLogs::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d0c0 (44 B) _ZN16ShowFirmwareLogs11qt_metacastEPKc
    //   ShowFirmwareLogs::qt_metacast(char const*);
    // 0x0026d0ec (38 B) _ZN16ShowFirmwareLogs11qt_metacallEN11QMetaObject4CallEiPPv
    //   ShowFirmwareLogs::qt_metacall(QMetaObject::Call, int, void**);
};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_ShowFirmwareLogs_ui_0x14[
    (__builtin_offsetof(ShowFirmwareLogs, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_ShowFirmwareLogs_description_0x14[
    (__builtin_offsetof(ShowFirmwareLogs::Ui, description) == 0x14) ? 1 : -1];
typedef char rebrew_assert_ShowFirmwareLogs_Ui_sizeof_0x1c[
    (sizeof(ShowFirmwareLogs::Ui) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_ShowFirmwareLogs_sizeof_0x18[
    (sizeof(ShowFirmwareLogs) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_SHOWFIRMWARELOGS_H
