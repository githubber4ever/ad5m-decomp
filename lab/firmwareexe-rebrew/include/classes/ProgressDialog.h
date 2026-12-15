#ifndef REBREW_SCAFFOLD_PROGRESSDIALOG_H
#define REBREW_SCAFFOLD_PROGRESSDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

namespace Ui {
struct ProgressDialog {
    QWidget *widget;           // +0x00 "widget" (setupUi @0xd3128)
    QProgressBar *progressBar; // +0x04 "progressBar" (setValue [ui,#4])
    QLabel *label;             // +0x08 "label" (setLabelText [ui,#8])
    QPushButton *ok;           // +0x0c "ok" (setupUi 20B alloc @0xd31d4, str [ui,#0xc]; setButtonText [ui,#12])
};
}

// TU provenance (lane-17 consolidation, re-verified 2026-12-15):
// class TU progressdialog.cpp (7/12 matched) -- setButtonText
// @0xd2a4c / setLabelText @0xd2a54 /
// on_ok_clicked @0xd2ab0 file-bound in ff_batch7_ui.cpp; setValue
// @0xd2a5c anchored there (toml RELOC row, no file= bind); setMax
// @0xd2ab4 body in ff_batch10_utils.cpp Qt-gated section (toml
// unbound row, -ffunction-sections -IQt cflags); D0 @0xd2e44 in
// ff_batch7_dtors.cpp; D1/ctor/setupUi have no toml row (see
// skeletons/progressdialog.cpp). Moc TU moc_progressdialog.cpp (4/4)
// metaObject @0x269b0c (moc_meta_object.cpp), qt_static_metacall
// @0x269b20 + qt_metacall @0x269b58 (ff_batch7_moc.cpp), qt_metacast
// @0x269b2c (moc_metacast.cpp) -- keep moc_* split separate.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d8c00) & vtable (_ZTV @ 0x003d8c10)
class ProgressDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d8b68, super=QDialog)
    // .symtab: instProgressDialog @0x6a1e04 4B .bss sec26; staticMetaObject @0x3d8b68 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26); qt_meta_stringdata_ProgressDialog @0x3d8b78 33B, qt_meta_data_ProgressDialog @0x3d8b9c 80B (signalcount 0).
    static ProgressDialog *instProgressDialog;
    static const QMetaObject staticMetaObject;
    // _ZN14ProgressDialog25staticMetaObjectExtraDataE @0x3d8d18 8B HIDDEN .rodata (SMO word3; Qt 4.8.6 moc extra-data block, paired with SMO @0x3d8b68 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
public:
    Ui::ProgressDialog *ui; // +0x14 (ctor @0xd2e60)
    int m_max;              // +0x18 (setValue [this,#0x18])
    ProgressDialog(QString text, QWidget *parent = 0);
    ~ProgressDialog();
    void setButtonText(QString text);
    void setLabelText(QString text);
    void setValue(int value);
    void setMax(int max);
    void on_ok_clicked();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_ok_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269b0c: ProgressDialog::metaObject() const
    // slot[ 1] @ 0x00269b2c: ProgressDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00269b58: ProgressDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000d2c60: ProgressDialog::~ProgressDialog()
    // slot[ 4] @ 0x000d2e44: ProgressDialog::~ProgressDialog()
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
    // 0x000d2a4c (8 B) _ZN14ProgressDialog13setButtonTextE7QString
    //   ProgressDialog::setButtonText(QString);
    // 0x000d2a54 (8 B) _ZN14ProgressDialog12setLabelTextE7QString
    //   ProgressDialog::setLabelText(QString);
    // 0x000d2a5c (82 B) _ZN14ProgressDialog8setValueEi
    //   ProgressDialog::setValue(int);
    // 0x000d2ab0 (4 B) _ZN14ProgressDialog13on_ok_clickedEv
    //   ProgressDialog::on_ok_clicked();
    // 0x000d2ab4 (428 B) _ZN14ProgressDialog6setMaxEi
    //   ProgressDialog::setMax(int);
    // 0x000d2c60 (476 B) _ZN14ProgressDialogD1Ev
    //   ProgressDialog::~ProgressDialog();
    // 0x000d2c60 (476 B) _ZN14ProgressDialogD2Ev
    //   ProgressDialog::~ProgressDialog();
    // 0x000d2e3c (8 B) _ZThn8_N14ProgressDialogD1Ev
    //   non-virtual thunk to ProgressDialog::~ProgressDialog();
    // 0x000d2e44 (18 B) _ZN14ProgressDialogD0Ev
    //   ProgressDialog::~ProgressDialog();
    // 0x000d2e58 (8 B) _ZThn8_N14ProgressDialogD0Ev
    //   non-virtual thunk to ProgressDialog::~ProgressDialog();
    // 0x000d2e60 (712 B) _ZN14ProgressDialogC1E7QStringP7QWidget
    //   ProgressDialog::ProgressDialog(QString, QWidget*);
    // 0x000d2e60 (712 B) _ZN14ProgressDialogC2E7QStringP7QWidget
    //   ProgressDialog::ProgressDialog(QString, QWidget*);
    // 0x00269b0c (20 B) _ZNK14ProgressDialog10metaObjectEv
    //   ProgressDialog::metaObject() const;
    // 0x00269b20 (10 B) _ZN14ProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ProgressDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269b2c (44 B) _ZN14ProgressDialog11qt_metacastEPKc
    //   ProgressDialog::qt_metacast(char const*);
    // 0x00269b58 (38 B) _ZN14ProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   ProgressDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char progressdialog_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char progressdialog_assert_ui[( __builtin_offsetof(ProgressDialog, ui) == 0x14) ? 1 : -1];
typedef char progressdialog_assert_m_max[( __builtin_offsetof(ProgressDialog, m_max) == 0x18) ? 1 : -1];
typedef char progressdialog_assert_ui_size[(sizeof(Ui::ProgressDialog) == 0x10) ? 1 : -1];
typedef char progressdialog_assert_size[(sizeof(ProgressDialog) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_PROGRESSDIALOG_H
