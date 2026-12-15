#ifndef REBREW_SCAFFOLD_UPDATEFIRMWAREDIALOG_H
#define REBREW_SCAFFOLD_UPDATEFIRMWAREDIALOG_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Ui widget types canonical per ff_batch7_ui.cpp UiUpdateFirmware
// (widget/title/cancel/ok/label/records/description/title_3/
// forceUpgrade) and flashforge_ui.cpp Ui_UpdateFirmwareDialog;
// setForeUpgrade @0x1804f0 reads [ui,#8/#0xc/#0x20] as
// cancel/ok/forceUpgrade QToolButton::setVisible, setDescription
// @0x1804e8 loads [ui,#0x18] description QTextEdit::setText.
// All slots are 4B pointers, so typing is layout-identical.
namespace Ui {
struct UpdateFirmwareDialog {
    QWidget *widget;           // +0x00 "widget" (setupUi @0x180b0c)
    QLabel *title;             // +0x04 "title"
    QToolButton *cancel;       // +0x08 "cancel" (setForeUpgrade [ui,#8])
    QToolButton *ok;           // +0x0c "ok"
    QLabel *label;             // +0x10 "label"
    QLabel *records;           // +0x14 "records"
    QTextEdit *description;    // +0x18 "description" ([ui,#0x18] setText)
    QLabel *title_3;           // +0x1c "title_3"
    QToolButton *forceUpgrade; // +0x20 "forceUpgrade" ([ui,#0x20])
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003df9d0) & vtable (_ZTV @ 0x003df9e0)
class UpdateFirmwareDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003df8d8, super=QDialog)
public:
    // Declarations mirror the evidenced Qt4 meta methods below
    // (qt_meta_data_UpdateFirmwareDialog @0x3df940 120B, methods=3,
    // all flags=8 slots; NO sig_forceUpgrade signal exists in
    // .symtab -- on_forceUpgrade_clicked is slot idx1 only) and
    // vtable slots 0-4 (_ZTV20UpdateFirmwareDialog @0x3df9e0 264B:
    // D1==D2 alias @0x180540 (564B), D0 @0x18077c (18B)).
    static const QMetaObject staticMetaObject; // _ZN20UpdateFirmwareDialog16staticMetaObjectE @0x3df8d8 16B .rodata
    // _ZN20UpdateFirmwareDialog25staticMetaObjectExtraDataE
    // @0x3dfae8, 8B OBJECT GLOBAL sec15 (.rodata) = {0,
    // qt_static_metacall} (SMO word3). Real Qt 4.8.6 type is
    // QMetaObjectExtraData {objects*, static_metacall} (8B ARM32),
    // not void*const[2]; decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN20UpdateFirmwareDialog24instUpdateFirmwareDialogE
    // @0x6a21b0, 4B OBJECT GLOBAL sec26 (.bss) =
    // UpdateFirmwareDialog* (zero-init; moc skeleton evidence:
    // _GLOBAL__sub_I__ZN20UpdateFirmwareDialog24instUpdateFirmwareDialogE).
    // ExtraData _ZN20UpdateFirmwareDialog25staticMetaObjectExtraDataE
    // @0x3dfae8 8B .rodata; stringdata
    // _ZL39qt_meta_stringdata_UpdateFirmwareDialog @0x3df8e8 85B
    // .rodata.
    static UpdateFirmwareDialog *instUpdateFirmwareDialog;
    // Layout: Ui::UpdateFirmwareDialog* ui +0x14 (canonical
    // ff_batch7_ui.cpp/flashforge_ui.cpp; setupUi @0x180b0c stores
    // widget..forceUpgrade at +0x00..+0x20, setForeUpgrade @0x1804f0
    // reads [ui,#8]/[ui,#0xc]/[ui,#0x20]). No further data slot is
    // evidenced in the slots below, so no tail member is invented.
    Ui::UpdateFirmwareDialog *ui; // +0x14
    static bool isShowDialog;     // _ZN20UpdateFirmwareDialog12isShowDialogE @0x6a21ac 1B .bss
    UpdateFirmwareDialog(QString title, QString msg, QString okText, QString cancel, QWidget *parent = 0);
    void setDescription(QString text);
    void setForeUpgrade(bool fore);
    void on_ok_clicked();
    void on_forceUpgrade_clicked();
    void on_cancel_clicked();
    ~UpdateFirmwareDialog();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_ok_clicked()
    //   slot:   on_forceUpgrade_clicked()
    //   slot:   on_cancel_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026cedc: UpdateFirmwareDialog::metaObject() const
    // slot[ 1] @ 0x0026cf10: UpdateFirmwareDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026cf3c: UpdateFirmwareDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00180540: UpdateFirmwareDialog::~UpdateFirmwareDialog()
    // slot[ 4] @ 0x0018077c: UpdateFirmwareDialog::~UpdateFirmwareDialog()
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
    // 0x001804d0 (22 B) _ZN20UpdateFirmwareDialog13on_ok_clickedEv
    //   UpdateFirmwareDialog::on_ok_clicked();
    // 0x001804e8 (8 B) _ZN20UpdateFirmwareDialog14setDescriptionE7QString
    //   UpdateFirmwareDialog::setDescription(QString);
    // 0x001804f0 (50 B) _ZN20UpdateFirmwareDialog14setForeUpgradeEb
    //   UpdateFirmwareDialog::setForeUpgrade(bool);
    // 0x00180524 (22 B) _ZN20UpdateFirmwareDialog23on_forceUpgrade_clickedEv
    //   UpdateFirmwareDialog::on_forceUpgrade_clicked();
    // 0x0018053c (4 B) _ZN20UpdateFirmwareDialog17on_cancel_clickedEv
    //   UpdateFirmwareDialog::on_cancel_clicked();
    // 0x00180540 (564 B) _ZN20UpdateFirmwareDialogD1Ev
    //   UpdateFirmwareDialog::~UpdateFirmwareDialog();
    // 0x00180540 (564 B) _ZN20UpdateFirmwareDialogD2Ev
    //   UpdateFirmwareDialog::~UpdateFirmwareDialog();
    // 0x00180774 (8 B) _ZThn8_N20UpdateFirmwareDialogD1Ev
    //   non-virtual thunk to UpdateFirmwareDialog::~UpdateFirmwareDialog();
    // 0x0018077c (18 B) _ZN20UpdateFirmwareDialogD0Ev
    //   UpdateFirmwareDialog::~UpdateFirmwareDialog();
    // 0x00180790 (8 B) _ZThn8_N20UpdateFirmwareDialogD0Ev
    //   non-virtual thunk to UpdateFirmwareDialog::~UpdateFirmwareDialog();
    // 0x00180798 (884 B) _ZN20UpdateFirmwareDialogC2E7QStringS0_S0_S0_P7QWidget
    //   UpdateFirmwareDialog::UpdateFirmwareDialog(QString, QString, QString, QString, QWidget*);
    // 0x00180798 (884 B) _ZN20UpdateFirmwareDialogC1E7QStringS0_S0_S0_P7QWidget
    //   UpdateFirmwareDialog::UpdateFirmwareDialog(QString, QString, QString, QString, QWidget*);
    // 0x0026cedc (20 B) _ZNK20UpdateFirmwareDialog10metaObjectEv
    //   UpdateFirmwareDialog::metaObject() const;
    // 0x0026cef0 (24 B) _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   UpdateFirmwareDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026cf08 (8 B) _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UpdateFirmwareDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026cf10 (44 B) _ZN20UpdateFirmwareDialog11qt_metacastEPKc
    //   UpdateFirmwareDialog::qt_metacast(char const*);
    // 0x0026cf3c (38 B) _ZN20UpdateFirmwareDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   UpdateFirmwareDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset/sizeof pins (setupUi @0x180b0c Ui +0x00..+0x20; ui +0x14).
// sizeof 0x18: QDialog head 0x14 + sole ui ptr; ctor @0x180798
// operator new(0x24) is the Ui allocation (str [r4,#0x14]), and
// the object allocation at callers is 0x18 (ui-only tail).
typedef char rebrew_assert_UpdateFirmwareDialog_sizeof[(sizeof(UpdateFirmwareDialog) == 0x18) ? 1 : -1];
typedef char rebrew_assert_UpdateFirmwareDialog_ui_offset[(offsetof(UpdateFirmwareDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_Ui_UpdateFirmwareDialog_sizeof[(sizeof(Ui::UpdateFirmwareDialog) == 0x24) ? 1 : -1];
typedef char rebrew_assert_Ui_UpdateFirmwareDialog_forceUpgrade_offset[(offsetof(Ui::UpdateFirmwareDialog, forceUpgrade) == 0x20) ? 1 : -1];

#endif // REBREW_SCAFFOLD_UPDATEFIRMWAREDIALOG_H
