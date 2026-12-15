#ifndef REBREW_SCAFFOLD_CANCELDIALOG_H
#define REBREW_SCAFFOLD_CANCELDIALOG_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

// Ui_CancelDialog::setupUi @0x254470 (2206B) allocates 20B and
// stores widget/title/close/label/icon at +0x00..+0x10 (str
// [r4,#0/4/8/0xc/0x10] before setObjectName); setLabelText
// @0x253c08 loads [ui,#0x10] icon and [ui,#0xc] label through
// vptr+0x34 (QWidget::setVisible slot). Ctors: widget/title/label/
// icon share QLabel-family ctor PLT 0x30cd8 (title/label/icon) vs
// QWidget ctor PLT 0x313e8 (widget); close shares QToolButton ctor
// PLT 0x2efc8 with ff_batch7_ui.cpp UiMaintenanceDialog QToolButton
// slot. All slots are 4B pointers.
namespace Ui {
struct CancelDialog {
    QWidget *widget;     // +0x00 "widget"
    QLabel *title;       // +0x04 "title" (0x398a84)
    QToolButton *close;  // +0x08 "close" (0x39c19c)
    QLabel *label;       // +0x0c "label" ([ui,#0xc] setLabelText)
    QLabel *icon;        // +0x10 "icon" ([ui,#0x10] setLabelText)
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e766c) & vtable (_ZTV @ 0x003e7678)
class CancelDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e75b8, super=QDialog)
public:
    // Declarations mirror the evidenced Qt4 meta methods below
    // (qt_meta_data_CancelDialog @0x3e75f8 100B, methods=2:
    // sig_close idx0 flags=5, on_close_clicked idx1 flags=8) and
    // vtable slots 0-4 (_ZTV12CancelDialog @0x3e7678 264B: D1==D2
    // alias @0x253df8 (416B), D0 @0x253fa0 (18B)).
    static const QMetaObject staticMetaObject; // _ZN12CancelDialog16staticMetaObjectE @0x3e75b8 16B .rodata
    // _ZN12CancelDialog25staticMetaObjectExtraDataE @0x3e7780, 8B
    // OBJECT GLOBAL sec15 (.rodata) = {0, qt_static_metacall}
    // (SMO word3). Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32), not void*const[2];
    // decl-only here (definition in moc TU).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN12CancelDialog16instCancelDialogE @0x6a2560,
    // 4B OBJECT GLOBAL sec26 (.bss) = CancelDialog* (zero-init;
    // canonical print_ui.cpp). ExtraData
    // _ZN12CancelDialog25staticMetaObjectExtraDataE @0x3e7780 8B
    // .rodata; stringdata _ZL31qt_meta_stringdata_CancelDialog
    // @0x3e75c8 46B .rodata.
    static CancelDialog *instCancelDialog;
    // Layout (QDialog head 0x14 on ARM32 Qt 4.8.6): ctor
    // _ZN12CancelDialogC1E9Icon_Type7QStringS1_P7QWidget @0x253fbd
    // `movs r0,#20; bl operator new; str r0,[r4,#20]` allocates the
    // 20B Ui_CancelDialog and stores it at this+0x14; setLabelText
    // @0x253c08 loads [this,#20] then [ui,#16]/[ui,#12]. No further
    // data slot is evidenced in ctor/setLabelText/setStateClear, so
    // no tail member is invented.
    Ui::CancelDialog *ui; // +0x14
    CancelDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    void sig_close();
    void on_close_clicked();
    ~CancelDialog();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_close()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271d84: CancelDialog::metaObject() const
    // slot[ 1] @ 0x00271dc8: CancelDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00271df4: CancelDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00253df8: CancelDialog::~CancelDialog()
    // slot[ 4] @ 0x00253fa0: CancelDialog::~CancelDialog()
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

    // --- Discovered methods (.symtab) ---
    // 0x00253c08 (456 B) _ZN12CancelDialog12setLabelTextE9Icon_Type7QString
    //   CancelDialog::setLabelText(Icon_Type, QString);
    // 0x00253dd0 (18 B) _ZN12CancelDialog13setStateClearEv
    //   CancelDialog::setStateClear();
    // 0x00253de4 (18 B) _ZN12CancelDialog16on_close_clickedEv
    //   CancelDialog::on_close_clicked();
    // 0x00253df8 (416 B) _ZN12CancelDialogD2Ev
    //   CancelDialog::~CancelDialog();
    // 0x00253df8 (416 B) _ZN12CancelDialogD1Ev
    //   CancelDialog::~CancelDialog();
    // 0x00253f98 (8 B) _ZThn8_N12CancelDialogD1Ev
    //   non-virtual thunk to CancelDialog::~CancelDialog();
    // 0x00253fa0 (18 B) _ZN12CancelDialogD0Ev
    //   CancelDialog::~CancelDialog();
    // 0x00253fb4 (8 B) _ZThn8_N12CancelDialogD0Ev
    //   non-virtual thunk to CancelDialog::~CancelDialog();
    // 0x00253fbc (1202 B) _ZN12CancelDialogC2E9Icon_Type7QStringS1_P7QWidget
    //   CancelDialog::CancelDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00253fbc (1202 B) _ZN12CancelDialogC1E9Icon_Type7QStringS1_P7QWidget
    //   CancelDialog::CancelDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00271d84 (20 B) _ZNK12CancelDialog10metaObjectEv
    //   CancelDialog::metaObject() const;
    // 0x00271d98 (30 B) _ZN12CancelDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CancelDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271db8 (16 B) _ZN12CancelDialog9sig_closeEv
    //   CancelDialog::sig_close();
    // 0x00271dc8 (44 B) _ZN12CancelDialog11qt_metacastEPKc
    //   CancelDialog::qt_metacast(char const*);
    // 0x00271df4 (46 B) _ZN12CancelDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CancelDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset/sizeof pins (setupUi @0x254470 20B Ui; ctor str [r4,#20]).
// sizeof 0x18: QDialog head 0x14 + sole ui ptr; caller allocation
// (operator new(0x18) @0x253fee in ctor @0x253fbc) confirms no tail.
typedef char rebrew_assert_CancelDialog_sizeof[(sizeof(CancelDialog) == 0x18) ? 1 : -1];
typedef char rebrew_assert_CancelDialog_ui_offset[(offsetof(CancelDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_Ui_CancelDialog_sizeof[(sizeof(Ui::CancelDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_Ui_CancelDialog_icon_offset[(offsetof(Ui::CancelDialog, icon) == 0x10) ? 1 : -1];

#endif // REBREW_SCAFFOLD_CANCELDIALOG_H
