#ifndef REBREW_SCAFFOLD_SERVERLISTENER_H
#define REBREW_SCAFFOLD_SERVERLISTENER_H

// Consolidation note (2026-12-14, re-verified lane-27): QObject +
// CommListener TU (ServerListener.cpp STT_FILE, tu-coverage 13/66).
// Meta/dtor/thunk bodies are split across batch TUs, not one TU
// here: metaObject/qt_metacast/qt_metacall @0x0026a4ac/
// @0x0026a8e0/@0x0026a920 RELOC in polar_flash_client.cpp (with
// sig_* emitters @0x0026a4c0..0x0026a8d0 there too; qt_static_metacall
// @0x0026a5bc (734 B) has no toml row yet -- moc_ServerListener.cpp
// TU 14/16, firstparty-matching lane), D0 @0x000ffc48 RELOC in
// ff_batch7_dtors.cpp, secondary thunks @0x000ffc40/@0x000ffc5c
// RELOC in ff_batch10_small.cpp, @0x001020a0/@0x000fff28 RELOC
// in ff_batch9_qwidget_thunks.cpp, secondary deviceEvent
// @0x0027242c EXACT in ffsdk.cpp (CommListener TU, not
// ServerListener); cmd_default @0x00272440 (174 B) is a file-less
// RELOC verdict (-O0 -std=gnu++11) whose body is anchor-bound from
// ffsdk.cpp -- toml row still file-less pending owner rebind, not
// ffsdk.cpp file-bound. D1/D2 @0x000ffb60 (224 B), cmdReceived
// @0x00101d04 (924 B) and dataReceived @0x000ffc64 (708 B) have no
// source binding yet (firstparty-matching lane). Header stays
// scaffold-only.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003da2d8, 32B OBJECT GLOBAL sec15 .rodata) & vtable (_ZTV @ 0x003da2f8, 96B OBJECT GLOBAL sec15 .rodata: primary 14 slots + secondary CommListener +8 group below)
#include <stddef.h>
#include <stdint.h>
#include <pthread.h>
#include <string>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtCore/QFile>
#include <QtCore/QObject>

#include "ffsdk_CommServer.h"

// Complete ffsdk::Mutex for OrcaMulticast/ServerListener value
// members below: canonical sole member pthread_mutex_t (24B ARM32)
// per ffsdk.cpp (m_mutex @+0x00; lock/unlock/tryLock wrappers) and
// polar_flash_client.cpp ServerListener spellings
// (m_heatBeatMutex/m_multicastMutex are ffsdk::Mutex values there,
// locked via &m_mutex adds @0xc8). Decl-only here; definitions stay
// in ffsdk.cpp. ffsdk_CommServer.h forward-declares Mutex inside
// namespace ffsdk, so this definition must match that declaration
// (no second forward decl needed).
namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (0x18)
    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    pthread_mutex_t *mutex();
};
} // namespace ffsdk

// Icon_Type enumerators Icon_Type_0/1/2 per canonical
// ConfirmDialog.h/ErrorDialog.h headers and ff_batch11_dialogs.cpp
// (ctor symbols mangling E9Icon_Type); former ICON_NONE spelling
// matched only the TU-local polar_flash_client.cpp stub and
// collided with the canonical names if both were included.
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};
// Machine_Status values per main_window.cpp canonical spelling
// (Machine_Status_Idle=0, Machine_Status_CloudLoading=16; cf.
// ff_batch8_ui_extra.cpp). Only enumerator names corrected;
// values of the former MACHINE_IDLE alias were not evidenced.
enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};
// Canonical layout per ff_batch7_net.cpp/ff_batch9_dtors_extra.cpp
// (ctor @0x210d9c strh +0x10..0x1e, strb +0x20/+0x21; getConnectMode
// ldrb @0x20fe64, getBindStatus @0x20fe84, status ldr @+0x50
// @0x20fed4, Mutex(this+0x24)). Enum is empty: statusCode compares
// 1/2/3 with 0 fallthrough, but no enumerator names survive in
// qt_meta/nm (ff_batch7_net.cpp) -- STATUS_NONE was invented and
// is dropped; the int-sized enum preserves +0x50 width.
class OrcaMulticast {
public:
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00
    std::string s1;               // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    uint16_t m_u16_10;            // +0x10
    uint16_t m_mcastSock;         // +0x12 (ldrh @0x215c60)
    uint16_t m_bcastSock;         // +0x14 (ldrh @0x212a66)
    uint16_t m_u16_16;            // +0x16
    uint16_t m_u16_18;            // +0x18
    uint16_t m_u16_1a;            // +0x1a
    uint16_t m_u16_1c;            // +0x1c
    uint16_t m_u16_1e;            // +0x1e
    uint8_t m_connectMode;        // +0x20
    uint8_t m_bindStatus;         // +0x21
    uint8_t m_pad1[2];            // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex; // +0x24 (0x18 -> +0x3c)
    pthread_t m_tid;              // +0x3c
    int m_fd1;                    // +0x40
    int m_fd2;                    // +0x44
    int m_fd3;                    // +0x48
    int m_fd4;                    // +0x4c
    ConnectStatus m_status;       // +0x50
    // Canonical per polar_flash_client.cpp OrcaMulticast +
    // ff_batch7_net.cpp (setPrinterName stores into m_printerName
    // @+0x00; ServerListener::changePrinterName @0xfa79c calls it).
    void setPrinterName(const std::string &name);
    uint8_t getConnectMode();
    uint8_t getBindStatus();
    ConnectStatus status() const;
    void setStatus(ConnectStatus s);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char bindStatus);
};

class ServerListener : public QObject /* +0x0 */, public ffsdk::CommServer::CommListener /* +0x8 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d9fb8, super=QObject via _ZN7QObject16staticMetaObjectE @ 0x006a14b8 16B .bss; qt_meta_stringdata_ServerListener @ 0x003d9fc8 443B LOCAL .rodata, qt_meta_data_ServerListener @ 0x003da184 320B LOCAL .rodata; 11 signals indices 0-10, slots slot_checkSendFile=11/slot_checkHeartBeat=12 per qt4-metaobjects.json)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_cloudstartprint(QString,bool,bool,bool)
    //   signal: sig_printAction(std::string)
    //   signal: sig_printSpeed(int)
    //   signal: sig_M601()
    //   signal: sig_M602()
    //   signal: sig_cloudDownloadProgressClose()
    //   signal: sig_cloudDownloadProgressShow(QString,QString,bool)
    //   signal: sig_dialogOneButtonShow(Icon_Type,QString)
    //   signal: sig_showMemoryList()
    //   signal: sig_fileTransferProcessUpdated(int)
    //   signal: sig_changePrinterName()
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_printSpeed(int _t1);
    void sig_M601();
    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_dialogOneButtonShow(Icon_Type _t1, QString _t2);
    void sig_showMemoryList();
    void sig_fileTransferProcessUpdated(int _t1);
    void sig_changePrinterName();

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   slot_checkSendFile()
    //   slot:   slot_checkHeartBeat()
    void slot_checkSendFile();
    void slot_checkHeartBeat();

    // Layout per polar_flash_client.cpp ServerListener (ctor
    // @0xfa7e4: QObject 8B + CommListener vptr @+0x08, members
    // @+0x0c; +0x14..+0x7b const char* status-name slots each
    // ctor-stored with a distinct .rodata literal; bool @+0x7c
    // per set/getMulticaseCntStatus strb/ldrb @0xfa770/@0xfa78e;
    // m_printerName assign @0xfa7ac; QFile ctor/dtor @+0xa8;
    // QTimer news @0xfaa44/@0xfaaa2; heatBeatMutex @+0xc8 per
    // add.w in setHeatBeatValue). Member types here use real Qt
    // headers; offsets identical to the canonical TU spelling.
    static const QMetaObject staticMetaObject;
    ServerListener();
    ~ServerListener();
    // Qt4 moc trio redeclared (vtable slots 0-2; without these the
    // header inherits QObject::metaObject/qt_metacast/qt_metacall,
    // so any TU emitting _ZTV14ServerListener (-fsyntax/-c probe:
    // .rel.rodata slots 0-2 bound _ZNK7QObject10metaObjectEv /
    // _ZN7QObject11qt_metacastE.. / qt_metacall) fills slots 0-2
    // with QObject bodies instead of ServerListener's. Stock:
    // metaObject @0x26a4ac (20B) _ZNK14ServerListener10metaObjectEv,
    // qt_metacast @0x26a8e0 (64B), qt_metacall @0x26a920 (48B);
    // qt_static_metacall @0x26a5bc (734B HIDDEN) dispatches
    // qt_meta_data_ServerListener @0x3da184 (320B .rodata:
    // signalCount=11 idx 0-10, slots 11-12).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    uint32_t m_listenerWord0c;      // +0x0c
    uint32_t m_listenerWord10;      // +0x10
    const char *m_statusNames[26];  // +0x14..+0x7b
    bool m_multicastCntStatus;      // +0x7c
    uint8_t pad1[0x03];             // +0x7d..+0x7f
    OrcaMulticast *m_multicast;     // +0x80
    std::string m_printerName;      // +0x84 (assign @0xfa7ac; ctor @0xfa814 stores empty-rep ptr @0x6a12ac to both +0x84/+0x88)
    std::string m_string88;         // +0x88 (empty-rep store @0xfa818; inline string dtor in D1 @0xffb60)
    uint32_t m_word8c;              // +0x8c
    void *m_pair90[2];              // +0x90..+0x97
    void *m_pair98[2];              // +0x98..+0x9f
    void *m_pairA0[2];              // +0xa0..+0xa7
    // QFile storage: stock Qt 4.8.6 QFile is 8B on ARM32
    // (QIODevice: vptr+d_ptr; probe-verified sizeof(QFile)==8
    // with Linaro 4.9.4 + build/upstream-libs headers), matching
    // the polar_flash_client.cpp stub head. Tail below spelled
    // as in canonical polar_flash_client.cpp ServerListener
    // (ctor @0xfa7e4 + slot bodies): +0xb0 send-file counter
    // (slot_checkSendFile @0xfff30 ldr/str/add #176 @0x1000d0..
    // 0x1000e0), timers +0xb4/+0xb8 (ctor new QTimer @0xfaa3c/
    // @0xfaa76, connect timeout()->slot_* @0xfaa64/@0xfaa9e,
    // interval 1000 @0xfaaa2), heartbeat last/repeat @+0xc0/+0xc4
    // (slot_checkHeartBeat @0xfab5c: str last @0xfacd4, ++repeat
    // @0xfab84, cleared @0xfacb2/@0xfacd8).
    QFile m_file;                   // +0xa8..+0xaf
    int m_sendFileCount;            // +0xb0 (was pad_after_file)
    QTimer *m_checkSendFileTimer;   // +0xb4 (was m_timerA)
    QTimer *m_checkHeartBeatTimer;  // +0xb8 (was m_timerB)
    int m_heatBeatValue;            // +0xbc
    int m_heatBeatLastValue;        // +0xc0 (was m_wordC0)
    int m_heatBeatRepeatCount;      // +0xc4 (was m_wordC4)
    // ffsdk::Mutex values (pthread_mutex_t 24B) per
    // polar_flash_client.cpp ServerListener (lock/unlock on
    // m_heatBeatMutex/m_multicastMutex); replaces the former
    // opaque MutexStorage byte blobs with the evidenced type.
    ffsdk::Mutex m_heatBeatMutex;   // +0xc8 (-> +0xe0)
    ffsdk::Mutex m_multicastMutex;  // +0xe0 (-> +0xf8)
    uint8_t padF8[0x18];            // +0xf8..+0x10f
    bool m_flag110;                 // +0x110
    uint8_t pad111[0x03];           // +0x111..+0x113
    uint32_t m_word114;             // +0x114
    // +0x118 is a SerialObject* singleton pointer, NOT a QString
    // value: ctor @0xfaa2c calls SerialObject::getInstance(
    // QString const&,int) @0xb8d60 (arg built @0xfaa22..0xfaa2a)
    // and stores its return `str.w r0,[r4,#280]` @0xfaa30; the
    // QString temp @sp+20 is destroyed @0xfaa36. Consumer
    // slot_checkHeartBeat @0xfac8e loads +0x118 as `this` and
    // calls SerialObject::setConnectFlashPrint(bool) @0xb5860
    // (`ldr.w r0,[r4,#280]; movs r1,#0; bl`). D1 @0xffb60 has no
    // QString dtor for +0x118 (only the two std::string dtors
    // @+0x84/+0x88, QFile @+0xa8, Mutexes @+0xc8/+0xe0) --
    // spelling QString here (4B, same sizeof 0x11c) made any
    // vtable-emitting includer's ~ServerListener release a
    // bogus QString::free on the SerialObject pointer.
    // polar_flash_client.cpp carries the same misspelling
    // (out of scope here; its anchored bodies never touch
    // +0x118, so its RELOC rows are unaffected).
    class SerialObject *m_serialObject; // +0x118 (was m_qstring118)
    void initOrcaMulticast();
    void setHeatBeatValue();
    int getHeatBeatValue();
    void setMulticaseCntStatus(bool status);
    bool getMulticaseCntStatus();
    void changePrinterName(std::string name);
    void setMulticaseStatus(OrcaMulticast::ConnectStatus status);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char status);
    // Remaining cmd_* helpers in the .symtab listing below
    // (cmd_M104/cmd_G1/.../cmd_M662, getMachineStatus,
    // startMultiCase/stopMultiCase) stay record-only here:
    // polar_flash_client.cpp declares only the accessors above
    // plus cmdReceived/dataReceived.
    virtual void cmdReceived(const std::string &ip, int port, const std::string &cmd, std::string &rsp, bool &handled);
    virtual void dataReceived(const char *data, int len, bool &ok);

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026a4ac: ServerListener::metaObject() const
    // slot[ 1] @ 0x0026a8e0: ServerListener::qt_metacast(char const*)
    // slot[ 2] @ 0x0026a920: ServerListener::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000ffb60: ServerListener::~ServerListener()
    // slot[ 4] @ 0x000ffc48: ServerListener::~ServerListener()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x00101d04: ServerListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&)
    // slot[13] @ 0x000ffc64: ServerListener::dataReceived(char const*, int, bool&)
    // --- Secondary vtable group (+8, ffsdk::CommServer::CommListener, offset-to-top -8 @ 0x003da338) ---
    // slot[0] @ 0x000ffc40: _ZThn8_N14ServerListenerD1Ev (non-virtual thunk to ServerListener::~ServerListener())
    // slot[1] @ 0x000ffc5c: _ZThn8_N14ServerListenerD0Ev (non-virtual thunk to ServerListener::~ServerListener())
    // slot[2] @ 0x001020a0: _ZThn8_N14ServerListener11cmdReceivedERKSsiS1_RSsRb (non-virtual thunk to ServerListener::cmdReceived)
    // slot[3] @ 0x000fff28: _ZThn8_N14ServerListener12dataReceivedEPKciRb (non-virtual thunk to ServerListener::dataReceived)
    // slot[4] @ 0x0027242c: ffsdk::CommServer::CommListener::deviceEvent(ffsdk::DeviceEvent const&)
    // slot[5] @ 0x00272440: ffsdk::CommServer::CommListener::cmd_default(std::string const&, int, std::string const&, std::string&)

    // --- Discovered methods (.symtab) ---
    // 0x000f989c (428 B) _ZN14ServerListener17initOrcaMulticastEv
    //   ServerListener::initOrcaMulticast();
    // 0x000f9a48 (44 B) _ZN14ServerListener16setHeatBeatValueEv
    //   ServerListener::setHeatBeatValue();
    // 0x000f9a74 (28 B) _ZN14ServerListener16getHeatBeatValueEv
    //   ServerListener::getHeatBeatValue();
    // 0x000f9a90 (400 B) _ZN14ServerListener8cmd_M104ERKSsRSs
    //   ServerListener::cmd_M104(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000f9c20 (666 B) _ZN14ServerListener16getMachineStatusE14Machine_Status
    //   ServerListener::getMachineStatus(Machine_Status);
    // 0x000f9ebc (412 B) _ZN14ServerListener8cmd_M140ERKSsRSs
    //   ServerListener::cmd_M140(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa058 (350 B) _ZN14ServerListener6cmd_G1ERKSsRSs
    //   ServerListener::cmd_G1(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa1b8 (294 B) _ZN14ServerListener7cmd_G28ERKSsRSs
    //   ServerListener::cmd_G28(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa2e0 (390 B) _ZN14ServerListener7cmd_G90ERSs
    //   ServerListener::cmd_G90(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa468 (394 B) _ZN14ServerListener7cmd_G91ERSs
    //   ServerListener::cmd_G91(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa5f4 (362 B) _ZN14ServerListener7cmd_G92ERKSsRSs
    //   ServerListener::cmd_G92(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fa760 (30 B) _ZN14ServerListener21setMulticaseCntStatusEb
    //   ServerListener::setMulticaseCntStatus(bool);
    // 0x000fa780 (28 B) _ZN14ServerListener21getMulticaseCntStatusEv
    //   ServerListener::getMulticaseCntStatus();
    // 0x000fa79c (36 B) _ZN14ServerListener17changePrinterNameESs
    //   ServerListener::changePrinterName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000fa7c0 (12 B) _ZN14ServerListener18setMulticaseStatusEN13OrcaMulticast13ConnectStatusE
    //   ServerListener::setMulticaseStatus(OrcaMulticast::ConnectStatus);
    // 0x000fa7cc (12 B) _ZN14ServerListener14setConnectModeEh
    //   ServerListener::setConnectMode(unsigned char);
    // 0x000fa7d8 (12 B) _ZN14ServerListener13setBindStatusEh
    //   ServerListener::setBindStatus(unsigned char);
    // 0x000fa7e4 (886 B) _ZN14ServerListenerC1Ev
    //   ServerListener::ServerListener();
    // 0x000fa7e4 (886 B) _ZN14ServerListenerC2Ev
    //   ServerListener::ServerListener();
    // 0x000fab5c (492 B) _ZN14ServerListener19slot_checkHeartBeatEv
    //   ServerListener::slot_checkHeartBeat();
    // 0x000fad48 (476 B) _ZN14ServerListener7cmd_M17ERSs
    //   ServerListener::cmd_M17(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000faf24 (476 B) _ZN14ServerListener7cmd_M18ERSs
    //   ServerListener::cmd_M18(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fb100 (516 B) _ZN14ServerListener7cmd_M24ERSs
    //   ServerListener::cmd_M24(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fb304 (514 B) _ZN14ServerListener7cmd_M25ERSs
    //   ServerListener::cmd_M25(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fb508 (514 B) _ZN14ServerListener7cmd_M26ERSs
    //   ServerListener::cmd_M26(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fb70c (658 B) _ZN14ServerListener7cmd_M27ERSs
    //   ServerListener::cmd_M27(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fb9a0 (432 B) _ZN14ServerListener8cmd_M105ERSs
    //   ServerListener::cmd_M105(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fbb50 (748 B) _ZN14ServerListener8cmd_M106ERKSsRSs
    //   ServerListener::cmd_M106(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fbe3c (740 B) _ZN14ServerListener8cmd_M107ERKSsRSs
    //   ServerListener::cmd_M107(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fc120 (458 B) _ZN14ServerListener8cmd_M108ERKSsRSs
    //   ServerListener::cmd_M108(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fc2ec (456 B) _ZN14ServerListener8cmd_M112ERSs
    //   ServerListener::cmd_M112(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fc4b4 (664 B) _ZN14ServerListener8cmd_M114ERSs
    //   ServerListener::cmd_M114(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fc74c (2524 B) _ZN14ServerListener8cmd_M115ERSs
    //   ServerListener::cmd_M115(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fd128 (1286 B) _ZN14ServerListener8cmd_M119ERSs
    //   ServerListener::cmd_M119(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fd630 (456 B) _ZN14ServerListener8cmd_M144ERSs
    //   ServerListener::cmd_M144(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fd7f8 (456 B) _ZN14ServerListener8cmd_M145ERSs
    //   ServerListener::cmd_M145(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fd9c0 (564 B) _ZN14ServerListener8cmd_M146ERKSsRSs
    //   ServerListener::cmd_M146(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fdbf4 (560 B) _ZN14ServerListener8cmd_M601ERSs
    //   ServerListener::cmd_M601(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fde24 (388 B) _ZN14ServerListener8cmd_M602ERSs
    //   ServerListener::cmd_M602(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fdfa8 (458 B) _ZN14ServerListener8cmd_M611ERSs
    //   ServerListener::cmd_M611(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fe174 (458 B) _ZN14ServerListener8cmd_M612ERSs
    //   ServerListener::cmd_M612(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fe340 (364 B) _ZN14ServerListener8cmd_M650ERSs
    //   ServerListener::cmd_M650(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fe4ac (582 B) _ZN14ServerListener8cmd_M651ERSs
    //   ServerListener::cmd_M651(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fe6f4 (582 B) _ZN14ServerListener8cmd_M652ERSs
    //   ServerListener::cmd_M652(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fe93c (458 B) _ZN14ServerListener8cmd_M653ERKSsRSs
    //   ServerListener::cmd_M653(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000feb08 (458 B) _ZN14ServerListener8cmd_M654ERKSsRSs
    //   ServerListener::cmd_M654(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000fecd4 (1124 B) _ZN14ServerListener8cmd_M661ERSs
    //   ServerListener::cmd_M661(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000ff138 (446 B) _ZN14ServerListener8cmd_M663ERKSsRSs
    //   ServerListener::cmd_M663(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000ff2f8 (596 B) _ZN14ServerListener13stopMultiCaseEv
    //   ServerListener::stopMultiCase();
    // 0x000ff54c (1038 B) _ZN14ServerListener14startMultiCaseESs
    //   ServerListener::startMultiCase(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000ff95c (514 B) _ZN14ServerListener8cmd_M610ERKSsRSs
    //   ServerListener::cmd_M610(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000ffb60 (224 B) _ZN14ServerListenerD1Ev
    //   ServerListener::~ServerListener();
    // 0x000ffb60 (224 B) _ZN14ServerListenerD2Ev
    //   ServerListener::~ServerListener();
    // 0x000ffc40 (8 B) _ZThn8_N14ServerListenerD1Ev
    //   non-virtual thunk to ServerListener::~ServerListener();
    // 0x000ffc48 (18 B) _ZN14ServerListenerD0Ev
    //   ServerListener::~ServerListener();
    // 0x000ffc5c (8 B) _ZThn8_N14ServerListenerD0Ev
    //   non-virtual thunk to ServerListener::~ServerListener();
    // 0x000ffc64 (708 B) _ZN14ServerListener12dataReceivedEPKciRb
    //   ServerListener::dataReceived(char const*, int, bool&);
    // 0x000fff28 (8 B) _ZThn8_N14ServerListener12dataReceivedEPKciRb
    //   non-virtual thunk to ServerListener::dataReceived(char const*, int, bool&);
    // 0x000fff30 (720 B) _ZN14ServerListener18slot_checkSendFileEv
    //   ServerListener::slot_checkSendFile();
    // 0x00100200 (1164 B) _ZN14ServerListener7cmd_M23ERKSsRSs
    //   ServerListener::cmd_M23(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x0010068c (758 B) _ZN14ServerListener7cmd_M29ERSs
    //   ServerListener::cmd_M29(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00100984 (1934 B) _ZN14ServerListener7cmd_M28ERKSsRSs
    //   ServerListener::cmd_M28(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00101114 (3056 B) _ZN14ServerListener8cmd_M662ERKSsRSs
    //   ServerListener::cmd_M662(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00101d04 (924 B) _ZN14ServerListener11cmdReceivedERKSsiS1_RSsRb
    //   ServerListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&);
    // 0x001020a0 (8 B) _ZThn8_N14ServerListener11cmdReceivedERKSsiS1_RSsRb
    //   non-virtual thunk to ServerListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&);
    // 0x0026a4ac (20 B) _ZNK14ServerListener10metaObjectEv
    //   ServerListener::metaObject() const;
    // 0x0026a4c0 (54 B) _ZN14ServerListener19sig_cloudstartprintE7QStringbbb
    //   ServerListener::sig_cloudstartprint(QString, bool, bool, bool);
    // 0x0026a4f8 (30 B) _ZN14ServerListener15sig_printActionESs
    //   ServerListener::sig_printAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026a518 (34 B) _ZN14ServerListener14sig_printSpeedEi
    //   ServerListener::sig_printSpeed(int);
    // 0x0026a53c (16 B) _ZN14ServerListener8sig_M601Ev
    //   ServerListener::sig_M601();
    // 0x0026a54c (16 B) _ZN14ServerListener8sig_M602Ev
    //   ServerListener::sig_M602();
    // 0x0026a55c (16 B) _ZN14ServerListener30sig_cloudDownloadProgressCloseEv
    //   ServerListener::sig_cloudDownloadProgressClose();
    // 0x0026a56c (42 B) _ZN14ServerListener29sig_cloudDownloadProgressShowE7QStringS0_b
    //   ServerListener::sig_cloudDownloadProgressShow(QString, QString, bool);
    // 0x0026a598 (36 B) _ZN14ServerListener23sig_dialogOneButtonShowE9Icon_Type7QString
    //   ServerListener::sig_dialogOneButtonShow(Icon_Type, QString);
    // 0x0026a5bc (734 B) _ZN14ServerListener18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ServerListener::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026a89c (16 B) _ZN14ServerListener18sig_showMemoryListEv
    //   ServerListener::sig_showMemoryList();
    // 0x0026a8ac (34 B) _ZN14ServerListener30sig_fileTransferProcessUpdatedEi
    //   ServerListener::sig_fileTransferProcessUpdated(int);
    // 0x0026a8d0 (16 B) _ZN14ServerListener21sig_changePrinterNameEv
    //   ServerListener::sig_changePrinterName();
    // 0x0026a8e0 (64 B) _ZN14ServerListener11qt_metacastEPKc
    //   ServerListener::qt_metacast(char const*);
    // 0x0026a920 (48 B) _ZN14ServerListener11qt_metacallEN11QMetaObject4CallEiPPv
    //   ServerListener::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset pins (fail compile on drift; emit no code): ctor
// @0xfa7e4 members @+0x0c, QFile @+0xa8, timers @+0xb4/+0xb8,
// heatBeatMutex @+0xc8 (setHeatBeatValue), SerialObject* @+0x118;
// OrcaMulticast per ff_batch7_net.cpp layout above. Spelled
// offsetof (identical constant; -Winvalid-offsetof still fires
// on polymorphic types).
typedef char serverlistener_assert_file[(offsetof(ServerListener, m_file) == 0xa8) ? 1 : -1];
typedef char serverlistener_assert_timerA[(offsetof(ServerListener, m_checkSendFileTimer) == 0xb4) ? 1 : -1];
typedef char serverlistener_assert_size[(sizeof(ServerListener) == 0x11c) ? 1 : -1];
typedef char serverlistener_assert_heatbeat[(offsetof(ServerListener, m_heatBeatMutex) == 0xc8) ? 1 : -1];
typedef char serverlistener_assert_serial[(offsetof(ServerListener, m_serialObject) == 0x118) ? 1 : -1];
typedef char serverlistener_assert_orca_size[(sizeof(OrcaMulticast) == 0x54) ? 1 : -1];
typedef char serverlistener_assert_orca_mutex[(offsetof(OrcaMulticast, m_mutex) == 0x24) ? 1 : -1];
typedef char serverlistener_assert_orca_status[(offsetof(OrcaMulticast, m_status) == 0x50) ? 1 : -1];

#endif // REBREW_SCAFFOLD_SERVERLISTENER_H
