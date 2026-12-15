#ifndef REBREW_SCAFFOLD_NETWORKSTATIC_H
#define REBREW_SCAFFOLD_NETWORKSTATIC_H

// LIBRARY audit 2026-12-15: first-party NetworkStatic QDialog
// scaffold (FUNCTION lane); Qt 4.8.6 DT_NEEDED, zero rows here.
#include <stdint.h>
#include <QtGui/QDialog>

namespace Ui {
class NetworkStatic;
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dadb0) & vtable (_ZTV @ 0x003dadc0)
class NetworkStatic : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dac90, super=QDialog)
public:
    // _ZN13NetworkStatic16staticMetaObjectE @0x003dac90, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE,
    // stringdata, data, extradata (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN13NetworkStatic25staticMetaObjectExtraDataE @0x003daec8,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x0026b039}; SMO word4 points here.
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h:478; MoreInfo.h /
    // ff_batch11_dialogs.cpp NetworkStatic canonical) -- former
    // void*const[2] misstated the type. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN13NetworkStatic17instNetworkStaticE @0x006a204c,
    // 4B OBJECT GLOBAL sec26 (.bss) = NetworkStatic* (canonical
    // settings_ui.cpp / ff_batch11_dialogs.cpp spelling).
    static NetworkStatic *instNetworkStatic;
    // Canonical layout (sizeof 0x24; ctor _ZN13NetworkStaticC1EP7QWidget
    // @0x00112c4c: Ui stored [this+0x14] @0x00112c70, strb
    // [this+0x18]=1 @0x00112d9e, str [this+0x1c] @0x00112da8, strb
    // [this+0x20] @0x00112de6 loads Config::getNetworkManualStatus()
    // return byte (call @0x00112dd6) into +0x20; eventFilter reads it
    // back (ldr r1,[r3,#32] @0x00112394) to choose selector word
    // 7 vs 9 for the masked line edit; settings_ui.cpp canonical
    // m_inputEnabled/m_editType spellings kept — +0x20 word is the
    // manual-status cache named for that getter, byte-width store
    // is the bool return, tail pad absorbs the +0x21..+0x23 slack;
    // ff_batch11_dialogs.cpp / settings_ui.cpp). Vtable slot 6 is
    // the eventFilter override @0x001122e8 (see slot table below).
private:
    Ui::NetworkStatic *ui; // +0x14 Ui::NetworkStatic* (setupUi @0x115401)
    bool m_inputEnabled;      // +0x18 (ctor strb; setDisable/EnableInput)
    uint8_t pad_19[0x1c - 0x19]; // +0x19..+0x1b
    int m_editType;           // +0x1c (ctor str; sizeof = 0x24 with tail pad)
    bool m_networkManualStatus; // +0x20 (ctor strb getNetworkManualStatus() @0x112de6; sizeof = 0x24 with tail pad)
    uint8_t pad_21[0x03];     // +0x21..+0x23
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   receiveData(QString)
    //   slot:   on_switchStatic_clicked()
    //   slot:   doOpenStaticSetting()
    //   slot:   doCloseStaticSetting()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b024: NetworkStatic::metaObject() const
    // slot[ 1] @ 0x0026b0b0: NetworkStatic::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b0dc: NetworkStatic::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00112750: NetworkStatic::~NetworkStatic()
    // slot[ 4] @ 0x001128fc: NetworkStatic::~NetworkStatic()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x001122e8: NetworkStatic::eventFilter(QObject*, QEvent*)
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
    // 0x0011185c (1172 B) _ZN13NetworkStatic15setDisableInputEv
    //   NetworkStatic::setDisableInput();
    // 0x00111cf0 (1172 B) _ZN13NetworkStatic14setEnableInputEv
    //   NetworkStatic::setEnableInput();
    // 0x00112184 (354 B) _ZN13NetworkStatic16setConnectStatusEb
    //   NetworkStatic::setConnectStatus(bool);
    // 0x001122e8 (890 B) _ZN13NetworkStatic11eventFilterEP7QObjectP6QEvent
    //   NetworkStatic::eventFilter(QObject*, QEvent*);
    // 0x00112664 (212 B) _ZN13NetworkStatic17openStaticSettingEv
    //   NetworkStatic::openStaticSetting();
    // 0x00112738 (24 B) _ZN13NetworkStatic20closeWaitMovieDialogEv
    //   NetworkStatic::closeWaitMovieDialog();
    // 0x00112750 (420 B) _ZN13NetworkStaticD1Ev
    //   NetworkStatic::~NetworkStatic();
    // 0x00112750 (420 B) _ZN13NetworkStaticD2Ev
    //   NetworkStatic::~NetworkStatic();
    // 0x001128f4 (8 B) _ZThn8_N13NetworkStaticD1Ev
    //   non-virtual thunk to NetworkStatic::~NetworkStatic();
    // 0x001128fc (18 B) _ZN13NetworkStaticD0Ev
    //   NetworkStatic::~NetworkStatic();
    // 0x00112910 (8 B) _ZThn8_N13NetworkStaticD0Ev
    //   non-virtual thunk to NetworkStatic::~NetworkStatic();
    // 0x00112918 (776 B) _ZN13NetworkStatic18closeStaticSettingEv
    //   NetworkStatic::closeStaticSetting();
    // 0x00112c20 (44 B) _ZN13NetworkStatic23on_switchStatic_clickedEv
    //   NetworkStatic::on_switchStatic_clicked();
    // 0x00112c4c (936 B) _ZN13NetworkStaticC2EP7QWidget
    //   NetworkStatic::NetworkStatic(QWidget*);
    // 0x00112c4c (936 B) _ZN13NetworkStaticC1EP7QWidget
    //   NetworkStatic::NetworkStatic(QWidget*);
    // 0x00112ff4 (1412 B) _ZN13NetworkStatic20doCloseStaticSettingEv
    //   NetworkStatic::doCloseStaticSetting();
    // 0x00113578 (2496 B) _ZN13NetworkStatic11receiveDataE7QString
    //   NetworkStatic::receiveData(QString);
    // 0x00113f38 (5320 B) _ZN13NetworkStatic19doOpenStaticSettingEv
    //   NetworkStatic::doOpenStaticSetting();
    // 0x0026b024 (20 B) _ZNK13NetworkStatic10metaObjectEv
    //   NetworkStatic::metaObject() const;
    // 0x0026b038 (118 B) _ZN13NetworkStatic18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NetworkStatic::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b0b0 (44 B) _ZN13NetworkStatic11qt_metacastEPKc
    //   NetworkStatic::qt_metacast(char const*);
    // 0x0026b0dc (48 B) _ZN13NetworkStatic11qt_metacallEN11QMetaObject4CallEiPPv
    //   NetworkStatic::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only size pin (LP64 hosts widen pointers; cf. Keyboard.h).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char networkstatic_assert_size[(sizeof(NetworkStatic) == 0x24) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_NETWORKSTATIC_H
