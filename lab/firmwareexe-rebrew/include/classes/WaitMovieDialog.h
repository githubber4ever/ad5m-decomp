#ifndef REBREW_SCAFFOLD_WAITMOVIEDIALOG_H
#define REBREW_SCAFFOLD_WAITMOVIEDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>
#include <stdint.h>

class QMovie;

// Canonical ::UiWaitMovieDialog (ctor-inlined setupUi @0xd2320:
// widget @ui+0x00, label @ui+0x04, showMessage @ui+0x08; 12B Ui
// alloc; cf. ff_batch11_moreinfo.cpp UiWaitMovieDialog /
// ff_batch7_ui.cpp UiShowMessage8, identical offsets/names).
// No Ui_*::setupUi symbol exists for this class (inlined), so
// the global UiWaitMovieDialog spelling of the matching TU is
// kept; no Ui:: namespace is evidenced.
struct UiWaitMovieDialog {
    QWidget *widget;     // +0x00 "widget"
    QLabel *label;       // +0x04 "label"
    QLabel *showMessage; // +0x08 "showMessage" (setLabelText @0xd2128 ldr [ui,#8])
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d8a4c) & vtable (_ZTV @ 0x003d8a58)
class WaitMovieDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d89d8, super=QDialog)
public:
    // .symtab: instWaitMovieDialog @0x6a1dfc 4B .bss sec26; staticMetaObject @0x3d89d8 16B .rodata sec15; qt_meta_stringdata @0x3d89e8 17B, qt_meta_data @0x3d89fc 60B.
    static WaitMovieDialog *instWaitMovieDialog;
    static const QMetaObject staticMetaObject;
    // _ZN15WaitMovieDialog25staticMetaObjectExtraDataE @0x3d8b60 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x269ac5} (SMO word3 @0x3d89d8+12; canonical ProgressDialog/Serial spelling, lone void* typed it 4B).
    static const void *const staticMetaObjectExtraData[2];
    // QDialog head ends +0x14; canonical tail per ctor
    // @0xd2320 (ff_batch11_qt_core.cpp / ff_batch11_moreinfo.cpp,
    // identical spellings, sizeof 0x28): ui str [this+0x14],
    // QMovie new stored [this+0x18] @0xd2866, QString::shared_null
    // str [this+0x1c] @0xd2354, six strb-0 bools +0x20..+0x25
    // @0xd28d0..0xd28e6 (Qt meta: 0 signals, 0 slots --
    // qt_meta_data @0x3d89fc rev6 method count 0, stringdata is
    // class name only; no on_close_clicked symbol in .symtab).
    UiWaitMovieDialog *ui; // +0x14
    QMovie *m_movie;         // +0x18
    QString m_msg;           // +0x1c
    bool field_0x20;         // +0x20 (ctor strb 0 @0xd28d0)
    bool field_0x21;         // +0x21 (ctor strb 0 @0xd28d6)
    bool field_0x22;         // +0x22 (ctor strb 0 @0xd28de)
    bool field_0x23;         // +0x23 (ctor strb 0 @0xd28da)
    bool field_0x24;         // +0x24 (ctor strb 0 @0xd28e2)
    bool field_0x25;         // +0x25 (ctor strb 0 @0xd28e6)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof 0x28)
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    ~WaitMovieDialog();
    void setLabelText(QString text);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269ac8: WaitMovieDialog::metaObject() const
    // slot[ 1] @ 0x00269adc: WaitMovieDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00269b08: WaitMovieDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000d2130: WaitMovieDialog::~WaitMovieDialog()
    // slot[ 4] @ 0x000d2304: WaitMovieDialog::~WaitMovieDialog()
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
    // 264B _ZTV @0x3d8a58 = 2 header words + 57 primary slots + 7-word
    // secondary (QWidget subobject, offset -8) group; slots[57+] below
    // verified against raw .rodata words (classes-rtti.json lists
    // primary slots only). Thunk targets already in Discovered below.
    // sec hdr    @ 0x003d8b44: -8 (0xfffffff8), ZTI @0x003d8a4c
    // sec slot[0] @ 0x000d22fc: non-virtual thunk to WaitMovieDialog::~WaitMovieDialog() (D1, _ZThn8_N15WaitMovieDialogD1Ev)
    // sec slot[1] @ 0x000d2318: non-virtual thunk to WaitMovieDialog::~WaitMovieDialog() (D0, _ZThn8_N15WaitMovieDialogD0Ev)
    // sec slot[2] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // sec slot[3] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // sec slot[4] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x000d2128 (8 B) _ZN15WaitMovieDialog12setLabelTextE7QString
    //   WaitMovieDialog::setLabelText(QString);
    // 0x000d2130 (460 B) _ZN15WaitMovieDialogD2Ev
    //   WaitMovieDialog::~WaitMovieDialog();
    // 0x000d2130 (460 B) _ZN15WaitMovieDialogD1Ev
    //   WaitMovieDialog::~WaitMovieDialog();
    // 0x000d22fc (8 B) _ZThn8_N15WaitMovieDialogD1Ev
    //   non-virtual thunk to WaitMovieDialog::~WaitMovieDialog();
    // 0x000d2304 (18 B) _ZN15WaitMovieDialogD0Ev
    //   WaitMovieDialog::~WaitMovieDialog();
    // 0x000d2318 (8 B) _ZThn8_N15WaitMovieDialogD0Ev
    //   non-virtual thunk to WaitMovieDialog::~WaitMovieDialog();
    // 0x000d2320 (1834 B) _ZN15WaitMovieDialogC1E7QStringP7QWidget
    //   WaitMovieDialog::WaitMovieDialog(QString, QWidget*);
    // 0x000d2320 (1834 B) _ZN15WaitMovieDialogC2E7QStringP7QWidget
    //   WaitMovieDialog::WaitMovieDialog(QString, QWidget*);
    // 0x00269ac4 (2 B) _ZN15WaitMovieDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   WaitMovieDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269ac8 (20 B) _ZNK15WaitMovieDialog10metaObjectEv
    //   WaitMovieDialog::metaObject() const;
    // 0x00269adc (44 B) _ZN15WaitMovieDialog11qt_metacastEPKc
    //   WaitMovieDialog::qt_metacast(char const*);
    // 0x00269b08 (4 B) _ZN15WaitMovieDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   WaitMovieDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt 4.8.6 bases; fail compile on drift).
typedef char waitmoviedialog_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char waitmoviedialog_assert_ui[( __builtin_offsetof(WaitMovieDialog, ui) == 0x14) ? 1 : -1];
typedef char waitmoviedialog_assert_m_movie[( __builtin_offsetof(WaitMovieDialog, m_movie) == 0x18) ? 1 : -1];
typedef char waitmoviedialog_assert_m_msg[( __builtin_offsetof(WaitMovieDialog, m_msg) == 0x1c) ? 1 : -1];
typedef char waitmoviedialog_assert_field_0x20[( __builtin_offsetof(WaitMovieDialog, field_0x20) == 0x20) ? 1 : -1];
typedef char waitmoviedialog_assert_field_0x25[( __builtin_offsetof(WaitMovieDialog, field_0x25) == 0x25) ? 1 : -1];
typedef char waitmoviedialog_assert_size[(sizeof(WaitMovieDialog) == 0x28) ? 1 : -1];
typedef char waitmoviedialog_assert_ui_size[(sizeof(UiWaitMovieDialog) == 0x0c) ? 1 : -1];
typedef char waitmoviedialog_assert_ui_showmessage[( __builtin_offsetof(UiWaitMovieDialog, showMessage) == 0x08) ? 1 : -1];

#endif // REBREW_SCAFFOLD_WAITMOVIEDIALOG_H
