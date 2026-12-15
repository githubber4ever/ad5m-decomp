#ifndef REBREW_SCAFFOLD_ERRORDIALOG_H
#define REBREW_SCAFFOLD_ERRORDIALOG_H

#include <QtCore/QMetaObject>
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

// Icon_Type switch evidence (setLabelText @0x23650c: cmp r1,#3;
// tbb [pc,r1] @0x23651e): 0 -> @0x2365dc + fail.png @0x3a9770,
// 1 -> @0x236608 + success.png @0x3a97e4, 2 -> @0x236580 +
// success.png, >2/default -> @0x236666 + success.png. No
// enumerator names are evidenced (numeric spellings kept, cf.
// CancelDialog.h/ConfirmDialog.h).

// Ui_ErrorDialog::setupUi @0x236d60 allocates 20B and stores
// widget/title/close/label/icon at +0x00..+0x10 (str [r4,#0/4/8/0xc/0x10]
// before each setObjectName "widget" @0x39e884 / "title" @0x398a84 /
// "close" @0x39c19c / "label" @0x39ed8c / "icon" @0x3c7928); ctors:
// widget QWidget PLT 0x313e8, title/label/icon QLabel 0x30cd8,
// close QToolButton 0x2efc8 (same ctor letters as
// Ui_CancelDialog::setupUi @0x254470, whose setLabelText loads
// [ui,#0x10] icon / [ui,#0xc] label -- cf. CancelDialog.h). Here
// setLabelText @0x23650c loads [ui,#16]/#12; on_close_clicked
// @0x2366d4 (18B) touches no ui slot.
namespace Ui {
struct ErrorDialog {
    QWidget *widget;     // +0x00 "widget"
    QLabel *title;       // +0x04 "title"
    QToolButton *close;  // +0x08 "close"
    QLabel *label;       // +0x0c "label"
    QLabel *icon;        // +0x10 "icon"
};
}

// TU provenance (lane-17 consolidation, re-verified 2026-12-15):
// class TU errorDialog.cpp (4/9 matched) -- on_close_clicked
// @0x2366d4 file-bound in
// ff_batch7_ui2.cpp, D0 @0x236890 in ff_batch7_dtors.cpp;
// setLabelText @0x23650c, D1/D2 @0x2366e8, ctor @0x2368ac have no
// toml row (see skeletons/errorDialog.cpp). Moc TU
// moc_errorDialog.cpp (5/6): metaObject @0x2717dc
// (moc_meta_object.cpp), qt_static_metacall @0x2717f0
// (ff_batch7_moc.cpp), sigClose @0x271810 (moc_ui_signals.cpp),
// qt_metacast @0x271820 (moc_metacast.cpp), qt_metacall @0x27184c
// (moc_metacall.cpp) -- keep split separate from this class TU.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e63a0) & vtable (_ZTV @ 0x003e63b0)
class ErrorDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e62f0, super=QDialog)
    // .symtab: instErrorDialog @0x6a24d0 4B .bss sec26; staticMetaObject @0x3e62f0 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26); qt_meta_stringdata_ErrorDialog @0x3e6300 44B, qt_meta_data_ErrorDialog @0x3e632c 100B (signalcount 1: sigClose index 0).
    static ErrorDialog *instErrorDialog;
    static const QMetaObject staticMetaObject;
    // _ZN11ErrorDialog25staticMetaObjectExtraDataE @0x3e64b8 8B HIDDEN .rodata (SMO word3; Qt 4.8.6 moc extra-data block, paired with SMO @0x3e62f0 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
public:
    // Layout (skeletons/errorDialog.cpp, cf. CancelDialog.h):
    // ctor @0x2368ac new 20B Ui, str [this,#20] -> ui +0x14
    // (real QDialog head 0x14); setLabelText @0x23650c [ui,#16/#12].
    Ui::ErrorDialog *ui; // +0x14
    ErrorDialog(Icon_Type type, QString title, QString text, QWidget *parent = 0);
    ~ErrorDialog();
    void setLabelText(Icon_Type type, QString text);
    void sigClose();
    void on_close_clicked();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigClose()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002717dc: ErrorDialog::metaObject() const
    // slot[ 1] @ 0x00271820: ErrorDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0027184c: ErrorDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x002366e8: ErrorDialog::~ErrorDialog()
    // slot[ 4] @ 0x00236890: ErrorDialog::~ErrorDialog()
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
    // 0x0023650c (456 B) _ZN11ErrorDialog12setLabelTextE9Icon_Type7QString
    //   ErrorDialog::setLabelText(Icon_Type, QString);
    // 0x002366d4 (18 B) _ZN11ErrorDialog16on_close_clickedEv
    //   ErrorDialog::on_close_clicked();
    // 0x002366e8 (416 B) _ZN11ErrorDialogD1Ev
    //   ErrorDialog::~ErrorDialog();
    // 0x002366e8 (416 B) _ZN11ErrorDialogD2Ev
    //   ErrorDialog::~ErrorDialog();
    // 0x00236888 (8 B) _ZThn8_N11ErrorDialogD1Ev
    //   non-virtual thunk to ErrorDialog::~ErrorDialog();
    // 0x00236890 (18 B) _ZN11ErrorDialogD0Ev
    //   ErrorDialog::~ErrorDialog();
    // 0x002368a4 (8 B) _ZThn8_N11ErrorDialogD0Ev
    //   non-virtual thunk to ErrorDialog::~ErrorDialog();
    // 0x002368ac (1202 B) _ZN11ErrorDialogC1E9Icon_Type7QStringS1_P7QWidget
    //   ErrorDialog::ErrorDialog(Icon_Type, QString, QString, QWidget*);
    // 0x002368ac (1202 B) _ZN11ErrorDialogC2E9Icon_Type7QStringS1_P7QWidget
    //   ErrorDialog::ErrorDialog(Icon_Type, QString, QString, QWidget*);
    // 0x002717dc (20 B) _ZNK11ErrorDialog10metaObjectEv
    //   ErrorDialog::metaObject() const;
    // 0x002717f0 (30 B) _ZN11ErrorDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ErrorDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271810 (16 B) _ZN11ErrorDialog8sigCloseEv
    //   ErrorDialog::sigClose();
    // 0x00271820 (44 B) _ZN11ErrorDialog11qt_metacastEPKc
    //   ErrorDialog::qt_metacast(char const*);
    // 0x0027184c (46 B) _ZN11ErrorDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   ErrorDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char errordialog_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char errordialog_assert_ui[( __builtin_offsetof(ErrorDialog, ui) == 0x14) ? 1 : -1];
typedef char errordialog_assert_ui_size[(sizeof(Ui::ErrorDialog) == 0x14) ? 1 : -1];
typedef char errordialog_assert_size[(sizeof(ErrorDialog) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_ERRORDIALOG_H
