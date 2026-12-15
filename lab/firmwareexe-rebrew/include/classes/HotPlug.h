#ifndef REBREW_SCAFFOLD_HOTPLUG_H
#define REBREW_SCAFFOLD_HOTPLUG_H

#include <QtCore/QObject>
#include <QtCore/QString>
#include <pthread.h>

// LIBRARY audit 2026-12-15 (lane 13): HotPlug is first-party
// FUNCTION (stock hotplug.cpp), never LIBRARY; Qt 4.8.6
// template/weak rows stay sourceless LIBRARY (note 'Qt 4.8.6').
// dev_action_t signal parameter type (staticMetaObject strings
// dev_action_t @0x3d8268+; canonical ff_batch11_mainwindow.cpp:
// DEV_ADD=0/DEV_REMOVE=1, MainWindow::slot_cameraNotifyEvent
// @0x55618 compares DEV_ADD; connect() SIGNAL strings
// usbNotifyEvent(QString,dev_action_t,QString) /
// cameraNotifyEvent(dev_action_t) @0x1166-0x1169 sibling).
// Third value 2 evidenced by HotPlug::emitUsbNotifyEvent immediates
// (movs r2,#0/#1/#2 @0xce858/0xce992/0xce9d0) and slot_mountfailed
// (movs r2,#2 @0xcd514); stock name for 2 unattested, kept neutral
// (ff_batch11_print_wifi.cpp canonical spelling).
enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d8374) & vtable (_ZTV @ 0x003d8380)
class HotPlug : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d8258, super=QObject)
public:
    // _ZN7HotPlug16staticMetaObjectE @0x003d8258, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QObject16staticMetaObjectE
    // @0x006a14b8, stringdata _ZL26qt_meta_stringdata_HotPlug
    // @0x003d8268 (133B), data _ZL20qt_meta_data_HotPlug
    // @0x003d82f0 (120B: rev6, methodCount 3 = 2 signals + 1 slot), extradata
    // _ZN7HotPlug25staticMetaObjectExtraDataE @0x003d83b8 (8B)}.
    // Declared-only here (scaffold header, no definition).
    // No instHotPlug singleton in .symtab (no OBJECT symbol).
    static const QMetaObject staticMetaObject;
    // Verified members (ctor _ZN7HotPlugC1EP7QObject @0xcd434 zeroes
    // +0x08 ptr-sized slot and QString-copies +0x0c; D1 @0xcd468
    // deletes/loads +0x08 and derefs QString at +0x0c; canonical
    // sibling ff_batch11_mainwindow.cpp HotPlug):
    pthread_t m_thread;  // +0x08 (ptr-sized on ARM32; start() passes
                         // this+0x08 as pthread arg @0xce682, stop()
                         // deletes it @0xcd4c8; name per sibling)
    QString m_devName;   // +0x0c (QString slot; slot_mountfailed
                         // @0xcd4dc reads [this+0xc]; name per sibling)
    HotPlug(QObject *parent = 0);
    virtual ~HotPlug();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
    void cameraNotifyEvent(dev_action_t _t1);
    void emitUsbNotifyEvent(QString name, dev_action_t action);
    void emitCameraNotifyEvent(dev_action_t action);
    void slot_mountfailed();
    void start();
    void stop();
    void StartSearchUdisk();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: usbNotifyEvent(QString,dev_action_t,QString)
    //   signal: cameraNotifyEvent(dev_action_t)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   slot_mountfailed()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269728: HotPlug::metaObject() const
    // slot[ 1] @ 0x00269854: HotPlug::qt_metacast(char const*)
    // slot[ 2] @ 0x00269880: HotPlug::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000cd468: HotPlug::~HotPlug()
    // slot[ 4] @ 0x000cd4a8: HotPlug::~HotPlug()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x000cd434 (52 B) _ZN7HotPlugC1EP7QObject
    //   HotPlug::HotPlug(QObject*);
    // 0x000cd434 (52 B) _ZN7HotPlugC2EP7QObject
    //   HotPlug::HotPlug(QObject*);
    // 0x000cd468 (64 B) _ZN7HotPlugD2Ev
    //   HotPlug::~HotPlug();
    // 0x000cd468 (64 B) _ZN7HotPlugD1Ev
    //   HotPlug::~HotPlug();
    // 0x000cd4a8 (18 B) _ZN7HotPlugD0Ev
    //   HotPlug::~HotPlug();
    // 0x000cd4bc (26 B) _ZN7HotPlug4stopEv
    //   HotPlug::stop();
    // 0x000cd4d8 (4 B) _ZN7HotPlug21emitCameraNotifyEventE12dev_action_t
    //   HotPlug::emitCameraNotifyEvent(dev_action_t);
    // 0x000cd4dc (148 B) _ZN7HotPlug16slot_mountfailedEv
    //   HotPlug::slot_mountfailed();
    // 0x000ce040 (1576 B) _ZN7HotPlug16StartSearchUdiskEv
    //   HotPlug::StartSearchUdisk();
    // 0x000ce668 (70 B) _ZN7HotPlug5startEv
    //   HotPlug::start();
    // 0x000ce6b0 (946 B) _ZN7HotPlug18emitUsbNotifyEventE7QString12dev_action_t
    //   HotPlug::emitUsbNotifyEvent(QString, dev_action_t);
    // 0x00269728 (20 B) _ZNK7HotPlug10metaObjectEv
    //   HotPlug::metaObject() const;
    // 0x0026973c (38 B) _ZN7HotPlug14usbNotifyEventE7QString12dev_action_tS0_
    //   HotPlug::usbNotifyEvent(QString, dev_action_t, QString);
    // 0x00269764 (202 B) _ZN7HotPlug18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   HotPlug::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269830 (34 B) _ZN7HotPlug17cameraNotifyEventE12dev_action_t
    //   HotPlug::cameraNotifyEvent(dev_action_t);
    // 0x00269854 (44 B) _ZN7HotPlug11qt_metacastEPKc
    //   HotPlug::qt_metacast(char const*);
    // 0x00269880 (48 B) _ZN7HotPlug11qt_metacallEN11QMetaObject4CallEiPPv
    //   HotPlug::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char HotPlug_thread_at_0x08[__builtin_offsetof(HotPlug, m_thread) == 0x08 ? 1 : -1];
typedef char HotPlug_devName_at_0x0c[__builtin_offsetof(HotPlug, m_devName) == 0x0c ? 1 : -1];
typedef char HotPlug_size_10[sizeof(HotPlug) == 0x10 ? 1 : -1];
typedef char HotPlug_devAdd_zero[DEV_ADD == 0 ? 1 : -1];
typedef char HotPlug_devRemove_one[DEV_REMOVE == 1 ? 1 : -1];
typedef char HotPlug_devAction2_two[DEV_ACTION_2 == 2 ? 1 : -1];

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_HOTPLUG_H
