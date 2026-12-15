#ifndef REBREW_SCAFFOLD_POLARCLIENT_H
#define REBREW_SCAFFOLD_POLARCLIENT_H

#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <stdint.h>
#include <pthread.h>
#include <string>

class DownLoadFile;

// TU boundary (consolidation review): types-only header, no
// ownership. Bound bodies stay in their current class-grouped TUs
// (no VA moved; rehome needs a toml rebind + destination edit out
// of scope): PolarClient.cpp body 0x0015ef00.. + moc_PolarClient
// 0x0026c43c.. in polar_flash_client.cpp (metaObject @0x0026c43c,
// qt_metacast/qt_static_metacall/qt_metacall in its moc range;
// tu-coverage.txt PolarClient.cpp 46/133, moc_PolarClient.cpp
// 14/16), ~PolarClient @0x0015fbf0 in ff_batch7_dtors.cpp. All -O2;
// do not merge -O0 ffsdk bodies here. Header comment in
// polar_flash_client.cpp is the canonical TU map for this class.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003de8a8, 12B OBJECT sec15
// (.rodata)) & vtable (_ZTV @ 0x003de8b8, 56B OBJECT sec15 (.rodata)).
// Qt4 meta-object: staticMetaObject @0x003de320 (16B, sec15) =
// {super _ZN7QObject16staticMetaObjectE, stringdata
// _ZL30qt_meta_stringdata_PolarClient @0x003de330 (762B, sec15),
// data _ZL24qt_meta_data_PolarClient @0x003de62c (620B, sec15;
// rev6, methodCount 28, signalCount 11), extraData
// _ZN11PolarClient25staticMetaObjectExtraDataE @0x003de8f0 (8B)}.
class PolarClient : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003de320, super=QObject)
    // .symtab: staticMetaObject @0x3de320 16B .rodata sec15 (super
    // _ZN7QObject16staticMetaObjectE @0x6a14b8 .bss sec26, in imported
    // Qt lib); no inst* singleton in .symtab; declared-only.
    static const QMetaObject staticMetaObject;
public:
    // Verified layout (canonical TU: polar_flash_client.cpp ctor
    // @0x15f3b8 stores; QObject base 0x08B, sizeof 0x110).
    DownLoadFile *m_downloadFile;     // +0x08 new in ctor
    bool m_downloadFileFlag;          // +0x0c ctor strb 0
    // No binary-evidenced name for +0x10/+0x14 (ctor empty-rep only;
    // no metaObject/UI string, no semantic access in canonical TU):
    // keep offset name per task rule (never guess). Same for the
    // 18-string run at +0xa4 and string at +0xf0 below.
    std::string strings_0x10[2];      // +0x10/+0x14 empty-rep inited
    std::string m_printerJobId;       // +0x18
    bool m_printingFlag;              // +0x1c
    uint8_t pad1d[0x03];              // +0x1d..+0x1f
    int m_currentJobState;            // +0x20
    bool m_stopFlag;                  // +0x24
    bool m_sendFlag;                  // +0x25 ctor strb 1
    bool m_cloudStarted;              // +0x26
    uint8_t pad27;                    // +0x27
    int m_downloadProgress;           // +0x28
    int m_currentPrintState;          // +0x2c
    std::string m_polarCloudAccount;  // +0x30
    std::string m_polarCloudPINCode;  // +0x34
    std::string m_polarCloudSerialNo; // +0x38
    int m_timerWord3c;                // +0x3c (no separate access evidenced)
    QTimer *m_statusTimer;            // +0x40
    pthread_mutex_t m_videoMutex;     // +0x44 size 0x18 to +0x5c
    pthread_mutex_t m_dlMutex;        // +0x5c size 0x18 to +0x74
    pthread_mutex_t m_jobMutex;       // +0x74 size 0x18 to +0x8c
    pthread_mutex_t m_mutex_8c;       // +0x8c size 0x18 to +0xa4 (mutex_init @0x15f440; no lock-site name evidenced)
    std::string strings_0xa4[18];     // +0xa4..+0xe8 empty-rep inited (no evidenced name)
    bool m_sendingVideoFlag;          // +0xec
    uint8_t pad_ed[0x03];             // +0xed..+0xef
    std::string string_0xf0;          // +0xf0 (no evidenced name)
    bool m_sendingVideo;              // +0xf4
    uint8_t pad_f5[0x03];             // +0xf5..+0xf7
    QTimer *m_networkTimer;           // +0xf8
    int m_networkCheckCount;          // +0xfc
    struct ClientGroup {              // +0x100 sizeof 0x10
        QMutex m_clientMutex;         // +0x100 4B qmutex.h
        void *sharedPtrObject;        // +0x104 shared_ptr object half
        void *sharedPtrControl;       // +0x108 shared_ptr control half
        void *m_clientObject;         // +0x10c
    } m_client;                       // +0x100..+0x110
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_Register_success()
    //   signal: sig_start_Register(QString)
    //   signal: sig_conneted_polarcloud()
    //   signal: sig_error_close_polarcloud()
    //   signal: sig_cloudstartprint(QString,bool,bool,bool)
    //   signal: sig_printAction(std::string)
    //   signal: sig_cloudDownloadProgressClose()
    //   signal: sig_cloudDownloadProgressShow(QString,QString,bool)
    //   signal: sig_cloudDownloadErrorDialogShow(Icon_Type,QString)
    //   signal: sig_emitShotPic()
    //   signal: sig_reconnect()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   polarCloudStart()
    //   slot:   polarCloudStop()
    //   slot:   func_emit_cloudPrint(QString)
    //   slot:   file_download_completed(QString)
    //   slot:   slot_connect_cloud()
    //   slot:   statusUpdate()
    //   slot:   cancelStatusUpdate()
    //   slot:   sendPrintingStatus(QString)
    //   slot:   sendPauseStatus()
    //   slot:   sendCancelStatus()
    //   slot:   sendResumeStatus()
    //   slot:   sendCompleteStatus()
    //   slot:   sendIdleStatus()
    //   slot:   slot_checkNetwork()
    //   slot:   emitShotPic()
    //   slot:   polarPictureUpdate()
    //   slot:   slot_reconnect()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026c43c: PolarClient::metaObject() const
    // slot[ 1] @ 0x0026c9fc: PolarClient::qt_metacast(char const*)
    // slot[ 2] @ 0x0026ca28: PolarClient::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0015f834: PolarClient::~PolarClient()
    // slot[ 4] @ 0x0015fbf0: PolarClient::~PolarClient()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x0015ef00 (30 B) _ZN11PolarClient19setSendingVideoFlagEb
    //   PolarClient::setSendingVideoFlag(bool);
    // 0x0015ef20 (28 B) _ZN11PolarClient19getSendingVideoFlagEv
    //   PolarClient::getSendingVideoFlag();
    // 0x0015ef3c (138 B) _ZN11PolarClient29emitCloudDownloadProgressShowE7QStringS0_
    //   PolarClient::emitCloudDownloadProgressShow(QString, QString);
    // 0x0015efc8 (28 B) _ZN11PolarClient26setCurrentDownloadProgressEi
    //   PolarClient::setCurrentDownloadProgress(int);
    // 0x0015efe4 (30 B) _ZN11PolarClient26getCurrentDownloadProgressERi
    //   PolarClient::getCurrentDownloadProgress(int&);
    // 0x0015f004 (16 B) _ZN11PolarClient21checkTheNetworkStatusEv
    //   PolarClient::checkTheNetworkStatus();
    // 0x0015f014 (4 B) _ZN11PolarClient11emitShotPicEv
    //   PolarClient::emitShotPic();
    // 0x0015f018 (852 B) _ZN11PolarClient18readFileIntoStringEPc
    //   PolarClient::readFileIntoString(char*);
    // 0x0015f36c (1222 B) _ZN11PolarClientC1Ev
    //   PolarClient::PolarClient();
    // 0x0015f36c (1222 B) _ZN11PolarClientC2Ev
    //   PolarClient::PolarClient();
    // 0x0015f834 (956 B) _ZN11PolarClientD1Ev
    //   PolarClient::~PolarClient();
    // 0x0015f834 (956 B) _ZN11PolarClientD2Ev
    //   PolarClient::~PolarClient();
    // 0x0015fbf0 (18 B) _ZN11PolarClientD0Ev
    //   PolarClient::~PolarClient();
    // 0x0015fc04 (504 B) _ZN11PolarClient15polarCloudStartEv
    //   PolarClient::polarCloudStart();
    // 0x0015fdfc (136 B) _ZN11PolarClient15mustStopConnectEv
    //   PolarClient::mustStopConnect();
    // 0x0015fe84 (216 B) _ZN11PolarClient24emitCloudErrorDialogShowE7QStringS0_
    //   PolarClient::emitCloudErrorDialogShow(QString, QString);
    // 0x0015ff5c (232 B) _ZN11PolarClient20func_emit_cloudPrintE7QString
    //   PolarClient::func_emit_cloudPrint(QString);
    // 0x00160044 (1284 B) _ZN11PolarClient23file_download_completedE7QString
    //   PolarClient::file_download_completed(QString);
    // 0x00160548 (2302 B) _ZN11PolarClient18slot_connect_cloudEv
    //   PolarClient::slot_connect_cloud();
    // 0x00160e48 (188 B) _ZN11PolarClient18cancelStatusUpdateEv
    //   PolarClient::cancelStatusUpdate();
    // 0x00160f04 (160 B) _ZN11PolarClient14polarCloudStopEv
    //   PolarClient::polarCloudStop();
    // 0x00160fa4 (1908 B) _ZN11PolarClient25handleCmdRegisterResponseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdRegisterResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00161718 (516 B) _ZN11PolarClient15handleCmdResumeERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdResume(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x0016191c (1524 B) _ZN11PolarClient20handleCmdTemperatureERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdTemperature(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00161f10 (560 B) _ZN11PolarClient15handleCmdDeleteERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdDelete(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00162140 (1120 B) _ZN11PolarClient27handleCmdUnregisterResponseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdUnregisterResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x001625a0 (1164 B) _ZN11PolarClient20setPolarPrinterJobIdESs
    //   PolarClient::setPolarPrinterJobId(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00162a2c (404 B) _ZN11PolarClient15sendCameraVideoEv
    //   PolarClient::sendCameraVideo();
    // 0x00162bc0 (7274 B) _ZN11PolarClient23handleCmdGetUrlResponseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdGetUrlResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x0016482c (788 B) _ZN11PolarClient10unregisterEv
    //   PolarClient::unregister();
    // 0x00164b40 (4 B) _ZN11PolarClient17unregisterPrinterEv
    //   PolarClient::unregisterPrinter();
    // 0x00164b44 (168 B) _ZN11PolarClient8OnOpenedEv
    //   PolarClient::OnOpened();
    // 0x00164bec (160 B) _ZN11PolarClient8OnFailedEv
    //   PolarClient::OnFailed();
    // 0x00164c8c (160 B) _ZN11PolarClient14OnReconnectingEv
    //   PolarClient::OnReconnecting();
    // 0x00164d2c (224 B) _ZN11PolarClient13OnReconnectedEv
    //   PolarClient::OnReconnected();
    // 0x00164e0c (380 B) _ZN11PolarClient8OnClosedERKN4ssio6client12close_reasonE
    //   PolarClient::OnClosed(ssio::client::close_reason const&);
    // 0x00164f88 (376 B) _ZN11PolarClient14OnSocketOpenedERKSs
    //   PolarClient::OnSocketOpened(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00165100 (264 B) _ZN11PolarClient14slot_reconnectEv
    //   PolarClient::slot_reconnect();
    // 0x00165208 (176 B) _ZN11PolarClient14OnSocketClosedERKSs
    //   PolarClient::OnSocketClosed(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001652b8 (1032 B) _ZN11PolarClient6getUrlESs
    //   PolarClient::getUrl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001656c0 (500 B) _ZN11PolarClient15setPrintingFlagEb
    //   PolarClient::setPrintingFlag(bool);
    // 0x001658b4 (1188 B) _ZN11PolarClient22handleCmdHelloResponseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdHelloResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00165d58 (396 B) _ZN11PolarClient20sendPolarCameraVideoE7QString
    //   PolarClient::sendPolarCameraVideo(QString);
    // 0x00165ee4 (1800 B) _ZN11PolarClient14registerDeviceEv
    //   PolarClient::registerDevice();
    // 0x001665ec (496 B) _ZN11PolarClient11getIPAndMACER7QStringS1_
    //   PolarClient::getIPAndMAC(QString&, QString&);
    // 0x001667dc (2592 B) _ZN11PolarClient5helloESs
    //   PolarClient::hello(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001671fc (616 B) _ZN11PolarClient7execOutER7QStringS1_
    //   PolarClient::execOut(QString&, QString&);
    // 0x00167464 (948 B) _ZN11PolarClient16handleCmdWelcomeERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdWelcome(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00167818 (332 B) _ZN11PolarClient17slot_checkNetworkEv
    //   PolarClient::slot_checkNetwork();
    // 0x00167964 (3722 B) _ZN11PolarClient12statusUpdateEv
    //   PolarClient::statusUpdate();
    // 0x001687f0 (220 B) _ZN11PolarClient30emitCloudDownloadProgressCloseEv
    //   PolarClient::emitCloudDownloadProgressClose();
    // 0x001688cc (46 B) _ZN11PolarClient18sendPrintingStatusE7QString
    //   PolarClient::sendPrintingStatus(QString);
    // 0x00168bd4 (38 B) _ZN11PolarClient15sendPauseStatusEv
    //   PolarClient::sendPauseStatus();
    // 0x00168bfc (146 B) _ZN11PolarClient16sendCancelStatusEv
    //   PolarClient::sendCancelStatus();
    // 0x00168c90 (38 B) _ZN11PolarClient16sendResumeStatusEv
    //   PolarClient::sendResumeStatus();
    // 0x00168cb8 (52 B) _ZN11PolarClient18sendCompleteStatusEv
    //   PolarClient::sendCompleteStatus();
    // 0x00168cec (184 B) _ZN11PolarClient14sendIdleStatusEv
    //   PolarClient::sendIdleStatus();
    // 0x00168da4 (2460 B) _ZN11PolarClient14handleCmdPrintERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdPrint(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00169740 (500 B) _ZN11PolarClient15handleCmdCancelERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdCancel(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00169934 (1232 B) _ZN11PolarClient14handleCmdPauseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::handleCmdPause(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x00169e04 (906 B) _ZN11PolarClient12OnNewMessageERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
    //   PolarClient::OnNewMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::shared_ptr<ssio::message> const&, bool, ssio::message::list&);
    // 0x0016a9d0 (1410 B) _ZN11PolarClient18polarPictureUpdateEv
    //   PolarClient::polarPictureUpdate();
    // 0x0026c43c (20 B) _ZNK11PolarClient10metaObjectEv
    //   PolarClient::metaObject() const;
    // 0x0026c450 (16 B) _ZN11PolarClient20sig_Register_successEv
    //   PolarClient::sig_Register_success();
    // 0x0026c460 (30 B) _ZN11PolarClient18sig_start_RegisterE7QString
    //   PolarClient::sig_start_Register(QString);
    // 0x0026c480 (16 B) _ZN11PolarClient23sig_conneted_polarcloudEv
    //   PolarClient::sig_conneted_polarcloud();
    // 0x0026c490 (16 B) _ZN11PolarClient26sig_error_close_polarcloudEv
    //   PolarClient::sig_error_close_polarcloud();
    // 0x0026c4a0 (54 B) _ZN11PolarClient19sig_cloudstartprintE7QStringbbb
    //   PolarClient::sig_cloudstartprint(QString, bool, bool, bool);
    // 0x0026c4d8 (30 B) _ZN11PolarClient15sig_printActionESs
    //   PolarClient::sig_printAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026c4f8 (16 B) _ZN11PolarClient30sig_cloudDownloadProgressCloseEv
    //   PolarClient::sig_cloudDownloadProgressClose();
    // 0x0026c508 (42 B) _ZN11PolarClient29sig_cloudDownloadProgressShowE7QStringS0_b
    //   PolarClient::sig_cloudDownloadProgressShow(QString, QString, bool);
    // 0x0026c534 (36 B) _ZN11PolarClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
    //   PolarClient::sig_cloudDownloadErrorDialogShow(Icon_Type, QString);
    // 0x0026c558 (1154 B) _ZN11PolarClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PolarClient::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026c9dc (16 B) _ZN11PolarClient15sig_emitShotPicEv
    //   PolarClient::sig_emitShotPic();
    // 0x0026c9ec (16 B) _ZN11PolarClient13sig_reconnectEv
    //   PolarClient::sig_reconnect();
    // 0x0026c9fc (44 B) _ZN11PolarClient11qt_metacastEPKc
    //   PolarClient::qt_metacast(char const*);
    // 0x0026ca28 (48 B) _ZN11PolarClient11qt_metacallEN11QMetaObject4CallEiPPv
    //   PolarClient::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified layout pins (ARM32, ILP32 only; QObject base 0x08).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char pc_assert_size[(sizeof(PolarClient) == 0x110) ? 1 : -1];
typedef char pc_assert_dl[(offsetof(PolarClient, m_downloadFile) == 0x08) ? 1 : -1];
typedef char pc_assert_jobid[(offsetof(PolarClient, m_printerJobId) == 0x18) ? 1 : -1];
typedef char pc_assert_acct[(offsetof(PolarClient, m_polarCloudAccount) == 0x30) ? 1 : -1];
typedef char pc_assert_timer[(offsetof(PolarClient, m_statusTimer) == 0x40) ? 1 : -1];
typedef char pc_assert_video_mutex[(offsetof(PolarClient, m_videoMutex) == 0x44) ? 1 : -1];
typedef char pc_assert_strings_a4[(offsetof(PolarClient, strings_0xa4) == 0xa4) ? 1 : -1];
typedef char pc_assert_net_timer[(offsetof(PolarClient, m_networkTimer) == 0xf8) ? 1 : -1];
typedef char pc_assert_client[(offsetof(PolarClient, m_client) == 0x100) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_POLARCLIENT_H
// LIBRARY re-audit 2026-12-15: Qt 4.8.6 DT_NEEDED, staged headers emit no LIBRARY rows for this TU; bound bodies are first-party FUNCTION (polar_flash_client.cpp).

