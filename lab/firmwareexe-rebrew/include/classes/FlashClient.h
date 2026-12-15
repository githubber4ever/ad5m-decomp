#ifndef REBREW_SCAFFOLD_FLASHCLIENT_H
#define REBREW_SCAFFOLD_FLASHCLIENT_H

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <pthread.h>
#include <stdint.h>
#include <string>

#ifndef REBREW_ICON_TYPE_DEFINED
#define REBREW_ICON_TYPE_DEFINED
enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 }; // _3 per ff_batch11_mainwindow.cpp ConfirmDialog use
#endif
struct StatusRsp;
struct PrinterInfo;

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003da810) & vtable (_ZTV @ 0x003da820)
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): FlashClient is first-party FUNCTION
// (stock polar_flash_client.cpp; signals/slots below are FlashForge, incl. moc dispatch), never
// LIBRARY. Qt 4.8.6/libstdc++ weak/template LIBRARY rows emitted for its string/signal types live
// sourceless in toml; archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled, libgcc.a 0) touch none of its VAs.
class FlashClient : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003da380, super=QObject)
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    uint32_t m_word08;        // +0x08 raw (ctor no store; polar_flash_client.cpp)
    std::string m_str_0c;     // +0x0c PrinterInfo+0 copy (empty-rep 0x6a12ac)
    uint32_t m_word10;        // +0x10 raw
    std::string m_str_14;     // +0x14 "/data" literal @0x39e2f8
    uint32_t m_word18;        // +0x18 raw
    uint32_t m_word1c;        // +0x1c raw
    std::string m_str_20[12]; // +0x20..+0x4f PrinterInfo strings
    std::string m_str_50[5];  // +0x50..+0x63
    uint32_t m_word64;        // +0x64 raw (delaySetStatus ldr/str @0x102182)
    std::string m_str_68[7];  // +0x68..+0x83
    uint32_t m_word84;        // +0x84 raw staged @0x1021cc
    uint32_t m_word88;        // +0x88 raw
    uint32_t m_word8c;        // +0x8c raw
    std::string m_str_90;     // +0x90
    std::string m_str_94;     // +0x94
    uint32_t m_word98;        // +0x98 raw @0x1021f2
    std::string m_str_9c;     // +0x9c
    std::string m_str_a0[3];  // +0xa0..+0xab
    uint32_t m_wordAc;        // +0xac zeroed
    uint32_t m_wordB0;        // +0xb0 raw
    uint32_t m_wordB4;        // +0xb4 raw
    uint32_t m_wordsB8[8];    // +0xb8..+0xd7 memset 32B zero @0x102c54
    uint32_t m_wordD8;        // +0xd8 raw
    std::string m_str_dc;     // +0xdc empty-rep, not QString shared_null
    int m_downloadProgress;   // +0xe0 (set/getCurrentDownloadProgress, m_dlMutex)
    pthread_mutex_t m_statusMutex; // +0xe4 24B (ctor init @0x102db4)
    pthread_mutex_t m_dlMutex;     // +0xfc 24B (ctor init @0x102dbe)
    FlashClient(PrinterInfo const &info, std::string const &dir);
    virtual ~FlashClient();
    void start(); void changeStatus(); void machineStatusMonitor(); void cloudRun();
    void startPrint(QString); void doCmdPause(); void doCmdResume(); void doCmdCancel();
    void doDownloadFile(StatusRsp *); void completePrint(); void idlePrint();
    void cancelthreadPrint(); void setPrinterBusy(); void setPrinterReady(); void delaySetStatus();
    void sig_cloudDownloadProgressClose(); void sig_cloudDownloadProgressShow(QString, QString, bool);
    void sig_cloudDownloadErrorDialogShow(Icon_Type, QString); void sig_cloudregister_success();
    void sig_cloudregister_failed(); void sig_cloudregister_code();
    void sig_cloudstartprint(QString, bool, bool, bool); void sig_downloadfile(StatusRsp *);
    void sig_printAction(std::string); void sig_printernameorauthtokenchange(); void sig_getShotFromFlash();
    void setCurrentDownloadProgress(int); void getCurrentDownloadProgress(int &);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_cloudDownloadProgressClose()
    //   signal: sig_cloudDownloadProgressShow(QString,QString,bool)
    //   signal: sig_cloudDownloadErrorDialogShow(Icon_Type,QString)
    //   signal: sig_cloudregister_success()
    //   signal: sig_cloudregister_failed()
    //   signal: sig_cloudregister_code()
    //   signal: sig_cloudstartprint(QString,bool,bool,bool)
    //   signal: sig_downloadfile(StatusRsp_t*)
    //   signal: sig_printAction(std::string)
    //   signal: sig_printernameorauthtokenchange()
    //   signal: sig_getShotFromFlash()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   startPrint(QString)
    //   slot:   doCmdPause()
    //   slot:   doCmdResume()
    //   slot:   doCmdCancel()
    //   slot:   doDownloadFile(StatusRsp_t*)
    //   slot:   completePrint()
    //   slot:   idlePrint()
    //   slot:   cancelthreadPrint()
    //   slot:   setPrinterBusy()
    //   slot:   setPrinterReady()
    //   slot:   delaySetStatus()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026a950: FlashClient::metaObject() const
    // slot[ 1] @ 0x0026ae38: FlashClient::qt_metacast(char const*)
    // slot[ 2] @ 0x0026ae64: FlashClient::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00102f64: FlashClient::~FlashClient()
    // slot[ 4] @ 0x00103a48: FlashClient::~FlashClient()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x00102140 (2246 B) _ZN11FlashClient14delaySetStatusEv
    //   FlashClient::delaySetStatus();
    // 0x00102a08 (4 B) _ZN11FlashClient19emitGetRegisterCodeEv
    //   FlashClient::emitGetRegisterCode();
    // 0x00102a0c (30 B) _ZN11FlashClient30emitCloudDownloadProgressCloseEv
    //   FlashClient::emitCloudDownloadProgressClose();
    // 0x00102a2c (138 B) _ZN11FlashClient29emitCloudDownloadProgressShowE7QStringS0_
    //   FlashClient::emitCloudDownloadProgressShow(QString, QString);
    // 0x00102ab8 (102 B) _ZN11FlashClient32emitCloudDownloadErrorDialogShowE7QStringS0_
    //   FlashClient::emitCloudDownloadErrorDialogShow(QString, QString);
    // 0x00102b20 (30 B) _ZN11FlashClient26setCurrentDownloadProgressEi
    //   FlashClient::setCurrentDownloadProgress(int);
    // 0x00102b40 (32 B) _ZN11FlashClient26getCurrentDownloadProgressERi
    //   FlashClient::getCurrentDownloadProgress(int&);
    // 0x00102b60 (4 B) _ZN11FlashClient16getShotFromFlashEv
    //   FlashClient::getShotFromFlash();
    // 0x00102b64 (1022 B) _ZN11FlashClientC1ERK11PrinterInfoRKSs
    //   FlashClient::FlashClient(PrinterInfo const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00102b64 (1022 B) _ZN11FlashClientC2ERK11PrinterInfoRKSs
    //   FlashClient::FlashClient(PrinterInfo const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00102f64 (2788 B) _ZN11FlashClientD1Ev
    //   FlashClient::~FlashClient();
    // 0x00102f64 (2788 B) _ZN11FlashClientD2Ev
    //   FlashClient::~FlashClient();
    // 0x00103a48 (18 B) _ZN11FlashClientD0Ev
    //   FlashClient::~FlashClient();
    // 0x00103a5c (1076 B) _ZN11FlashClient5startEv
    //   FlashClient::start();
    // 0x00103e90 (2504 B) _ZN11FlashClient12changeStatusEv
    //   FlashClient::changeStatus();
    // 0x00104858 (796 B) _ZN11FlashClient20machineStatusMonitorEv
    //   FlashClient::machineStatusMonitor();
    // 0x00104b74 (1262 B) _ZN11FlashClient8cloudRunEv
    //   FlashClient::cloudRun();
    // 0x00105064 (428 B) _ZN11FlashClient14startPrintFileE7QString
    //   FlashClient::startPrintFile(QString);
    // 0x00105210 (396 B) _ZN11FlashClient18emitSigCloseCameraEv
    //   FlashClient::emitSigCloseCamera();
    // 0x0010539c (396 B) _ZN11FlashClient17emitSigOpenCameraEv
    //   FlashClient::emitSigOpenCamera();
    // 0x00105528 (416 B) _ZN11FlashClient9setStatusEv
    //   FlashClient::setStatus();
    // 0x001056c8 (416 B) _ZN11FlashClient9getStatusEv
    //   FlashClient::getStatus();
    // 0x00105868 (460 B) _ZN11FlashClient14setPrinterBusyEv
    //   FlashClient::setPrinterBusy();
    // 0x00105a34 (460 B) _ZN11FlashClient15setPrinterReadyEv
    //   FlashClient::setPrinterReady();
    // 0x00105c00 (920 B) _ZN11FlashClient14doDownloadFileEP9StatusRsp
    //   FlashClient::doDownloadFile(StatusRsp*);
    // 0x00106184 (484 B) _ZN11FlashClient10doCmdPauseEv
    //   FlashClient::doCmdPause();
    // 0x00106368 (412 B) _ZN11FlashClient24emitCloudRegisterSuccessEv
    //   FlashClient::emitCloudRegisterSuccess();
    // 0x00106c00 (448 B) _ZN11FlashClient13completePrintEv
    //   FlashClient::completePrint();
    // 0x00106dc0 (484 B) _ZN11FlashClient11doCmdResumeEv
    //   FlashClient::doCmdResume();
    // 0x00106fa4 (692 B) _ZN11FlashClient10startPrintE7QString
    //   FlashClient::startPrint(QString);
    // 0x00107258 (632 B) _ZN11FlashClient11doCmdCancelEv
    //   FlashClient::doCmdCancel();
    // 0x001074d0 (444 B) _ZN11FlashClient17changePrintStatusE9StatusRsp
    //   FlashClient::changePrintStatus(StatusRsp);
    // 0x0010768c (612 B) _ZN11FlashClient20emitCloudPrintCancelEv
    //   FlashClient::emitCloudPrintCancel();
    // 0x001078f0 (612 B) _ZN11FlashClient20emitCloudPrintResumeEv
    //   FlashClient::emitCloudPrintResume();
    // 0x00107b54 (612 B) _ZN11FlashClient19emitCloudPrintPauseEv
    //   FlashClient::emitCloudPrintPause();
    // 0x001089a0 (568 B) _ZN11FlashClient9idlePrintEv
    //   FlashClient::idlePrint();
    // 0x00108bd8 (744 B) _ZN11FlashClient17cancelthreadPrintEv
    //   FlashClient::cancelthreadPrint();
    // 0x00108ec0 (568 B) _ZN11FlashClient10clouldStopEv
    //   FlashClient::clouldStop();
    // 0x001090f8 (524 B) _ZN11FlashClient11handleErrorEi
    //   FlashClient::handleError(int);
    // 0x0026a950 (20 B) _ZNK11FlashClient10metaObjectEv
    //   FlashClient::metaObject() const;
    // 0x0026a964 (16 B) _ZN11FlashClient30sig_cloudDownloadProgressCloseEv
    //   FlashClient::sig_cloudDownloadProgressClose();
    // 0x0026a974 (42 B) _ZN11FlashClient29sig_cloudDownloadProgressShowE7QStringS0_b
    //   FlashClient::sig_cloudDownloadProgressShow(QString, QString, bool);
    // 0x0026a9a0 (36 B) _ZN11FlashClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
    //   FlashClient::sig_cloudDownloadErrorDialogShow(Icon_Type, QString);
    // 0x0026a9c4 (16 B) _ZN11FlashClient25sig_cloudregister_successEv
    //   FlashClient::sig_cloudregister_success();
    // 0x0026a9d4 (16 B) _ZN11FlashClient24sig_cloudregister_failedEv
    //   FlashClient::sig_cloudregister_failed();
    // 0x0026a9e4 (16 B) _ZN11FlashClient22sig_cloudregister_codeEv
    //   FlashClient::sig_cloudregister_code();
    // 0x0026a9f4 (54 B) _ZN11FlashClient19sig_cloudstartprintE7QStringbbb
    //   FlashClient::sig_cloudstartprint(QString, bool, bool, bool);
    // 0x0026aa2c (936 B) _ZN11FlashClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   FlashClient::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026add4 (36 B) _ZN11FlashClient16sig_downloadfileEP9StatusRsp
    //   FlashClient::sig_downloadfile(StatusRsp*);
    // 0x0026adf8 (30 B) _ZN11FlashClient15sig_printActionESs
    //   FlashClient::sig_printAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026ae18 (16 B) _ZN11FlashClient32sig_printernameorauthtokenchangeEv
    //   FlashClient::sig_printernameorauthtokenchange();
    // 0x0026ae28 (16 B) _ZN11FlashClient20sig_getShotFromFlashEv
    //   FlashClient::sig_getShotFromFlash();
    // 0x0026ae38 (44 B) _ZN11FlashClient11qt_metacastEPKc
    //   FlashClient::qt_metacast(char const*);
    // 0x0026ae64 (48 B) _ZN11FlashClient11qt_metacallEN11QMetaObject4CallEiPPv
    //   FlashClient::qt_metacall(QMetaObject::Call, int, void**);
};

// Canonical member layout (polar_flash_client.cpp ctor @0x00102b64,
// delaySetStatus @0x00102140; real-Qt QObject 8B base, sizeof 0x114):
//   m_word08 +0x08 (raw u32), m_str_0c +0x0c (std::string,
//   PrinterInfo+0 copy), m_word10 +0x10, m_str_14 +0x14
//   (std::string "/data" literal @0x39e2f8), m_word18 +0x18,
//   m_word1c +0x1c, m_str_20[12] +0x20..0x4f, m_str_50[5]
//   +0x50..0x63, m_word64 +0x64 (raw, delaySetStatus ldr/str
//   @0x102182), m_str_68[7] +0x68..0x83, m_word84/88/8c
//   +0x84..0x8f (3 raw words staged @0x1021cc), m_str_90 +0x90,
//   m_str_94 +0x94, m_word98 +0x98 (raw @0x1021f2), m_str_9c
//   +0x9c, m_str_a0[3] +0xa0..0xab, m_wordAc +0xac (zeroed),
//   m_wordB0 +0xb0, m_wordB4 +0xb4, m_wordsB8[8] +0xb8..0xd7
//   (memset 32B zero @0x102c54), m_wordD8 +0xd8, m_str_dc +0xdc
//   (empty-rep 0x6a12ac, not QString shared_null 0x6a1598).
//   m_downloadProgress +0xe0 (int; set/getCurrentDownloadProgress
//   @0x102b20/@0x102b40 lock m_dlMutex),
//   m_statusMutex +0xe4 (pthread_mutex_t 24B; ctor init @0x102db4),
//   m_dlMutex +0xfc (pthread_mutex_t 24B; ctor init @0x102dbe).
// Signals/slots above per qt_meta_data; methods cloudRun/start/
// changeStatus/... per .symtab list. ff_batch11_mainwindow.cpp
// includes this header (cloudRun pointer use, interior
// unaccessed); memberful spelling lives in
// polar_flash_client.cpp (verbatim offsets above); the
// pointer-only stub in ff_batch8_ui_extra.cpp (stub-Qt TU:
// setPrinterBusy/Ready/getCurrentDownloadProgress) keeps this
// interior unaccessed; do not redefine the class there.

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_FlashClient_str0c_0x0c[(__builtin_offsetof(FlashClient, m_str_0c) == 0x0c) ? 1 : -1];
typedef char rebrew_assert_FlashClient_dl_0xe0[(__builtin_offsetof(FlashClient, m_downloadProgress) == 0xe0) ? 1 : -1];
typedef char rebrew_assert_FlashClient_statusMutex_0xe4[(__builtin_offsetof(FlashClient, m_statusMutex) == 0xe4) ? 1 : -1];
typedef char rebrew_assert_FlashClient_dlMutex_0xfc[(__builtin_offsetof(FlashClient, m_dlMutex) == 0xfc) ? 1 : -1];
typedef char rebrew_assert_FlashClient_sizeof_0x114[(sizeof(FlashClient) == 0x114) ? 1 : -1];
#pragma GCC diagnostic pop
#endif // REBREW_SCAFFOLD_FLASHCLIENT_H
