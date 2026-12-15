#ifndef REBREW_SCAFFOLD_RECOVERYPROGRESSDIALOG_H
#define REBREW_SCAFFOLD_RECOVERYPROGRESSDIALOG_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QWidget>

namespace Ui {
struct RecoveryProgressDialog {
    QWidget *widget;           // +0x00 "widget" (setupUi @0x253708)
    QProgressBar *progressBar; // +0x04 "progressBar" (setValue [ui,#4])
    QLabel *label;             // +0x08 "label" (setLabelText [ui,#8])
    // No further members: setupUi @0x253708 allocates exactly
    // 12B (Ui_RecoveryProgressDialog::setupUi rx 0x3d1a80); the
    // +0x0c/+0x10 tail slots previously listed here were invented
    // and contradicted the 12B allocation + 3 stores str [r?,#0/4/8].
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7498) & vtable (_ZTV @ 0x003e74a8)
class RecoveryProgressDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7418, super=QDialog)
public:
    // Declarations mirror vtable slots 0-4 below (_ZTV22-
    // RecoveryProgressDialog @0x3e74a8 264B: D1==D2 alias @0x253240
    // (476B), D0 @0x253424 (18B)). Meta declares ZERO methods
    // (qt_meta_data_RecoveryProgressDialog @0x3e7440 60B,
    // methodCount=0), so no signal/slot is declared here.
    static const QMetaObject staticMetaObject; // _ZN22RecoveryProgressDialog16staticMetaObjectE @0x3e7418 16B .rodata
    // _ZN22RecoveryProgressDialog25staticMetaObjectExtraDataE
    // @0x3e75b0, 8B OBJECT GLOBAL sec15 (.rodata) = {0,
    // qt_static_metacall} (SMO word3). Real Qt 4.8.6 type is
    // QMetaObjectExtraData {objects*, static_metacall} (8B ARM32),
    // not void*const[2]; decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN22RecoveryProgressDialog26instRecoveryProgressDialogE
    // @0x6a2558, 4B OBJECT GLOBAL sec26 (.bss) =
    // RecoveryProgressDialog* (zero-init; canonical print_ui.cpp).
    // ExtraData _ZN22RecoveryProgressDialog25staticMetaObjectExtraDataE
    // @0x3e75b0 8B .rodata; stringdata
    // _ZL41qt_meta_stringdata_RecoveryProgressDialog @0x3e7428 24B
    // .rodata.
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    // Layout: Ui* ui +0x14 (setupUi @0x253708), int m_max +0x18
    // (setValue @0x253040 divides by [this,#0x18]; ctor stores 1
    // at +0x18 @0x2535f6, progressBar setMaximum(100) @0x253608),
    // then two QString members +0x1c/+0x20: ctor stores
    // QString::shared_null (0x6a1598) + ldrex-inc into
    // [this,#0x1c]/[this,#0x20] @0x253474/@0x253488 (reverse member
    // init order), D1 derefs/cleans [this,#0x20] then [this,#0x1c]
    // @0x253356/@0x253372 before QDialog dtor. Names m_text/
    // m_title follow ctor-arg order (QString text, QWidget*):
    // second QString (+0x20) is constructed first-initialized
    // last? Member reverse-destruction proves +0x20 declared
    // after +0x1c; exact source names unrecovered (no access in
    // recovered bodies), so evidenced m_text (+0x1c, matches
    // setLabelText arg) / m_str (+0x20, second ctor QString temp)
    // are placeholders pending DWARF/name evidence -- offsets/types
    // are binary-proven, names are not. Zero meta methods, so
    // setLabelText/setValue are plain (non-slot) helpers.
    Ui::RecoveryProgressDialog *ui; // +0x14
    int m_max;                      // +0x18
    QString m_text;                 // +0x1c (ctor shared_null @0x253474; D1 @0x253372)
    QString m_str;                  // +0x20 (ctor shared_null @0x253488; D1 @0x253356)
    RecoveryProgressDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    void setValue(int value);
    void setMax(int max);
    ~RecoveryProgressDialog();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271d40: RecoveryProgressDialog::metaObject() const
    // slot[ 1] @ 0x00271d54: RecoveryProgressDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00271d80: RecoveryProgressDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00253240: RecoveryProgressDialog::~RecoveryProgressDialog()
    // slot[ 4] @ 0x00253424: RecoveryProgressDialog::~RecoveryProgressDialog()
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
    // 0x00253038 (8 B) _ZN22RecoveryProgressDialog12setLabelTextE7QString
    //   RecoveryProgressDialog::setLabelText(QString);
    // 0x00253040 (82 B) _ZN22RecoveryProgressDialog8setValueEi
    //   RecoveryProgressDialog::setValue(int);
    // 0x00253094 (428 B) _ZN22RecoveryProgressDialog6setMaxEi
    //   RecoveryProgressDialog::setMax(int);
    // 0x00253240 (476 B) _ZN22RecoveryProgressDialogD2Ev
    //   RecoveryProgressDialog::~RecoveryProgressDialog();
    // 0x00253240 (476 B) _ZN22RecoveryProgressDialogD1Ev
    //   RecoveryProgressDialog::~RecoveryProgressDialog();
    // 0x0025341c (8 B) _ZThn8_N22RecoveryProgressDialogD1Ev
    //   non-virtual thunk to RecoveryProgressDialog::~RecoveryProgressDialog();
    // 0x00253424 (18 B) _ZN22RecoveryProgressDialogD0Ev
    //   RecoveryProgressDialog::~RecoveryProgressDialog();
    // 0x00253438 (8 B) _ZThn8_N22RecoveryProgressDialogD0Ev
    //   non-virtual thunk to RecoveryProgressDialog::~RecoveryProgressDialog();
    // 0x00253440 (712 B) _ZN22RecoveryProgressDialogC2E7QStringP7QWidget
    //   RecoveryProgressDialog::RecoveryProgressDialog(QString, QWidget*);
    // 0x00253440 (712 B) _ZN22RecoveryProgressDialogC1E7QStringP7QWidget
    //   RecoveryProgressDialog::RecoveryProgressDialog(QString, QWidget*);
    // 0x00271d3c (2 B) _ZN22RecoveryProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   RecoveryProgressDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271d40 (20 B) _ZNK22RecoveryProgressDialog10metaObjectEv
    //   RecoveryProgressDialog::metaObject() const;
    // 0x00271d54 (44 B) _ZN22RecoveryProgressDialog11qt_metacastEPKc
    //   RecoveryProgressDialog::qt_metacast(char const*);
    // 0x00271d80 (4 B) _ZN22RecoveryProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   RecoveryProgressDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset/sizeof pins (setupUi @0x253708 12B Ui; ui +0x14, m_max +0x18,
// QStrings +0x1c/+0x20; sizeof 0x24 = 0x14 head + 4+4+4+4 tail).
typedef char rebrew_assert_RecoveryProgressDialog_sizeof[(sizeof(RecoveryProgressDialog) == 0x24) ? 1 : -1];
typedef char rebrew_assert_RecoveryProgressDialog_ui_offset[(offsetof(RecoveryProgressDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_RecoveryProgressDialog_m_max_offset[(offsetof(RecoveryProgressDialog, m_max) == 0x18) ? 1 : -1];
typedef char rebrew_assert_RecoveryProgressDialog_m_text_offset[(offsetof(RecoveryProgressDialog, m_text) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_RecoveryProgressDialog_m_str_offset[(offsetof(RecoveryProgressDialog, m_str) == 0x20) ? 1 : -1];
typedef char rebrew_assert_Ui_RecoveryProgressDialog_sizeof[(sizeof(Ui::RecoveryProgressDialog) == 0x0c) ? 1 : -1];

#endif // REBREW_SCAFFOLD_RECOVERYPROGRESSDIALOG_H
