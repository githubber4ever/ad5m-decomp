#ifndef REBREW_SCAFFOLD_MQTTMANAGER_H
#define REBREW_SCAFFOLD_MQTTMANAGER_H

#include <QtCore/QObject>
#include <QtCore/QMutex>
#include <string>

namespace mqtt { class async_client; }
struct MqttMgrRegInfo;

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d75fc) & vtable (_ZTV @ 0x003d7608)
class MqttManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7398, super=QObject)
public:
    static const QMetaObject staticMetaObject; // _ZN11MqttManager16staticMetaObjectE @0x3d7398 16B .rodata
    static const void *const staticMetaObjectExtraData[2]; // _ZN11MqttManager25staticMetaObjectExtraDataE @0x3d7640 8B .rodata sec15 {0,qt_static_metacall@0x2686b9} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    // Verified layout (ctor 0x0003dcc4; setRegInfo 0x0003e488;
    // getInstance .bss 68B @0x6a2324): m_client +0x08 (str in ctor,
    // ldr in getMqttCntStatus), word +0x0c, bools +0x10/+0x11/+0x12,
    // 10 std::string +0x14..+0x3c (7 named per setRegInfo log,
    // canonical ff_batch9_struct_dtors.cpp MqttMgrRegInfo),
    // QMutex +0x3c/+0x40 (lock/unlock ldrex/strex in setRegInfo),
    // sizeof 0x44=68.
    mqtt::async_client *m_client; // +0x08
    int m_word_0c;             // +0x0c (zeroed in ctor @0x3dcc4 str r3,[this,#12]; no other access evidenced -- getMqttCntStatus @0x3d660 loads [this+8] m_client, cbz, derefs vptr+0x44/isConnected, not +0x0c; former m_mqttCnt name implied a counter never evidenced)
    bool m_bool_10;                // +0x10 (strbeq 0 in setRegInfo)
    bool m_bool_11;                // +0x11
    bool m_bool_12;                // +0x12
    unsigned char m_pad_13;        // +0x13
    std::string m_server;          // +0x14 "Server: "
    std::string m_sn;              // +0x18 "SN: "
    std::string m_mqttPassword;    // +0x1c "MqttPassword: "
    std::string m_mqttName;        // +0x20 "MqttName: "
    std::string m_gTopic;          // +0x24 "gTopic: "
    std::string m_pTopic;          // +0x28 "pTopic: "
    std::string m_deviceId;        // +0x2c "DeviceID: "
    std::string m_str_30;          // +0x30 (copied in setRegInfo @0x3e57c / getRegInfo @0x3d50a, never logged; no semantic name evidenced)
    std::string m_str_34;          // +0x34 (copied in setRegInfo @0x3e588 / getRegInfo @0x3d516, never logged)
    std::string m_str_38;          // +0x38 (copied in setRegInfo @0x3e594 / getRegInfo @0x3d522, never logged)
    QMutex m_mutex_3c;             // +0x3c (4B lock object)
    QMutex m_mutex_40;             // +0x40 (4B lock object)
    // Local-static singleton: _ZZN11MqttManager11getInstanceEvE8instance
    // @0x6a2324 68B .bss sec26 (guard _ZGVZN11MqttManager11getInstanceEvE8instance
    // @0x6a2368 4B); no _ZN11MqttManager11getInstanceEv FUNC in .symtab.
    static MqttManager *getInstance();
    MqttManager(QObject *parent = 0); // _ZN11MqttManagerC1EP7QObject/C2 @0x0003dcc4
    virtual ~MqttManager(); // _ZN11MqttManagerD1Ev/D2Ev @0x0003ded4, D0 @0x0003e474
    void getRegInfo(); // @0x0003d478
    bool getMqttCntStatus(); // @0x0003d660 (mqtt_update_mgr.cpp; ldr [this+8], cbz r0)
    void buildConnectOptions(); // @0x0003d688
    void setRegInfo(const MqttMgrRegInfo &info); // @0x0003e488 (MqttMgrRegInfo canonical ff_batch9_struct_dtors.cpp)
    void startConnectMqttAsync(); // @0x0003e980
    void sendTeamDataMsg(const std::string &msg); // @0x0003ee7c
    void mqttInit(const std::string &a, const std::string &b); // @0x0003f7d0
    void subscribeTopics(); // @0x0003fdb0
    void onReconnectedSuccess(); // @0x00040220 (mqtt_update_mgr.cpp)
    void mqttLogin(); // @0x00040234
    void mqttLogout(); // @0x000406ec
    void doConnectMqttInThread(); // @0x00040c88
    static void *connectMqttThreadFunc(void *arg); // @0x000412d4 (push{r3,lr}; bl doConnectMqttInThread; movs r0,#0)
    void handleRecvMsg(const std::string &a, const std::string &b); // @0x000412e0
    void getMqttConnectInfo(); // @0x00041fe0
    void stopConnectMqtt(); // @0x00042e40
    void sigMqttConnected(); // @0x00268624
    void sigMqttDisconnected(); // @0x00268634
    void sigMqttLoginFailed(); // @0x00268644
    void sigLogouted(); // @0x00268654
    void sigUpdateMsg(); // @0x00268664
    void sigPrivateNoticeMsg(std::string _t1, std::string _t2, std::string _t3); // @0x00268674
    void sigSystemNoticeMsg(std::string _t1, std::string _t2); // @0x00268698
    void sigNimRecvMsg(const std::string &_t1); // @0x00268984
    void sigMqttConnectLost(); // @0x002689a4
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x002686b8
    // Nested callback: _ZTIN11MqttManager12MqttCallbackE @0x39842c 12B
    // .rodata, _ZTVN11MqttManager12MqttCallbackE @0x398320 32B .rodata
    // (slots D1/D0/connected/connection_lost/message_arrived/
    // delivery_complete; connected not overridden, cf. ff_batch7_extra.cpp).
    // TU provenance (consolidation, re-verified 2026-12-15):
    // STT_FILE mqttManager.cpp -> mqttmanager.cpp is MIXED -O2/-O3
    // ({-O2: 22, -O3: 8} per cpp_elf_import.py consolidate, 10 movable
    // + 5 already-home, conflicted) -- split by flag group before any
    // move; never merge with -O0 paho/libstdc++ TUs. Movable first-party
    // D0 @0x3e474 stays in ff_batch7_dtors.cpp; the -O3 movable set
    // (0x42fd8..0x4303c) stays in lib_batch8_mqttpp.cpp; MqttMgrRegInfo
    // dtor @0x434e8 stays in ff_batch9_struct_dtors.cpp. Unmatched
    // first-party members below stay in skeletons/mqttManager.cpp;
    // moc TU stays separate (moc_mqttManager.cpp). No move taken.
    class MqttCallback;
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigMqttConnected()
    //   signal: sigMqttDisconnected()
    //   signal: sigMqttLoginFailed()
    //   signal: sigLogouted()
    //   signal: sigUpdateMsg()
    //   signal: sigPrivateNoticeMsg(std::string,std::string,std::string)
    //   signal: sigSystemNoticeMsg(std::string,std::string)
    //   signal: sigNimRecvMsg(std::string)
    //   signal: sigMqttConnectLost()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   onReconnectedSuccess()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268610: MqttManager::metaObject() const
    // slot[ 1] @ 0x002689b4: MqttManager::qt_metacast(char const*)
    // slot[ 2] @ 0x002689e0: MqttManager::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0003ded4: MqttManager::~MqttManager()
    // slot[ 4] @ 0x0003e474: MqttManager::~MqttManager()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x0003d478 (486 B) _ZN11MqttManager10getRegInfoEv
    //   MqttManager::getRegInfo();
    // 0x0003d660 (40 B) _ZN11MqttManager16getMqttCntStatusEv
    //   MqttManager::getMqttCntStatus();
    // 0x0003d688 (1596 B) _ZN11MqttManager19buildConnectOptionsEv
    //   MqttManager::buildConnectOptions();
    // 0x0003dcc4 (528 B) _ZN11MqttManagerC1EP7QObject
    //   MqttManager::MqttManager(QObject*);
    // 0x0003dcc4 (528 B) _ZN11MqttManagerC2EP7QObject
    //   MqttManager::MqttManager(QObject*);
    // 0x0003ded4 (1438 B) _ZN11MqttManagerD1Ev
    //   MqttManager::~MqttManager();
    // 0x0003ded4 (1438 B) _ZN11MqttManagerD2Ev
    //   MqttManager::~MqttManager();
    // 0x0003e474 (18 B) _ZN11MqttManagerD0Ev
    //   MqttManager::~MqttManager();
    // 0x0003e488 (1272 B) _ZN11MqttManager10setRegInfoERK14MqttMgrRegInfo
    //   MqttManager::setRegInfo(MqttMgrRegInfo const&);
    // 0x0003e980 (1276 B) _ZN11MqttManager21startConnectMqttAsyncEv
    //   MqttManager::startConnectMqttAsync();
    // 0x0003ee7c (2388 B) _ZN11MqttManager15sendTeamDataMsgERKSs
    //   MqttManager::sendTeamDataMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0003f7d0 (1048 B) _ZN11MqttManager8mqttInitERKSsS1_
    //   MqttManager::mqttInit(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0003fdb0 (1136 B) _ZN11MqttManager15subscribeTopicsEv
    //   MqttManager::subscribeTopics();
    // 0x00040220 (18 B) _ZN11MqttManager20onReconnectedSuccessEv
    //   MqttManager::onReconnectedSuccess();
    // 0x00040234 (1208 B) _ZN11MqttManager9mqttLoginEv
    //   MqttManager::mqttLogin();
    // 0x000406ec (1436 B) _ZN11MqttManager10mqttLogoutEv
    //   MqttManager::mqttLogout();
    // 0x00040c88 (1612 B) _ZN11MqttManager21doConnectMqttInThreadEv
    //   MqttManager::doConnectMqttInThread();
    // 0x000412d4 (10 B) _ZN11MqttManager21connectMqttThreadFuncEPv
    //   MqttManager::connectMqttThreadFunc(void*);
    // 0x000412e0 (3326 B) _ZN11MqttManager13handleRecvMsgERKSsS1_
    //   MqttManager::handleRecvMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00041fe0 (2620 B) _ZN11MqttManager18getMqttConnectInfoEv
    //   MqttManager::getMqttConnectInfo();
    // 0x00042e40 (408 B) _ZN11MqttManager15stopConnectMqttEv
    //   MqttManager::stopConnectMqtt();
    // 0x00268610 (20 B) _ZNK11MqttManager10metaObjectEv
    //   MqttManager::metaObject() const;
    // 0x00268624 (16 B) _ZN11MqttManager16sigMqttConnectedEv
    //   MqttManager::sigMqttConnected();
    // 0x00268634 (16 B) _ZN11MqttManager19sigMqttDisconnectedEv
    //   MqttManager::sigMqttDisconnected();
    // 0x00268644 (16 B) _ZN11MqttManager18sigMqttLoginFailedEv
    //   MqttManager::sigMqttLoginFailed();
    // 0x00268654 (16 B) _ZN11MqttManager11sigLogoutedEv
    //   MqttManager::sigLogouted();
    // 0x00268664 (16 B) _ZN11MqttManager12sigUpdateMsgEv
    //   MqttManager::sigUpdateMsg();
    // 0x00268674 (34 B) _ZN11MqttManager19sigPrivateNoticeMsgESsSsSs
    //   MqttManager::sigPrivateNoticeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00268698 (32 B) _ZN11MqttManager18sigSystemNoticeMsgESsSs
    //   MqttManager::sigSystemNoticeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002686b8 (714 B) _ZN11MqttManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MqttManager::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00268984 (30 B) _ZN11MqttManager13sigNimRecvMsgERKSs
    //   MqttManager::sigNimRecvMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x002689a4 (16 B) _ZN11MqttManager18sigMqttConnectLostEv
    //   MqttManager::sigMqttConnectLost();
    // 0x002689b4 (44 B) _ZN11MqttManager11qt_metacastEPKc
    //   MqttManager::qt_metacast(char const*);
    // 0x002689e0 (48 B) _ZN11MqttManager11qt_metacallEN11QMetaObject4CallEiPPv
    //   MqttManager::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char mqtt_assert_qobject_end[(sizeof(QObject) == 0x08) ? 1 : -1];
typedef char mqtt_assert_client[( __builtin_offsetof(MqttManager, m_client) == 0x08) ? 1 : -1];
typedef char mqtt_assert_server[( __builtin_offsetof(MqttManager, m_server) == 0x14) ? 1 : -1];
typedef char mqtt_assert_size[(sizeof(MqttManager) == 0x44) ? 1 : -1];
typedef char mqtt_assert_word_0c[( __builtin_offsetof(MqttManager, m_word_0c) == 0x0c) ? 1 : -1];
typedef char mqtt_assert_mutex_3c[( __builtin_offsetof(MqttManager, m_mutex_3c) == 0x3c) ? 1 : -1];
typedef char mqtt_assert_mutex_40[( __builtin_offsetof(MqttManager, m_mutex_40) == 0x40) ? 1 : -1];
typedef char mqtt_assert_bool10[( __builtin_offsetof(MqttManager, m_bool_10) == 0x10) ? 1 : -1];
typedef char mqtt_assert_str30[( __builtin_offsetof(MqttManager, m_str_30) == 0x30) ? 1 : -1];
typedef char mqtt_assert_str38[( __builtin_offsetof(MqttManager, m_str_38) == 0x38) ? 1 : -1];
typedef char mqtt_assert_device_id[( __builtin_offsetof(MqttManager, m_deviceId) == 0x2c) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_MQTTMANAGER_H
