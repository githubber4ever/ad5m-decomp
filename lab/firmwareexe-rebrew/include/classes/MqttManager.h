#ifndef REBREW_SCAFFOLD_MQTTMANAGER_H
#define REBREW_SCAFFOLD_MQTTMANAGER_H

#include <QtCore/QObject>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d75fc) & vtable (_ZTV @ 0x003d7608)
class MqttManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7398, super=QObject)
public:
    static const QMetaObject staticMetaObject; // _ZN11MqttManager16staticMetaObjectE @0x3d7398 16B .rodata
    // Local-static singleton: _ZZN11MqttManager11getInstanceEvE8instance
    // @0x6a2324 68B .bss sec26 (guard _ZGVZN11MqttManager11getInstanceEvE8instance
    // @0x6a2368 4B); no _ZN11MqttManager11getInstanceEv FUNC in .symtab.
    static MqttManager *getInstance();
    // Nested callback: _ZTIN11MqttManager12MqttCallbackE @0x39842c 12B
    // .rodata, _ZTVN11MqttManager12MqttCallbackE @0x398320 32B .rodata
    // (slots D1/D0/connected/connection_lost/message_arrived/
    // delivery_complete; connected not overridden, cf. ff_batch7_extra.cpp).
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

#endif // REBREW_SCAFFOLD_MQTTMANAGER_H
