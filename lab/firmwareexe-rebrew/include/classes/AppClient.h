#ifndef REBREW_SCAFFOLD_APPCLIENT_H
#define REBREW_SCAFFOLD_APPCLIENT_H

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <pthread.h>
#include <stdint.h>
#include <string>

// Icon_Type (canonical enum spelling per CancelDialog.h et al.,
// same values 0/1/2; duplicated here declaration-only to keep this
// header self-contained without pulling sibling scaffold headers).
// Guarded (REBREW_ICON_TYPE_DEFINED, cf. FlashClient.h/
// ResumeDialog.h) so co-inclusion with those headers -- both
// spell Icon_Type_3 -- compiles; values here stay 0/1/2.
#ifndef REBREW_ICON_TYPE_DEFINED
#define REBREW_ICON_TYPE_DEFINED
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};
#endif
struct AppRegInfo;
struct AppPostStatus;
struct AppPrintingInfo;
struct GcodeFileInfo;
class GlobalDomainManager;
class HttpCmdManager;
class MqttManager;
class NimManager;
namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (24B ARM32)
    void lock();
    void unlock();
};
} // namespace ffsdk
// Field names from .rodata debug strings in setDelayVideoInfo
// @0x1c21b8 (app_client.cpp canonical): jobID @0x3c238c (+0x00),
// authToken @0x3c23a8 (+0x04), deviceId @0x3c23c8 (+0x08); +0x0c
// copied @0x1c2224 never logged, +0x10 ctor-init only -- both keep
// offset names, no evidenced semantic name.
struct AppDelayVideoInfo {
    std::string jobID;     // +0x00
    std::string authToken; // +0x04
    std::string deviceId;  // +0x08
    std::string s_3;       // +0x0c (copied, never logged)
    std::string s_4;       // +0x10 (ctor-init only)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e4c60) & vtable (_ZTV @ 0x003e4c70)
// LIBRARY audit 2026-12-15: AppClient (FlashForge QObject, signals
// below) is first-party FUNCTION (stock appClient.cpp/moc), never
// LIBRARY; Qt 4.8.6 template/weak LIBRARY rows emitted for its
// signal types live sourceless in toml (note 'Qt 4.8.6').
class AppClient : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e3770, super=QObject)
public:
    // .symtab: staticMetaObject @0x3e3770 16B .rodata sec15
    // (super _ZN7QObject16staticMetaObjectE @0x6a14b8 .bss sec26);
    // staticMetaObjectExtraData @0x3e4ca8 8B HIDDEN .rodata sec15
    // (canonical sibling spelling; declared-only, no definition here).
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32, qobjectdefs.h:478),
    // not void*const[2]; nested spelling matches Serial.h /
    // ff_batch9_moc03.cpp precedents (decl-only, codegen-neutral).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26e751} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_printAction(std::string)
    //   signal: sig_printStateClear(std::string)
    //   signal: sig_regSuccess()
    //   signal: emitRetryTimes(int)
    //   signal: emitStartCheckMd5()
    //   signal: emitEndCheckMd5()
    //   signal: emitStateControl(std::string)
    //   signal: emitRemoveFromServer()
    //   signal: emitChangeUserInfo(std::string,std::string)
    //   signal: emitCameraControl(std::string)
    //   signal: emitLightControl(std::string)
    //   signal: emitReName(std::string)
    //   signal: emitCalibration(std::string,std::string)
    //   signal: emitPowerOff(std::string,int)
    //   signal: emitCircleFanControl(std::string,std::string)
    //   signal: emitTemperatureControl(int,int,int,int)
    //   signal: emitNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)
    //   signal: emitPrintAction(std::string,std::string)
    //   signal: emitPrintSetControl(float,int,int,int)
    //   signal: emitLocalFileUpdate()
    //   signal: emitUpdateDetail()
    //   signal: sig_cloudDownloadProgressClose()
    //   signal: sig_cloudDownloadProgressValue(int)
    //   signal: sig_cloudDownloadProgressShow(QString,QString,bool)
    //   signal: sig_cloudDownloadErrorDialogShow(Icon_Type,QString)
    //   signal: sig_cloudstartprint(QString,bool,bool,bool)
    //   signal: sig_DownloadUserSuccess()
    //   signal: sig_DownloadUserFail()
    //   signal: sigGetUserInfoResult(int)
    //   signal: tellMainFlashUserName()
    //   signal: tellMainFlashUserThum()
    //   signal: tellMainClearUserThum()
    //   signal: tellMainExistOut()
    //   signal: tellMainFlashMachineInfo()
    //   signal: tellExistOutFinished()
    //   signal: tellMainDisconnect()
    //   signal: tellMainDisconnectFailed()
    //   signal: tellMainConnect()
    //   signal: tellMainNimLoginFailed()
    //   signal: tellMainRegTimeOut()
    //   signal: systemNoticeMsg(QString,QString)
    //   signal: privateNoticeMsg(QString,QString,QString)
    //   signal: sigConnectLost()
    //   signal: emitCloudSliceQueueStart(std::string,int)
    //   signal: emitCloudSliceStart(std::string)
    //   signal: emitCloudSliceQueueUpdate(int)
    //   signal: emitCloudSliceProgressUpdate(int)
    //   signal: emitCloudSliceCancelQueue()
    //   signal: emitCloudSliceCancelSlice(std::string)
    //   signal: emitCloudSliceEnd()
    //   signal: emitCloudSliceCompleted()
    //   signal: emitCloudSliceTaskSame(std::string)
    //   signal: emitCloudSliceStartDeviceRet(std::string,std::string)
    //   signal: sig_excludeObjectsCmd(std::string)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   doRemoveFromServer()
    //   slot:   doRegSuccess()
    //   slot:   parseResponse(std::string,std::string)
    //   slot:   slotDomainChanged(std::string)
    //   slot:   slotAccountCleared()
    //   slot:   slotMqttMsg(std::string)
    //   slot:   slotHttpCmdMsg(std::string)
    //   slot:   doNimConnected()
    //   slot:   doNimLogoutPre()
    //   slot:   doNimLogouted()
    //   slot:   doNimUpdateMsg()
    //   slot:   slotSystemNoticeMsg(std::string,std::string)
    //   slot:   slotSPrivateNoticeMsg(std::string,std::string,std::string)
    //   slot:   doNimDisconnected()
    //   slot:   doConnectLost()
    //   slot:   doNimLoginFailed()
    //   slot:   doCloudSliceTaskSame(std::string)
    //   slot:   doCloudSliceStartDeviceRet(std::string,std::string)
    //   slot:   doCloudSliceCancel(std::string,std::string)
    //   slot:   doDeviceSliceCancel()
    //   slot:   doStartCheckMd5()
    //   slot:   doEndCheckMd5()
    //   slot:   doStateControl(std::string)
    //   slot:   doLightControl(std::string)
    //   slot:   doReName(std::string)
    //   slot:   doCalibration(std::string,std::string)
    //   slot:   doPowerOff(std::string,int)
    //   slot:   doCircleFanControl(std::string,std::string)
    //   slot:   doTemperatureControl(int,int,int,int)
    //   slot:   doNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)
    //   slot:   doPrintAction(std::string,std::string)
    //   slot:   doPrintSetControl(float,int,int,int)
    //   slot:   doCameraControl(std::string)
    //   slot:   doDownloadUserSuccess()
    //   slot:   doDownloadUserFail()
    //   slot:   doChangeUserInfo(std::string,std::string)
    //   slot:   doLocalFileUpdate()
    //   slot:   threadLocalFileUpdate()
    //   slot:   setLocalFileUpdateStatus(bool)
    //   slot:   slotExistOutFinished()
    //   slot:   slotCheckExistFromServer()
    //   slot:   slotCheckLocalPrintId()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026e190: AppClient::metaObject() const
    // slot[ 1] @ 0x0026fe70: AppClient::qt_metacast(char const*)
    // slot[ 2] @ 0x0026fe9c: AppClient::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001b5ff4: AppClient::~AppClient()
    // slot[ 4] @ 0x001b66a4: AppClient::~AppClient()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x001b0968 (30 B) _ZN9AppClient19appFastUpdateStatusEv.part.36
    //   AppClient::appFastUpdateStatus() [clone .part.36];
    // 0x001b0c5c (76 B) _ZN9AppClient10getBaseUrlEv
    //   AppClient::getBaseUrl();
    // 0x001b0ca8 (36 B) _ZN9AppClient10setBaseUrlERKSs
    //   AppClient::setBaseUrl(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001b0ccc (1084 B) _ZN9AppClient8initDataEv
    //   AppClient::initData();
    // 0x001b1108 (6 B) _ZN9AppClient16getAppConnectionEv
    //   AppClient::getAppConnection();
    // 0x001b1110 (30 B) _ZN9AppClient23resetGetUserInfoRunningEv
    //   AppClient::resetGetUserInfoRunning();
    // 0x001b1130 (4 B) _ZN9AppClient21emitGetUserInfoResultEi
    //   AppClient::emitGetUserInfoResult(int);
    // 0x001b1134 (4 B) _ZN9AppClient20emitDownloadUserFailEv
    //   AppClient::emitDownloadUserFail();
    // 0x001b1138 (4 B) _ZN9AppClient23emitDownloadUserSuccessEv
    //   AppClient::emitDownloadUserSuccess();
    // 0x001b113c (40 B) _ZN9AppClient7initStrEv
    //   AppClient::initStr();
    // 0x001b1164 (30 B) _ZN9AppClient23setPostStatusThreadExitEb
    //   AppClient::setPostStatusThreadExit(bool);
    // 0x001b1184 (28 B) _ZN9AppClient23getPostStatusThreadExitEv
    //   AppClient::getPostStatusThreadExit();
    // 0x001b11a0 (12 B) _ZN9AppClient19appFastUpdateStatusEv
    //   AppClient::appFastUpdateStatus();
    // 0x001b11ac (28 B) _ZN9AppClient12getQuickPostEv
    //   AppClient::getQuickPost();
    // 0x001b11c8 (30 B) _ZN9AppClient12setQuickPostEb
    //   AppClient::setQuickPost(bool);
    // 0x001b11e8 (54 B) _ZN9AppClient8closeNimEv
    //   AppClient::closeNim();
    // 0x001b1220 (66 B) _ZN9AppClient16doNimLoginFailedEv
    //   AppClient::doNimLoginFailed();
    // 0x001b1264 (120 B) _ZN9AppClient19slotSystemNoticeMsgESsSs
    //   AppClient::slotSystemNoticeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001b12dc (4 B) _ZN9AppClient18doExistOutFinishedEv
    //   AppClient::doExistOutFinished();
    // 0x001b12e0 (364 B) _ZN9AppClient13getAppRegInfoER10AppRegInfo
    //   AppClient::getAppRegInfo(AppRegInfo&);
    // 0x001b144c (656 B) _ZN9AppClient16getAppPostStatusER13AppPostStatus
    //   AppClient::getAppPostStatus(AppPostStatus&);
    // 0x001b16dc (656 B) _ZN9AppClient16setAppPostStatusER13AppPostStatus
    //   AppClient::setAppPostStatus(AppPostStatus&);
    // 0x001b196c (18 B) _ZN9AppClient10clearJobIdEv
    //   AppClient::clearJobId();
    // 0x001b1980 (26 B) _ZN9AppClient12ackCmdResultERKSsS1_S1_S1_S1_
    //   AppClient::ackCmdResult(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001b199c (56 B) _ZN9AppClient12timeToStringEl
    //   AppClient::timeToString(long);
    // 0x001b19d4 (6 B) _ZN9AppClient24setLocalFileUpdateStatusEb
    //   AppClient::setLocalFileUpdateStatus(bool);
    // 0x001b19dc (30 B) _ZN9AppClient26setCurrentDownloadProgressEi
    //   AppClient::setCurrentDownloadProgress(int);
    // 0x001b19fc (32 B) _ZN9AppClient26getCurrentDownloadProgressERi
    //   AppClient::getCurrentDownloadProgress(int&);
    // 0x001b1a1c (4 B) _ZN9AppClient13startCheckMd5Ev
    //   AppClient::startCheckMd5();
    // 0x001b1a20 (4 B) _ZN9AppClient11endCheckMd5Ev
    //   AppClient::endCheckMd5();
    // 0x001b1a24 (188 B) _ZN9AppClient15doStartCheckMd5Ev
    //   AppClient::doStartCheckMd5();
    // 0x001b1ae0 (24 B) _ZN9AppClient13doEndCheckMd5Ev
    //   AppClient::doEndCheckMd5();
    // 0x001b1af8 (4 B) _ZN9AppClient30emitCloudDownloadProgressCloseEv
    //   AppClient::emitCloudDownloadProgressClose();
    // 0x001b1afc (4 B) _ZN9AppClient30emitCloudDownloadProgressValueEi
    //   AppClient::emitCloudDownloadProgressValue(int);
    // 0x001b1b00 (138 B) _ZN9AppClient29emitCloudDownloadProgressShowE7QStringS0_
    //   AppClient::emitCloudDownloadProgressShow(QString, QString);
    // 0x001b1b8c (102 B) _ZN9AppClient32emitCloudDownloadErrorDialogShowE7QStringS0_
    //   AppClient::emitCloudDownloadErrorDialogShow(QString, QString);
    // 0x001b1bf4 (188 B) _ZN9AppClient15setPrintingInfoER15AppPrintingInfo
    //   AppClient::setPrintingInfo(AppPrintingInfo&);
    // 0x001b1cb0 (124 B) _ZN9AppClient12getIpAddressEv
    //   AppClient::getIpAddress();
    // 0x001b1d2c (142 B) _ZN9AppClient16getStreamAddressEv
    //   AppClient::getStreamAddress();
    // 0x001b1dbc (142 B) _ZN9AppClient19getHlsStreamAddressEv
    //   AppClient::getHlsStreamAddress();
    // 0x001b1e4c (184 B) _ZN9AppClient14getLightStatusEv
    //   AppClient::getLightStatus();
    // 0x001b1f04 (100 B) _ZN9AppClient17getInternalStatusEv
    //   AppClient::getInternalStatus();
    // 0x001b1f68 (100 B) _ZN9AppClient17getExternalStatusEv
    //   AppClient::getExternalStatus();
    // 0x001b1fcc (26 B) _ZN9AppClient21getCumulativeFilamentEv
    //   AppClient::getCumulativeFilament();
    // 0x001b1fe8 (360 B) _ZN9AppClient15getStatusStringEv
    //   AppClient::getStatusString();
    // 0x001b2150 (380 B) _ZN9AppClient15setLocalPrintIdE7QStringS0_
    //   AppClient::setLocalPrintId(QString, QString);
    // 0x001b22cc (36 B) _ZN9AppClient8setJobIDESs
    //   AppClient::setJobID(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001b22f0 (76 B) _ZN9AppClient8getJobIdEv
    //   AppClient::getJobId();
    // 0x001b233c (948 B) _ZN9AppClient15getPrintingInfoER15AppPrintingInfo
    //   AppClient::getPrintingInfo(AppPrintingInfo&);
    // 0x001b26f0 (204 B) _ZN9AppClient14clearPrintThumEv
    //   AppClient::clearPrintThum();
    // 0x001b27bc (36 B) _ZN9AppClient14setSliceTaskIdESs
    //   AppClient::setSliceTaskId(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001b27e0 (76 B) _ZN9AppClient14getSliceTaskIdEv
    //   AppClient::getSliceTaskId();
    // 0x001b282c (232 B) _ZN9AppClient15getPrintThumUrlEv
    //   AppClient::getPrintThumUrl();
    // 0x001b2914 (296 B) _ZN9AppClient15setRecoveryThumE7QString
    //   AppClient::setRecoveryThum(QString);
    // 0x001b2a3c (66 B) _ZN9AppClient17getDelayVideoInfoER17AppDelayVideoInfo
    //   AppClient::getDelayVideoInfo(AppDelayVideoInfo&);
    // 0x001b2a80 (12 B) _ZN9AppClient18testMqttConfigInfoEv
    //   AppClient::testMqttConfigInfo();
    // 0x001b2a8c (242 B) _ZN9AppClient13deleteLogFileE7QString
    //   AppClient::deleteLogFile(QString);
    // 0x001b2b80 (316 B) _ZN9AppClient16getIndepMatlInfoEv
    //   AppClient::getIndepMatlInfo();
    // 0x001b2cbc (1430 B) _ZN9AppClient14getGcodeDetailE13GcodeFileInfo
    //   AppClient::getGcodeDetail(GcodeFileInfo);
    // 0x001b3254 (2460 B) _ZN9AppClient21checkNeedUploadStatusESs
    //   AppClient::checkNeedUploadStatus(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001b3bf0 (184 B) _ZN9AppClient17getExcludeObjectsEv
    //   AppClient::getExcludeObjects();
    // 0x001b3ca8 (548 B) _ZN9AppClient14reportJobUnzipERKSsS1_
    //   AppClient::reportJobUnzip(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001b3ecc (640 B) _ZN9AppClient17reportJobDownloadERKSsS1_iS1_
    //   AppClient::reportJobDownload(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001b424c (4694 B) _ZN9AppClient17printerInfoTojsonERK13AppPostStatusRSs
    //   AppClient::printerInfoTojson(AppPostStatus const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x001b54a4 (2894 B) _ZN9AppClientC2ERK10AppRegInfoRKSsi
    //   AppClient::AppClient(AppRegInfo const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int);
    // 0x001b54a4 (2894 B) _ZN9AppClientC1ERK10AppRegInfoRKSsi
    //   AppClient::AppClient(AppRegInfo const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int);
    // 0x001b5ff4 (1710 B) _ZN9AppClientD1Ev
    //   AppClient::~AppClient();
    // 0x001b5ff4 (1710 B) _ZN9AppClientD2Ev
    //   AppClient::~AppClient();
    // 0x001b66a4 (18 B) _ZN9AppClientD0Ev
    //   AppClient::~AppClient();
    // 0x001b66b8 (236 B) _ZN9AppClient18slotAccountClearedEv
    //   AppClient::slotAccountCleared();
    // 0x001b67a4 (220 B) _ZN9AppClient15registerTimeOutEv
    //   AppClient::registerTimeOut();
    // 0x001b6880 (356 B) _ZN9AppClient11existThreadEv
    //   AppClient::existThread();
    // 0x001b69e4 (800 B) _ZN9AppClient22checkNetworkConnectionEv
    //   AppClient::checkNetworkConnection();
    // 0x001b6d04 (392 B) _ZN9AppClient16asyncGetUserInfoEv
    //   AppClient::asyncGetUserInfo();
    // 0x001b6e8c (228 B) _ZN9AppClient19emitRegisterSuccessEv
    //   AppClient::emitRegisterSuccess();
    // 0x001b6f70 (388 B) _ZN9AppClient17uploadOssFileListEv
    //   AppClient::uploadOssFileList();
    // 0x001b70f4 (380 B) _ZN9AppClient18setMqttConnectInfoE10AppRegInfo
    //   AppClient::setMqttConnectInfo(AppRegInfo);
    // 0x001b7270 (708 B) _ZN9AppClient12doRegSuccessEv
    //   AppClient::doRegSuccess();
    // 0x001b7534 (368 B) _ZN9AppClient11getUserNameEv
    //   AppClient::getUserName();
    // 0x001b76a4 (772 B) _ZN9AppClient15getUserThumNameEv
    //   AppClient::getUserThumName();
    // 0x001b79a8 (908 B) _ZN9AppClient16downloadUserInfoEv
    //   AppClient::downloadUserInfo();
    // 0x001b81ec (216 B) _ZN9AppClient21doDownloadUserSuccessEv
    //   AppClient::doDownloadUserSuccess();
    // 0x001b82c4 (208 B) _ZN9AppClient18doDownloadUserFailEv
    //   AppClient::doDownloadUserFail();
    // 0x001b8394 (352 B) _ZN9AppClient15startPostStatusEv
    //   AppClient::startPostStatus();
    // 0x001b84f4 (676 B) _ZN9AppClient14doNimConnectedEv
    //   AppClient::doNimConnected();
    // 0x001b8798 (1728 B) _ZN9AppClient20reportPrintJobReturnERKSsS1_S1_
    //   AppClient::reportPrintJobReturn(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001b8e58 (180 B) _ZN9AppClient10appNimStopEv
    //   AppClient::appNimStop();
    // 0x001b8f0c (212 B) _ZN9AppClient15nimStopFromMainEb
    //   AppClient::nimStopFromMain(bool);
    // 0x001b8fe0 (176 B) _ZN9AppClient18doRemoveFromServerEv
    //   AppClient::doRemoveFromServer();
    // 0x001b9090 (348 B) _ZN9AppClient8existOutEv
    //   AppClient::existOut();
    // 0x001b91ec (1464 B) _ZN9AppClient11appExistOutEv
    //   AppClient::appExistOut();
    // 0x001b97a4 (380 B) _ZN9AppClient10doExistOutEv
    //   AppClient::doExistOut();
    // 0x001b992c (208 B) _ZN9AppClient14doNimLogoutPreEv
    //   AppClient::doNimLogoutPre();
    // 0x001b99fc (232 B) _ZN9AppClient13doNimLogoutedEv
    //   AppClient::doNimLogouted();
    // 0x001b9ae4 (188 B) _ZN9AppClient17doNimDisconnectedEv
    //   AppClient::doNimDisconnected();
    // 0x001b9ba0 (560 B) _ZN9AppClient13doConnectLostEv
    //   AppClient::doConnectLost();
    // 0x001b9dd0 (312 B) _ZN9AppClient21slotSPrivateNoticeMsgESsSsSs
    //   AppClient::slotSPrivateNoticeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001b9f08 (1396 B) _ZN9AppClient20updatePrivateMessageESsSs
    //   AppClient::updatePrivateMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001ba47c (488 B) _ZN9AppClient13setAppRegInfoER10AppRegInfo
    //   AppClient::setAppRegInfo(AppRegInfo&);
    // 0x001ba664 (808 B) _ZN9AppClient16appStartRegisterEv
    //   AppClient::appStartRegister();
    // 0x001ba98c (376 B) _ZN9AppClient23doRegionSwitchReconnectEv
    //   AppClient::doRegionSwitchReconnect();
    // 0x001bab04 (588 B) _ZN9AppClient17slotDomainChangedESs
    //   AppClient::slotDomainChanged(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bad50 (204 B) _ZN9AppClient24slotCheckExistFromServerEv
    //   AppClient::slotCheckExistFromServer();
    // 0x001bae1c (252 B) _ZN9AppClient20slotExistOutFinishedEv
    //   AppClient::slotExistOutFinished();
    // 0x001baf18 (3708 B) _ZN9AppClient18appRegisterPrinterEv
    //   AppClient::appRegisterPrinter();
    // 0x001bbebc (3546 B) _ZN9AppClient11getUserInfoEv
    //   AppClient::getUserInfo();
    // 0x001bcccc (2052 B) _ZN9AppClient16refreshAuthTokenEv
    //   AppClient::refreshAuthToken();
    // 0x001bd4d0 (870 B) _ZN9AppClient18postWithTokenRetryERKSsS1_RSsRi
    //   AppClient::postWithTokenRetry(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, int&);
    // 0x001bd838 (468 B) _ZN9AppClient17changePrinterNameEv
    //   AppClient::changePrinterName();
    // 0x001bda0c (954 B) _ZN9AppClient14doUploadStatusESs
    //   AppClient::doUploadStatus(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bddc8 (460 B) _ZN9AppClient21threadLocalFileUpdateEv
    //   AppClient::threadLocalFileUpdate();
    // 0x001bdf94 (596 B) _ZN9AppClient16doChangeUserInfoESsSs
    //   AppClient::doChangeUserInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001be1e8 (232 B) _ZN9AppClient14startPrintFileE7QStringbb
    //   AppClient::startPrintFile(QString, bool, bool);
    // 0x001be2d0 (2092 B) _ZN9AppClient8doNewjobESsSsSsSsSsbb
    //   AppClient::doNewjob(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool, bool);
    // 0x001bf2f8 (572 B) _ZN9AppClient13doPrintActionESsSs
    //   AppClient::doPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bf534 (352 B) _ZN9AppClient14doStateControlESs
    //   AppClient::doStateControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bf694 (276 B) _ZN9AppClient18doCircleFanControlESsSs
    //   AppClient::doCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bf7a8 (548 B) _ZN9AppClient17doPrintSetControlEfiii
    //   AppClient::doPrintSetControl(float, int, int, int);
    // 0x001bf9cc (544 B) _ZN9AppClient20doTemperatureControlEiiii
    //   AppClient::doTemperatureControl(int, int, int, int);
    // 0x001bfbec (436 B) _ZN9AppClient10doPowerOffESsi
    //   AppClient::doPowerOff(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x001bfda0 (396 B) _ZN9AppClient14doLightControlESs
    //   AppClient::doLightControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001bff2c (276 B) _ZN9AppClient13doCalibrationESsSs
    //   AppClient::doCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c0040 (172 B) _ZN9AppClient8doReNameESs
    //   AppClient::doReName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c00ec (376 B) _ZN9AppClient15doCameraControlESs
    //   AppClient::doCameraControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c0264 (300 B) _ZN9AppClient11getDiskFreeEv
    //   AppClient::getDiskFree();
    // 0x001c0390 (3066 B) _ZN9AppClient18appStartPostStatusEv
    //   AppClient::appStartPostStatus();
    // 0x001c10e4 (228 B) _ZN9AppClient14doNimUpdateMsgEv
    //   AppClient::doNimUpdateMsg();
    // 0x001c11c8 (652 B) _ZN9AppClient21slotCheckLocalPrintIdEv
    //   AppClient::slotCheckLocalPrintId();
    // 0x001c2018 (416 B) _ZN9AppClient28sendCloudSliceStartDeviceRetESsSs
    //   AppClient::sendCloudSliceStartDeviceRet(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c21b8 (826 B) _ZN9AppClient17setDelayVideoInfoEv
    //   AppClient::setDelayVideoInfo();
    // 0x001c24f4 (356 B) _ZN9AppClient16uploadDelayVideoE7QString
    //   AppClient::uploadDelayVideo(QString);
    // 0x001c3ca4 (2396 B) _ZN9AppClient7ossInfoEv
    //   AppClient::ossInfo();
    // 0x001c4600 (332 B) _ZN9AppClient22createUploadLogPthreadEv
    //   AppClient::createUploadLogPthread();
    // 0x001c474c (16736 B) _ZN9AppClient13parseResponseESsSs
    //   AppClient::parseResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c88ac (242 B) _ZN9AppClient11slotMqttMsgESs
    //   AppClient::slotMqttMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c89a0 (242 B) _ZN9AppClient14slotHttpCmdMsgESs
    //   AppClient::slotHttpCmdMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c8a94 (1872 B) _ZN9AppClient18getGcodeListDetailE13GcodeFileInfoSsSs
    //   AppClient::getGcodeListDetail(GcodeFileInfo, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c91e4 (1070 B) _ZN9AppClient20doCloudSliceTaskSameESs
    //   AppClient::doCloudSliceTaskSame(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c9614 (1118 B) _ZN9AppClient26doCloudSliceStartDeviceRetESsSs
    //   AppClient::doCloudSliceStartDeviceRet(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c9a74 (1118 B) _ZN9AppClient18doCloudSliceCancelESsSs
    //   AppClient::doCloudSliceCancel(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001c9ed4 (828 B) _ZN9AppClient19doDeviceSliceCancelEv
    //   AppClient::doDeviceSliceCancel();
    // 0x001ca210 (9580 B) _ZN9AppClient14fileUploadListEi
    //   AppClient::fileUploadList(int);
    // 0x001cc884 (3370 B) _ZN9AppClient17doLocalFileUpdateEv
    //   AppClient::doLocalFileUpdate();
    // 0x001cd5c8 (492 B) _ZN9AppClient10getFileMd5E7QString
    //   AppClient::getFileMd5(QString);
    // 0x001cd7b4 (8228 B) _ZN9AppClient20ossSendLocalFileListEi
    //   AppClient::ossSendLocalFileList(int);
    // 0x001cf7d8 (2064 B) _ZN9AppClient22ossRemoveLocalFileListEv
    //   AppClient::ossRemoveLocalFileList();
    // 0x001cffe8 (472 B) _ZN9AppClient13logFileUploadE7QString
    //   AppClient::logFileUpload(QString);
    // 0x0026e190 (20 B) _ZNK9AppClient10metaObjectEv
    //   AppClient::metaObject() const;
    // 0x0026e1a4 (30 B) _ZN9AppClient15sig_printActionESs
    //   AppClient::sig_printAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e1c4 (30 B) _ZN9AppClient19sig_printStateClearESs
    //   AppClient::sig_printStateClear(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e1e4 (16 B) _ZN9AppClient14sig_regSuccessEv
    //   AppClient::sig_regSuccess();
    // 0x0026e1f4 (34 B) _ZN9AppClient14emitRetryTimesEi
    //   AppClient::emitRetryTimes(int);
    // 0x0026e218 (16 B) _ZN9AppClient17emitStartCheckMd5Ev
    //   AppClient::emitStartCheckMd5();
    // 0x0026e228 (16 B) _ZN9AppClient15emitEndCheckMd5Ev
    //   AppClient::emitEndCheckMd5();
    // 0x0026e238 (30 B) _ZN9AppClient16emitStateControlESs
    //   AppClient::emitStateControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e258 (16 B) _ZN9AppClient20emitRemoveFromServerEv
    //   AppClient::emitRemoveFromServer();
    // 0x0026e268 (32 B) _ZN9AppClient18emitChangeUserInfoESsSs
    //   AppClient::emitChangeUserInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e288 (30 B) _ZN9AppClient17emitCameraControlESs
    //   AppClient::emitCameraControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e2a8 (30 B) _ZN9AppClient16emitLightControlESs
    //   AppClient::emitLightControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e2c8 (30 B) _ZN9AppClient10emitReNameESs
    //   AppClient::emitReName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e2e8 (32 B) _ZN9AppClient15emitCalibrationESsSs
    //   AppClient::emitCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e308 (36 B) _ZN9AppClient12emitPowerOffESsi
    //   AppClient::emitPowerOff(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x0026e32c (32 B) _ZN9AppClient20emitCircleFanControlESsSs
    //   AppClient::emitCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e34c (54 B) _ZN9AppClient22emitTemperatureControlEiiii
    //   AppClient::emitTemperatureControl(int, int, int, int);
    // 0x0026e384 (50 B) _ZN9AppClient10emitNewjobESsSsSsSsSsbb
    //   AppClient::emitNewjob(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool, bool);
    // 0x0026e3b8 (32 B) _ZN9AppClient15emitPrintActionESsSs
    //   AppClient::emitPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e3d8 (54 B) _ZN9AppClient19emitPrintSetControlEfiii
    //   AppClient::emitPrintSetControl(float, int, int, int);
    // 0x0026e410 (16 B) _ZN9AppClient19emitLocalFileUpdateEv
    //   AppClient::emitLocalFileUpdate();
    // 0x0026e420 (16 B) _ZN9AppClient16emitUpdateDetailEv
    //   AppClient::emitUpdateDetail();
    // 0x0026e430 (16 B) _ZN9AppClient30sig_cloudDownloadProgressCloseEv
    //   AppClient::sig_cloudDownloadProgressClose();
    // 0x0026e440 (34 B) _ZN9AppClient30sig_cloudDownloadProgressValueEi
    //   AppClient::sig_cloudDownloadProgressValue(int);
    // 0x0026e464 (42 B) _ZN9AppClient29sig_cloudDownloadProgressShowE7QStringS0_b
    //   AppClient::sig_cloudDownloadProgressShow(QString, QString, bool);
    // 0x0026e490 (36 B) _ZN9AppClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
    //   AppClient::sig_cloudDownloadErrorDialogShow(Icon_Type, QString);
    // 0x0026e4b4 (54 B) _ZN9AppClient19sig_cloudstartprintE7QStringbbb
    //   AppClient::sig_cloudstartprint(QString, bool, bool, bool);
    // 0x0026e4ec (16 B) _ZN9AppClient23sig_DownloadUserSuccessEv
    //   AppClient::sig_DownloadUserSuccess();
    // 0x0026e4fc (16 B) _ZN9AppClient20sig_DownloadUserFailEv
    //   AppClient::sig_DownloadUserFail();
    // 0x0026e50c (34 B) _ZN9AppClient20sigGetUserInfoResultEi
    //   AppClient::sigGetUserInfoResult(int);
    // 0x0026e530 (16 B) _ZN9AppClient21tellMainFlashUserNameEv
    //   AppClient::tellMainFlashUserName();
    // 0x0026e540 (16 B) _ZN9AppClient21tellMainFlashUserThumEv
    //   AppClient::tellMainFlashUserThum();
    // 0x0026e550 (16 B) _ZN9AppClient21tellMainClearUserThumEv
    //   AppClient::tellMainClearUserThum();
    // 0x0026e560 (16 B) _ZN9AppClient16tellMainExistOutEv
    //   AppClient::tellMainExistOut();
    // 0x0026e570 (16 B) _ZN9AppClient24tellMainFlashMachineInfoEv
    //   AppClient::tellMainFlashMachineInfo();
    // 0x0026e580 (16 B) _ZN9AppClient20tellExistOutFinishedEv
    //   AppClient::tellExistOutFinished();
    // 0x0026e590 (16 B) _ZN9AppClient18tellMainDisconnectEv
    //   AppClient::tellMainDisconnect();
    // 0x0026e5a0 (16 B) _ZN9AppClient24tellMainDisconnectFailedEv
    //   AppClient::tellMainDisconnectFailed();
    // 0x0026e5b0 (16 B) _ZN9AppClient15tellMainConnectEv
    //   AppClient::tellMainConnect();
    // 0x0026e5c0 (16 B) _ZN9AppClient22tellMainNimLoginFailedEv
    //   AppClient::tellMainNimLoginFailed();
    // 0x0026e5d0 (16 B) _ZN9AppClient18tellMainRegTimeOutEv
    //   AppClient::tellMainRegTimeOut();
    // 0x0026e5e0 (32 B) _ZN9AppClient15systemNoticeMsgE7QStringS0_
    //   AppClient::systemNoticeMsg(QString, QString);
    // 0x0026e600 (34 B) _ZN9AppClient16privateNoticeMsgE7QStringS0_S0_
    //   AppClient::privateNoticeMsg(QString, QString, QString);
    // 0x0026e624 (16 B) _ZN9AppClient14sigConnectLostEv
    //   AppClient::sigConnectLost();
    // 0x0026e634 (36 B) _ZN9AppClient24emitCloudSliceQueueStartESsi
    //   AppClient::emitCloudSliceQueueStart(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x0026e658 (30 B) _ZN9AppClient19emitCloudSliceStartESs
    //   AppClient::emitCloudSliceStart(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e678 (34 B) _ZN9AppClient25emitCloudSliceQueueUpdateEi
    //   AppClient::emitCloudSliceQueueUpdate(int);
    // 0x0026e69c (34 B) _ZN9AppClient28emitCloudSliceProgressUpdateEi
    //   AppClient::emitCloudSliceProgressUpdate(int);
    // 0x0026e6c0 (16 B) _ZN9AppClient25emitCloudSliceCancelQueueEv
    //   AppClient::emitCloudSliceCancelQueue();
    // 0x0026e6d0 (30 B) _ZN9AppClient25emitCloudSliceCancelSliceESs
    //   AppClient::emitCloudSliceCancelSlice(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e6f0 (16 B) _ZN9AppClient17emitCloudSliceEndEv
    //   AppClient::emitCloudSliceEnd();
    // 0x0026e700 (16 B) _ZN9AppClient23emitCloudSliceCompletedEv
    //   AppClient::emitCloudSliceCompleted();
    // 0x0026e710 (30 B) _ZN9AppClient22emitCloudSliceTaskSameESs
    //   AppClient::emitCloudSliceTaskSame(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e730 (32 B) _ZN9AppClient28emitCloudSliceStartDeviceRetESsSs
    //   AppClient::emitCloudSliceStartDeviceRet(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026e750 (5886 B) _ZN9AppClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   AppClient::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026fe50 (30 B) _ZN9AppClient21sig_excludeObjectsCmdESs
    //   AppClient::sig_excludeObjectsCmd(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026fe70 (44 B) _ZN9AppClient11qt_metacastEPKc
    //   AppClient::qt_metacast(char const*);
    // 0x0026fe9c (48 B) _ZN9AppClient11qt_metacallEN11QMetaObject4CallEiPPv
    //   AppClient::qt_metacall(QMetaObject::Call, int, void**);
    // Members (canonical app_client.cpp AppClient, same offsets in
    // ff_batch8_ui_dialogs.cpp/ff_batch11_serial_app.cpp; QObject
    // head 8B): m_isCnt +0x08 bool, m_delayVideoInfo +0x204 (0x14),
    // m_nimBind +0x268 / m_nimOnline +0x269 bool, m_nimManager
    // +0x270, m_mqttManager +0x298, m_httpCmdManager +0x29c,
    // m_strUploadStatus +0x2c8 / m_str2cc +0x2cc std::string,
    // m_downloadProgress +0x2d4 int, m_quickPost +0x2dc bool,
    // m_baseUrl +0x2e0 std::string, m_baseUrlMutex +0x2e4 (0x18),
    // m_domainMgr +0x2fc, m_regMutex +0x304 (0x18),
    // m_quickPostMutex +0x334, m_downloadMutex +0x380,
    // m_jobMutex +0x3b0, m_jobId +0x3c8, m_sliceTaskId +0x3d0,
    // m_retryTimes +0x400 int, m_postStatusThreadExit +0x404 bool,
    // m_postStatusMutex +0x408, m_connected +0x440 /
    // m_getUserInfoRunning +0x441 bool (tail, sizeof 0x442+pad).
    // Full typed layout: app_client.cpp (non-polymorphic carve);
    // this header's QObject-derived spelling keeps _ZTI/_ZTV
    // mangling (super _ZTI7QObject, SMO @0x3e3770).
    // Typed members (ARM32, QObject head 8B; app_client.cpp):
    //   bool m_isCnt;                     // +0x08
    //   AppDelayVideoInfo m_delayVideoInfo; // +0x204 (0x14)
    //   bool m_nimBind;                   // +0x268
    //   bool m_nimOnline;                 // +0x269
    //   NimManager *m_nimManager;         // +0x270
    //   MqttManager *m_mqttManager;       // +0x298
    //   HttpCmdManager *m_httpCmdManager; // +0x29c
    //   std::string m_strUploadStatus;    // +0x2c8
    //   std::string m_str2cc;             // +0x2cc
    //   int m_downloadProgress;           // +0x2d4
    //   bool m_quickPost;                 // +0x2dc
    //   std::string m_baseUrl;            // +0x2e0
    //   pthread_mutex_t m_baseUrlMutex;   // +0x2e4 (0x18)
    //   GlobalDomainManager *m_domainMgr; // +0x2fc
    //   pthread_mutex_t m_regMutex;       // +0x304 (0x18)
    //   pthread_mutex_t m_quickPostMutex; // +0x334 (0x18)
    //   pthread_mutex_t m_downloadMutex;  // +0x380 (0x18)
    //   ffsdk::Mutex m_jobMutex;          // +0x3b0 (0x18)
    //   std::string m_jobId;              // +0x3c8
    //   std::string m_sliceTaskId;        // +0x3d0
    //   int m_retryTimes;                 // +0x400
    //   bool m_postStatusThreadExit;      // +0x404
    //   ffsdk::Mutex m_postStatusMutex;   // +0x408 (0x18)
    //   bool m_connected;                 // +0x440
    //   bool m_getUserInfoRunning;        // +0x441
    // Typed layout (ARM32, QObject head 8B; canonical
    // app_client.cpp carve, same offsets; pads are the unnamed
    // reserved storage between evidenced members):
    //   uint8_t reserved_08[0x204-0x08];   // +0x08 bool m_isCnt folded
    //     (m_isCnt is first slot; kept in pad comment above)
    //   AppDelayVideoInfo m_delayVideoInfo; // +0x204 (0x14 -> 0x218)
    //   uint8_t reserved_218[0x268-0x218];
    //   bool m_nimBind;                   // +0x268
    //   bool m_nimOnline;                 // +0x269
    //   uint8_t reserved_26a[0x270-0x26a];
    //   NimManager *m_nimManager;         // +0x270
    //   uint8_t reserved_274[0x24];
    //   MqttManager *m_mqttManager;       // +0x298
    //   HttpCmdManager *m_httpCmdManager; // +0x29c
    //   uint8_t reserved_2a0[0x28];
    //   std::string m_strUploadStatus;    // +0x2c8
    //   std::string m_str2cc;             // +0x2cc
    //   uint8_t reserved_2d0[0x04];
    //   int m_downloadProgress;           // +0x2d4
    //   uint8_t reserved_2d8[0x04];
    //   bool m_quickPost;                 // +0x2dc
    //   uint8_t reserved_2dd[0x03];
    //   std::string m_baseUrl;            // +0x2e0
    //   pthread_mutex_t m_baseUrlMutex;   // +0x2e4 (0x18 -> 0x2fc)
    //   GlobalDomainManager *m_domainMgr; // +0x2fc
    //   uint8_t reserved_300[0x04];
    //   pthread_mutex_t m_regMutex;       // +0x304 (0x18 -> 0x31c)
    //   uint8_t reserved_31c[0x18];
    //   pthread_mutex_t m_quickPostMutex; // +0x334 (0x18 -> 0x34c)
    //   uint8_t reserved_34c[0x34];
    //   pthread_mutex_t m_downloadMutex;  // +0x380 (0x18 -> 0x398)
    //   uint8_t reserved_398[0x18];
    //   ffsdk::Mutex m_jobMutex;          // +0x3b0 (0x18 -> 0x3c8)
    //   std::string m_jobId;              // +0x3c8
    //   uint8_t reserved_3cc[0x04];
    //   std::string m_sliceTaskId;        // +0x3d0
    //   uint8_t reserved_3d4[0x400-0x3d4];
    //   int m_retryTimes;                 // +0x400
    //   bool m_postStatusThreadExit;      // +0x404
    //   uint8_t reserved_405[0x03];
    //   ffsdk::Mutex m_postStatusMutex;   // +0x408 (0x18 -> 0x420)
    //   uint8_t reserved_420[0x20];
    //   bool m_connected;                 // +0x440
    //   bool m_getUserInfoRunning;        // +0x441 (sizeof 0x442+pad)
    // NOTE: m_isCnt (+0x08) is spelled as a typed member below;
    // pads start after it. Decl-only (no includer in src/).
    bool m_isCnt;                       // +0x08
    uint8_t reserved_09_[0x204 - 0x09]; // +0x09..+0x203
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (0x14 -> 0x218)
    uint8_t reserved_218_[0x268 - 0x218]; // +0x218..+0x267
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    uint8_t reserved_26a_[0x270 - 0x26a]; // +0x26a..+0x26f
    NimManager *m_nimManager;           // +0x270
    uint8_t reserved_274_[0x24];        // +0x274..+0x297
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    uint8_t reserved_2a0_[0x28];        // +0x2a0..+0x2c7
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_str2cc;               // +0x2cc
    uint8_t reserved_2d0_[0x04];        // +0x2d0..+0x2d3
    int m_downloadProgress;             // +0x2d4
    uint8_t reserved_2d8_[0x04];        // +0x2d8..+0x2db
    bool m_quickPost;                   // +0x2dc
    uint8_t reserved_2dd_[0x03];        // +0x2dd..+0x2df
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4 (0x18 -> 0x2fc)
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    uint8_t reserved_300_[0x04];        // +0x300..+0x303
    pthread_mutex_t m_regMutex;         // +0x304 (0x18 -> 0x31c)
    uint8_t reserved_31c_[0x18];        // +0x31c..+0x333
    pthread_mutex_t m_quickPostMutex;   // +0x334 (0x18 -> 0x34c)
    uint8_t reserved_34c_[0x34];        // +0x34c..+0x37f
    pthread_mutex_t m_downloadMutex;    // +0x380 (0x18 -> 0x398)
    uint8_t reserved_398_[0x18];        // +0x398..+0x3af
    ffsdk::Mutex m_jobMutex;            // +0x3b0 (0x18 -> 0x3c8)
    std::string m_jobId;                // +0x3c8
    uint8_t reserved_3cc_[0x04];        // +0x3cc..+0x3cf
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t reserved_3d4_[0x400 - 0x3d4]; // +0x3d4..+0x3ff
    int m_retryTimes;                   // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t reserved_405_[0x03];        // +0x405..+0x407
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (0x18 -> 0x420)
    uint8_t reserved_420_[0x20];        // +0x420..+0x43f
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441
    // Declared signals (moc emitters .symtab @0x26e1a4..0x26fe50,
    // decl-only here; types per staticMetaObject above):
    void sig_printAction(std::string _t1);
    void sig_printStateClear(std::string _t1);
    void sig_regSuccess();
    void emitRetryTimes(int _t1);
    void emitStartCheckMd5();
    void emitEndCheckMd5();
    void emitStateControl(std::string _t1);
    void emitRemoveFromServer();
    void emitChangeUserInfo(std::string _t1, std::string _t2);
    void emitCameraControl(std::string _t1);
    void emitLightControl(std::string _t1);
    void emitReName(std::string _t1);
    void emitCalibration(std::string _t1, std::string _t2);
    void emitPowerOff(std::string _t1, int _t2);
    void emitCircleFanControl(std::string _t1, std::string _t2);
    void emitTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void emitNewjob(std::string _t1, std::string _t2, std::string _t3, std::string _t4, std::string _t5, bool _t6, bool _t7);
    void emitPrintAction(std::string _t1, std::string _t2);
    void emitPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void emitLocalFileUpdate();
    void emitUpdateDetail();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressValue(int _t1);
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_DownloadUserSuccess();
    void sig_DownloadUserFail();
    void sigGetUserInfoResult(int _t1);
    void tellMainFlashUserName();
    void tellMainFlashUserThum();
    void tellMainClearUserThum();
    void tellMainExistOut();
    void tellMainFlashMachineInfo();
    void tellExistOutFinished();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellMainConnect();
    void tellMainNimLoginFailed();
    void tellMainRegTimeOut();
    void systemNoticeMsg(QString _t1, QString _t2);
    void privateNoticeMsg(QString _t1, QString _t2, QString _t3);
    void sigConnectLost();
    void emitCloudSliceQueueStart(std::string _t1, int _t2);
    void emitCloudSliceStart(std::string _t1);
    void emitCloudSliceQueueUpdate(int _t1);
    void emitCloudSliceProgressUpdate(int _t1);
    void emitCloudSliceCancelQueue();
    void emitCloudSliceCancelSlice(std::string _t1);
    void emitCloudSliceEnd();
    void emitCloudSliceCompleted();
    void emitCloudSliceTaskSame(std::string _t1);
    void emitCloudSliceStartDeviceRet(std::string _t1, std::string _t2);
    void sig_excludeObjectsCmd(std::string _t1);
    // Declared slots (staticMetaObject + .symtab, decl-only here):
    void doRemoveFromServer();
    void doRegSuccess();
    void parseResponse(std::string _t1, std::string _t2);
    void slotDomainChanged(std::string _t1);
    void slotAccountCleared();
    void slotMqttMsg(std::string _t1);
    void slotHttpCmdMsg(std::string _t1);
    void doNimConnected();
    void doNimLogoutPre();
    void doNimLogouted();
    void doNimUpdateMsg();
    void slotSystemNoticeMsg(std::string _t1, std::string _t2);
    void slotSPrivateNoticeMsg(std::string _t1, std::string _t2, std::string _t3);
    void doNimDisconnected();
    void doConnectLost();
    void doNimLoginFailed();
    void doCloudSliceTaskSame(std::string _t1);
    void doCloudSliceStartDeviceRet(std::string _t1, std::string _t2);
    void doCloudSliceCancel(std::string _t1, std::string _t2);
    void doDeviceSliceCancel();
    void doStartCheckMd5();
    void doEndCheckMd5();
    void doStateControl(std::string _t1);
    void doLightControl(std::string _t1);
    void doReName(std::string _t1);
    void doCalibration(std::string _t1, std::string _t2);
    void doPowerOff(std::string _t1, int _t2);
    void doCircleFanControl(std::string _t1, std::string _t2);
    void doTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void doNewjob(std::string _t1, std::string _t2, std::string _t3, std::string _t4, std::string _t5, bool _t6, bool _t7);
    void doPrintAction(std::string _t1, std::string _t2);
    void doPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void doCameraControl(std::string _t1);
    void doDownloadUserSuccess();
    void doDownloadUserFail();
    void doChangeUserInfo(std::string _t1, std::string _t2);
    void doLocalFileUpdate();
    void threadLocalFileUpdate();
    void setLocalFileUpdateStatus(bool _t1);
    void slotExistOutFinished();
    void slotCheckExistFromServer();
    void slotCheckLocalPrintId();
};

// ILP32-only pins (LP64 hosts widen pointers/pthread types):
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char AppClient_assert_m_isCnt[(__builtin_offsetof(AppClient, m_isCnt) == 0x08) ? 1 : -1];
typedef char AppClient_assert_m_delayVideoInfo[(__builtin_offsetof(AppClient, m_delayVideoInfo) == 0x204) ? 1 : -1];
typedef char AppClient_assert_m_strUploadStatus[(__builtin_offsetof(AppClient, m_strUploadStatus) == 0x2c8) ? 1 : -1];
typedef char AppClient_assert_m_baseUrl[(__builtin_offsetof(AppClient, m_baseUrl) == 0x2e0) ? 1 : -1];
typedef char AppClient_assert_m_domainMgr[(__builtin_offsetof(AppClient, m_domainMgr) == 0x2fc) ? 1 : -1];
typedef char AppClient_assert_m_jobId[(__builtin_offsetof(AppClient, m_jobId) == 0x3c8) ? 1 : -1];
typedef char AppClient_assert_m_connected[(__builtin_offsetof(AppClient, m_connected) == 0x440) ? 1 : -1];
typedef char AppClient_assert_delay_size[(sizeof(AppDelayVideoInfo) == 0x14) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_APPCLIENT_H
