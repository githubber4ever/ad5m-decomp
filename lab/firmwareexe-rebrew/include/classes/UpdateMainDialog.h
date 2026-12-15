#ifndef REBREW_SCAFFOLD_UPDATEMAINDIALOG_H
#define REBREW_SCAFFOLD_UPDATEMAINDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <stdint.h>

class SerialObject;
class QMovie;
namespace Ui { class UpdateMainDialog; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dfdf0) & vtable (_ZTV @ 0x003dfe00)
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): UpdateMainDialog/Ui_UpdateMainDialog are
// first-party FUNCTION (stock updateMainDialog.cpp; moc qt_static_metacall @0x0026cf78/.part.1
// RELOC + @0x0026d004 EXACT in ff_batch9_moc23.cpp toml rows, per skeletons/moc_updateMainDialog.cpp),
// never LIBRARY. Qt 4.8.6 is DT_NEEDED; its weak/template rows live sourceless in toml.
class UpdateMainDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dfaf0, super=QDialog)
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    static UpdateMainDialog *instUpdateMainDialog; // @0x6a21b4 (nm-verified)
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    SerialObject *m_serial;   // +0x14 (ctor getInstance store)
    QMovie *m_movie;          // +0x18 (ctor new(8))
    bool m_field1c;           // +0x1c (ctor bool arg1; no meta/UI name attested -- do not invent)
    bool m_isForce;           // +0x1d (ctor arg2; updateBtn ldrb @0x181b0c)
    uint8_t pad_1e[0x20 - 0x1e]; // +0x1e..+0x1f
    Ui::UpdateMainDialog *ui; // +0x20
    bool m_showProgressBar;   // +0x24 (updateProcess gate)
    bool m_findNewFirmware;   // +0x25 (updateProcess gate)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27
    QTimer *m_timer;          // +0x28
    bool m_first;             // +0x2c (showCheckProgress consume-once)
    uint8_t pad_2d[0x30 - 0x2d]; // +0x2d..+0x2f (sizeof 0x30)
    UpdateMainDialog(bool force, bool isForce, QWidget *parent = 0);
    virtual ~UpdateMainDialog();
    void updateProgress(); void showProgressBar(); void hideProgressBar(); void findNewFirmware();
    void showCheckProgress(); void on_btnRecord_clicked(); void on_btnLogs_clicked();
    void on_btnUpdate_clicked(); void on_btnUpdateForce_clicked(); void on_btnNo_clicked();
    void on_restart_clicked(); void on_cancel_clicked();
    void updateBtn(bool); void updateProcess();
    void sig_updateProgress(); void sig_showProgressBar(); void sig_hideProgressBar(); void sig_findNewFirmware();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_updateProgress()
    //   signal: sig_showProgressBar()
    //   signal: sig_hideProgressBar()
    //   signal: sig_findNewFirmware()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   updateProgress()
    //   slot:   showProgressBar()
    //   slot:   hideProgressBar()
    //   slot:   findNewFirmware()
    //   slot:   showCheckProgress()
    //   slot:   on_btnRecord_clicked()
    //   slot:   on_btnLogs_clicked()
    //   slot:   on_btnUpdate_clicked()
    //   slot:   on_btnUpdateForce_clicked()
    //   slot:   on_btnNo_clicked()
    //   slot:   on_restart_clicked()
    //   slot:   on_cancel_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026cf64: UpdateMainDialog::metaObject() const
    // slot[ 1] @ 0x0026d04c: UpdateMainDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d078: UpdateMainDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001824e0: UpdateMainDialog::~UpdateMainDialog()
    // slot[ 4] @ 0x001826c4: UpdateMainDialog::~UpdateMainDialog()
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
    // Secondary QPaintDevice vtable (offset-to-top -8, for the
    // QWidget subobject at +8; _ZTV16UpdateMainDialog @0x003dfe00
    // 264B OBJECT sec15 (.rodata) = 8B header + 57 primary +
    // 8B secondary header @ _ZTV+0xec + 5 entries @ _ZTV+0xf4):
    // slot[57] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003dfdf0: _ZTI16UpdateMainDialog
    // slot[59] @ 0x001826bc: non-virtual thunk to UpdateMainDialog::~UpdateMainDialog() [D1] (_ZThn8_N16UpdateMainDialogD1Ev)
    // slot[60] @ 0x001826d8: non-virtual thunk to UpdateMainDialog::~UpdateMainDialog() [D0] (_ZThn8_N16UpdateMainDialogD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001818c0 (468 B) _ZN16UpdateMainDialog14updateProgressEv
    //   UpdateMainDialog::updateProgress();
    // 0x00181a94 (56 B) _ZN16UpdateMainDialog15showProgressBarEv
    //   UpdateMainDialog::showProgressBar();
    // 0x00181acc (56 B) _ZN16UpdateMainDialog15hideProgressBarEv
    //   UpdateMainDialog::hideProgressBar();
    // 0x00181b04 (250 B) _ZN16UpdateMainDialog9updateBtnEb
    //   UpdateMainDialog::updateBtn(bool);
    // 0x00181c00 (898 B) _ZN16UpdateMainDialog15findNewFirmwareEv
    //   UpdateMainDialog::findNewFirmware();
    // 0x00181f84 (1108 B) _ZN16UpdateMainDialog20on_btnRecord_clickedEv
    //   UpdateMainDialog::on_btnRecord_clicked();
    // 0x001823d8 (4 B) _ZN16UpdateMainDialog18on_btnLogs_clickedEv
    //   UpdateMainDialog::on_btnLogs_clicked();
    // 0x001823dc (226 B) _ZN16UpdateMainDialog20on_btnUpdate_clickedEv
    //   UpdateMainDialog::on_btnUpdate_clicked();
    // 0x001824c0 (4 B) _ZN16UpdateMainDialog25on_btnUpdateForce_clickedEv
    //   UpdateMainDialog::on_btnUpdateForce_clicked();
    // 0x001824c4 (4 B) _ZN16UpdateMainDialog16on_btnNo_clickedEv
    //   UpdateMainDialog::on_btnNo_clicked();
    // 0x001824c8 (4 B) _ZN16UpdateMainDialog18on_restart_clickedEv
    //   UpdateMainDialog::on_restart_clicked();
    // 0x001824cc (20 B) _ZN16UpdateMainDialog17on_cancel_clickedEv
    //   UpdateMainDialog::on_cancel_clicked();
    // 0x001824e0 (476 B) _ZN16UpdateMainDialogD2Ev
    //   UpdateMainDialog::~UpdateMainDialog();
    // 0x001824e0 (476 B) _ZN16UpdateMainDialogD1Ev
    //   UpdateMainDialog::~UpdateMainDialog();
    // 0x001826bc (8 B) _ZThn8_N16UpdateMainDialogD1Ev
    //   non-virtual thunk to UpdateMainDialog::~UpdateMainDialog();
    // 0x001826c4 (18 B) _ZN16UpdateMainDialogD0Ev
    //   UpdateMainDialog::~UpdateMainDialog();
    // 0x001826d8 (8 B) _ZThn8_N16UpdateMainDialogD0Ev
    //   non-virtual thunk to UpdateMainDialog::~UpdateMainDialog();
    // 0x001826e0 (2980 B) _ZN16UpdateMainDialog13updateProcessEv
    //   UpdateMainDialog::updateProcess();
    // 0x00183284 (124 B) _ZN16UpdateMainDialog17showCheckProgressEv
    //   UpdateMainDialog::showCheckProgress();
    // 0x00183300 (1346 B) _ZN16UpdateMainDialogC1EbbP7QWidget
    //   UpdateMainDialog::UpdateMainDialog(bool, bool, QWidget*);
    // 0x00183300 (1346 B) _ZN16UpdateMainDialogC2EbbP7QWidget
    //   UpdateMainDialog::UpdateMainDialog(bool, bool, QWidget*);
    // 0x0026cf64 (20 B) _ZNK16UpdateMainDialog10metaObjectEv
    //   UpdateMainDialog::metaObject() const;
    // 0x0026cf78 (138 B) _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   UpdateMainDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0026d004 (8 B) _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UpdateMainDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d00c (16 B) _ZN16UpdateMainDialog18sig_updateProgressEv
    //   UpdateMainDialog::sig_updateProgress();
    // 0x0026d01c (16 B) _ZN16UpdateMainDialog19sig_showProgressBarEv
    //   UpdateMainDialog::sig_showProgressBar();
    // 0x0026d02c (16 B) _ZN16UpdateMainDialog19sig_hideProgressBarEv
    //   UpdateMainDialog::sig_hideProgressBar();
    // 0x0026d03c (16 B) _ZN16UpdateMainDialog19sig_findNewFirmwareEv
    //   UpdateMainDialog::sig_findNewFirmware();
    // 0x0026d04c (44 B) _ZN16UpdateMainDialog11qt_metacastEPKc
    //   UpdateMainDialog::qt_metacast(char const*);
    // 0x0026d078 (38 B) _ZN16UpdateMainDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   UpdateMainDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Canonical member layout (ff_batch8_ui_dialogs.cpp ctor
// @0x00183300; ff_batch11_dialogs.cpp twin): QDialog head 0x14,
// m_serial +0x14 (SerialObject*), m_movie +0x18 (QMovie*),
// m_field1c +0x1c / m_isForce +0x1d (ctor bool args, strb
// @0x18331e/@0x183320; +0x1c read by findNewFirmware slot
// ldrb [this,#0x1c] @0x181c10: false = full check (force-scan +
// updateBtn(1) @0x181c66), true = non-force branch @0x181d1c;
// m_isForce read by updateBtn ldrb [this,#0x1d] @0x181b0c;
// no meta/UI name attests +0x1c, so the offset-named m_field1c
// spelling of both memberful twins (ff_batch8_ui_dialogs.cpp /
// ff_batch11_dialogs.cpp) is kept; do not invent a semantic name),
// pad +0x1e..0x1f, ui +0x20
// (Ui::UpdateMainDialog*), m_showProgressBar +0x24 (bool;
// updateProcess sig_showProgressBar gate), m_findNewFirmware
// +0x25 (bool; updateProcess sig_findNewFirmware gate), pad
// +0x26..0x27, m_timer +0x28 (QTimer*), m_first +0x2c (bool;
// showCheckProgress consume-once gate). sizeof 0x30.
// m_serial +0x14 (SerialObject*; ctor getInstance store),
// m_movie +0x18 (QMovie*; ctor new(8)). Both memberful twins
// (ff_batch8_ui_dialogs.cpp pad0[0x14-sizeof(QDialog)] head /
// ff_batch11_dialogs.cpp pad_1c head) spell this verbatim;
// pointer-only stubs elsewhere access no interior. Singleton
// instUpdateMainDialog @0x006a21b4 (4B GLOBAL .bss sec26,
// nm-verified). SMO 16B @0x003dfaf0 super QDialog. Real-Qt
// memberful header (asserts below); no src/ TU includes it yet
// (moc bodies in ff_batch9_moc23.cpp keep their decl-only twin,
// memberful bodies in ff_batch8_ui_dialogs.cpp/ff_batch11_
// dialogs.cpp) -- including it needs those twins retired first.

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_UpdateMainDialog_serial_0x14[(__builtin_offsetof(UpdateMainDialog, m_serial) == 0x14) ? 1 : -1];
typedef char rebrew_assert_UpdateMainDialog_ui_0x20[(__builtin_offsetof(UpdateMainDialog, ui) == 0x20) ? 1 : -1];
typedef char rebrew_assert_UpdateMainDialog_timer_0x28[(__builtin_offsetof(UpdateMainDialog, m_timer) == 0x28) ? 1 : -1];
typedef char rebrew_assert_UpdateMainDialog_sizeof_0x30[(sizeof(UpdateMainDialog) == 0x30) ? 1 : -1];
#pragma GCC diagnostic pop
#endif // REBREW_SCAFFOLD_UPDATEMAINDIALOG_H
