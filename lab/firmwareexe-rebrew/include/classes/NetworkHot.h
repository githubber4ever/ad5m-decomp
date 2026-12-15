#ifndef REBREW_SCAFFOLD_NETWORKHOT_H
#define REBREW_SCAFFOLD_NETWORKHOT_H

#include <pthread.h>
#include <stdint.h>
#include <QtCore/QString>
#include <QtGui/QWidget>
#include <QtGui/QDialog>

namespace Ui { class NetworkHot; }
namespace WIFINAMESPACE { class Wifi; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dab74) & vtable (_ZTV @ 0x003dab80)
class NetworkHot : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003daa40, super=QDialog)
public:
    // .symtab: instNetworkHot @0x6a2038 4B .bss sec26; staticMetaObject @0x3daa40 16B .rodata; qt_meta_stringdata @0x3daa50 116B, qt_meta_data @0x3daac4 160B.
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;
    // _ZN10NetworkHot25staticMetaObjectExtraDataE @0x3dac88 8B HIDDEN .rodata (SMO word3;
    // Qt 4.8.6 moc extra-data block, paired with SMO @0x3daa40 16B).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32), not void*const[2];
    // decl-only here (definition in moc TU; cf. Serial.h precedent).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26af2d}
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14, sizeof
    // 0x38 per showNetworkHotspot _Znwj; ctor @0x00110478):
    // m_wifi +0x14 (settings_ui.cpp/ff_batch9_polish.cpp canonical,
    // startApThread/pthreadApThreadEnd ldr [this,#0x14]), ui +0x18
    // (ctor Ui alloc str [r4,#24] @0x1104a4), m_ssid QString +0x1c
    // (getSSIDName @0x10fbc0 add.w #28 @0x10fd98),
    // m_password QString +0x20 (getPassword @0x11001c add.w #32
    // @0x11028e), m_ssidEdit +0x24 / m_passwordEdit +0x28 are the
    // two further QStringData slots (D1 @0x10e690 destroys
    // +0x28,+0x24,+0x20,+0x1c): receiveData @0x10dbc8 (r7=this)
    // assigns the received text trimmed to <=32 chars into +0x24
    // when the edit-target selector (below) is 4 @0x10dd90 and
    // into +0x28 when it is 5 @0x10de48, then mirrors each into
    // its Ui label (ui+0x08 name / ui+0x10 password, ff_batch9_
    // polish.cpp Ui_NetworkHot) via setText(this+0x24/+0x28)
    // @0x10ddc6/@0x10df1e; getSSIDName/getPassword return the
    // value members (ctor shared_null stores @0x1104aa [this,#28]
    // and [this,#32] @0x1104be; the former header comment's
    // add.w #28/#32 evidence was sp-relative, not this-relative).
    // m_passwordVisible
    // bool +0x2c (ctor strb.w #0 [r4,#44] @0x110840;
    // on_hidePasswd_pressed @0x10d188 toggles it ldrb/strb,
    // receiveData tests it @0x10df46/@0x10e0e8 to show the
    // password in plain text vs masked), m_hotspotOn bool +0x2d
    // (ctor strb.w getWifiHotspotStatus() [r4,#45] @0x110750;
    // on_switchHot_clicked @0x10f7c8 reads/flips it @0x10f8de/
    // @0x10f9e2), m_thread pthread_t +0x30 (ctor zeroed
    // @0x110640; stopThread @0x10e2c8 passes [r7,#48] by value
    // to pthread_join @0x10e3cc and tests it for 0 @0x10e414;
    // doApThreadEnd @0x10d9a0 re-zeroes it @0x10daa0),
    // m_editTarget int +0x34 (eventFilter @0x10d5e4 r7=this sets
    // it to 4 when the SSID field (ui+0x08) is clicked @0x10d792
    // and to 5 for the password field (ui+0x10) @0x10d898, then
    // opens Keyboard; receiveData dispatches on it @0x10dcd8
    // cmp 4/5 — supersedes the former QMetaCall-state reading;
    // kept int, no pthread_mutex_t here or sizeof exceeds 0x38).
    WIFINAMESPACE::Wifi *m_wifi; // +0x14
    Ui::NetworkHot *ui;          // +0x18
    QString m_ssid;              // +0x1c
    QString m_password;          // +0x20
    QString m_ssidEdit;           // +0x24 (receiveData target 4, mirrored to ui name label)
    QString m_passwordEdit;       // +0x28 (receiveData target 5, mirrored to ui password label)
    bool m_passwordVisible;       // +0x2c (on_hidePasswd_pressed toggle)
    bool m_hotspotOn;             // +0x2d (getWifiHotspotStatus; on_switchHot_clicked)
    uint8_t pad_2e[0x02];         // +0x2e (alignment to +0x30)
    pthread_t m_thread;           // +0x30 (ctor zeroed, stopThread pthread_join)
    int m_editTarget;             // +0x34 (eventFilter 4=SSID/5=password; receiveData dispatch)
    NetworkHot(QWidget *parent = 0);
    virtual ~NetworkHot();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void initShowMsgPage();
    bool eventFilter(QObject *watched, QEvent *event);
    void on_hidePasswd_pressed();
    void receiveData(QString data);
    void enableInputStatus(bool enable);
    void pthreadApThreadEnd();
    void doApThreadEnd();
    void closeHotspot();
    void openHotspot();
    void on_switchHot_clicked();
    QString getSSIDName();
    QString getPassword();
    void stopThread();
    void apThreadEnd();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: apThreadEnd()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_hidePasswd_pressed()
    //   slot:   receiveData(QString)
    //   slot:   on_switchHot_clicked()
    //   slot:   doApThreadEnd()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026af18: NetworkHot::metaObject() const
    // slot[ 1] @ 0x0026afc8: NetworkHot::qt_metacast(char const*)
    // slot[ 2] @ 0x0026aff4: NetworkHot::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0010e690: NetworkHot::~NetworkHot()
    // slot[ 4] @ 0x0010e8b8: NetworkHot::~NetworkHot()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x0010d5e4: NetworkHot::eventFilter(QObject*, QEvent*)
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
    // 0x0010d0d4 (178 B) _ZN10NetworkHot15initShowMsgPageEv
    //   NetworkHot::initShowMsgPage();
    // 0x0010d188 (346 B) _ZN10NetworkHot21on_hidePasswd_pressedEv
    //   NetworkHot::on_hidePasswd_pressed();
    // 0x0010d2e4 (326 B) _ZN10NetworkHot17enableInputStatusEb
    //   NetworkHot::enableInputStatus(bool);
    // 0x0010d42c (412 B) _ZN10NetworkHot18pthreadApThreadEndEv
    //   NetworkHot::pthreadApThreadEnd();
    // 0x0010d5e4 (954 B) _ZN10NetworkHot11eventFilterEP7QObjectP6QEvent
    //   NetworkHot::eventFilter(QObject*, QEvent*);
    // 0x0010d9a0 (552 B) _ZN10NetworkHot13doApThreadEndEv
    //   NetworkHot::doApThreadEnd();
    // 0x0010dbc8 (1792 B) _ZN10NetworkHot11receiveDataE7QString
    //   NetworkHot::receiveData(QString);
    // 0x0010e2c8 (966 B) _ZN10NetworkHot10stopThreadEv
    //   NetworkHot::stopThread();
    // 0x0010e690 (544 B) _ZN10NetworkHotD1Ev
    //   NetworkHot::~NetworkHot();
    // 0x0010e690 (544 B) _ZN10NetworkHotD2Ev
    //   NetworkHot::~NetworkHot();
    // 0x0010e8b0 (8 B) _ZThn8_N10NetworkHotD1Ev
    //   non-virtual thunk to NetworkHot::~NetworkHot();
    // 0x0010e8b8 (18 B) _ZN10NetworkHotD0Ev
    //   NetworkHot::~NetworkHot();
    // 0x0010e8cc (8 B) _ZThn8_N10NetworkHotD0Ev
    //   non-virtual thunk to NetworkHot::~NetworkHot();
    // 0x0010e8d4 (620 B) _ZN10NetworkHot12closeHotspotEv
    //   NetworkHot::closeHotspot();
    // 0x0010eb40 (3208 B) _ZN10NetworkHot11openHotspotEv
    //   NetworkHot::openHotspot();
    // 0x0010f7c8 (1014 B) _ZN10NetworkHot20on_switchHot_clickedEv
    //   NetworkHot::on_switchHot_clicked();
    // 0x0010fbc0 (1116 B) _ZN10NetworkHot11getSSIDNameEv
    //   QString NetworkHot::getSSIDName();
    // 0x0011001c (1116 B) _ZN10NetworkHot11getPasswordEv
    //   QString NetworkHot::getPassword();
    // 0x00110478 (1908 B) _ZN10NetworkHotC2EP7QWidget
    //   NetworkHot::NetworkHot(QWidget*);
    // 0x00110478 (1908 B) _ZN10NetworkHotC1EP7QWidget
    //   NetworkHot::NetworkHot(QWidget*);
    // 0x0026af18 (20 B) _ZNK10NetworkHot10metaObjectEv
    //   NetworkHot::metaObject() const;
    // 0x0026af2c (140 B) _ZN10NetworkHot18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NetworkHot::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026afb8 (16 B) _ZN10NetworkHot11apThreadEndEv
    //   NetworkHot::apThreadEnd();
    // 0x0026afc8 (44 B) _ZN10NetworkHot11qt_metacastEPKc
    //   NetworkHot::qt_metacast(char const*);
    // 0x0026aff4 (48 B) _ZN10NetworkHot11qt_metacallEN11QMetaObject4CallEiPPv
    //   NetworkHot::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char networkhot_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char networkhot_assert_wifi[( __builtin_offsetof(NetworkHot, m_wifi) == 0x14) ? 1 : -1];
typedef char networkhot_assert_ui[( __builtin_offsetof(NetworkHot, ui) == 0x18) ? 1 : -1];
typedef char networkhot_assert_ssid[( __builtin_offsetof(NetworkHot, m_ssid) == 0x1c) ? 1 : -1];
typedef char networkhot_assert_password[( __builtin_offsetof(NetworkHot, m_password) == 0x20) ? 1 : -1];
typedef char networkhot_assert_ssid_edit[( __builtin_offsetof(NetworkHot, m_ssidEdit) == 0x24) ? 1 : -1];
typedef char networkhot_assert_password_edit[( __builtin_offsetof(NetworkHot, m_passwordEdit) == 0x28) ? 1 : -1];
typedef char networkhot_assert_password_visible[( __builtin_offsetof(NetworkHot, m_passwordVisible) == 0x2c) ? 1 : -1];
typedef char networkhot_assert_hotspot_on[( __builtin_offsetof(NetworkHot, m_hotspotOn) == 0x2d) ? 1 : -1];
typedef char networkhot_assert_thread[( __builtin_offsetof(NetworkHot, m_thread) == 0x30) ? 1 : -1];
typedef char networkhot_assert_edit_target[( __builtin_offsetof(NetworkHot, m_editTarget) == 0x34) ? 1 : -1];
typedef char networkhot_assert_size[(sizeof(NetworkHot) == 0x38) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_NETWORKHOT_H
