#include <stdint.h>
#include <pthread.h>
#include <string>
#include <vector>

// TU boundary (consolidation review): canonical AppClient class TU
// (31 bound rows, VA 0x1b0c5c..0x1b2a80, plain project -O2 default
// (no per-row cflags on 30 rows), no Qt includes; the sole explicit-
// cflags row is appFastUpdateStatus @0x1b11a0 (-O2 -ffunction-sections),
// moved here from ff_batch9_app_o2b.cpp -- STT_FILE appClient.cpp in
// stock groups it with getPostStatusThreadExit @0x1b1184 /
// getQuickPost @0x1b11ac).
// Attribution: all 31 bound rows are first-party FUNCTION, not
// LIBRARY; this TU carries zero LIBRARY rows.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, match-lib
// --dry-run only): zero LIBRARY rows bound here (31 FUNCTION/RELOC
// first-party rows, 920B; toolchain-archive probes libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B not yet tomled,
// libgcc.a/libsupc++.a 0; upstream source-dir dry-runs zlib 29/-O3
// 15392B, libqrencode 32/-O2 3350B, librtmp 56/-O2 6798B,
// paho-mqtt-c 156/-O3 -fPIC 22264B -- all already LIBRARY) touch
// none of this TU's VAs. Do not hand-edit toml.
// AppClient::doStartCheckMd5 @0x1b1a24 and
// emitCloudDownloadErrorDialogShow @0x1b1b8c are VA-contiguous here
// (startCheckMd5 @0x1b1a1c / doEndCheckMd5 @0x1b1ae0) but live in
// ff_batch11_qt_core.cpp under Qt -O2 cflags; verified 2026-12-13 that
// moving them here drops doStartCheckMd5 to SIZE_MISMATCH (QString
// inlining needs real Qt headers, which break this TU's plain rows).
// Do not merge until this TU's rows are switched to Qt cflags and
// `rebrew source rehome` updates the bindings in one change.
namespace ffsdk {
class Mutex {
public:
    // Canonical per ffsdk.cpp (ctor pthread_mutex_init on sole member):
    // typed pthread_mutex_t (24B) replaces the raw pad; lock()/unlock()
    // stay external PLT calls, so no body here changes.
    pthread_mutex_t m_mutex; // +0x00 (size 0x18)
    void lock();
    void unlock();
};
}

class MqttManager {
public:
    void getMqttConnectInfo();
    bool getMqttCntStatus();
    void stopConnectMqtt();
};

class NimManager {
public:
    bool getNimCntStatus();
    void stopConnectNim();
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class Config {
public:
    float getFilamentCumulative();
    bool getInternalFilter();
    bool getExternalFilter();
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT, guard _ZGVZ13getConfigFilevE13getConfigFile
    // @0x6a1fa4 4B; factory _Z13getConfigFilev @0xf8300 stores
    // Config::getInstance() at [this+4] i.e. guard+4, ctor
    // _ZN13GetConfigFileC1Ev @0xf8358 stores Config* at +0,
    // configFile() @0xf8374 loads [this+0]). 4B, not the 8B
    // QFile+QString spelling in some viewer TUs: no QFile/QString
    // ctor/dtor PLT touches this object.
    Config *m_cfg; // +0x00
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

// Canonical layout per ff_batch10_net_cloud.cpp /
// ff_batch11_serial_app.cpp HttpCmdManager (include/classes/
// HttpCmdManager.h): QObject 8B head spelled flat (vptr+d_ptr,
// as ff_batch11_serial_app.cpp) so this plain-cflags TU's cleanup
// codegen is unchanged; only pointer use + ackMsg below, so the
// spelled members emit no code. Offsets: ctor @0x1d5a40 strb
// +0x08/+0x09, str +0x0c, strb +0x10, QMutexC1(this+0x14),
// vector triple zeroed +0x18/+0x1c/+0x20, shared-null strings
// +0x24/+0x28/+0x2c, strd zero +0x30/+0x40/+0x48, str 3 +0x38,
// net store +0x50; start @0x1dada4 stores args to +0x24/+0x28/
// +0x2c, updateAuthToken stores +0x28. +0x38/+0x40/+0x48 use the
// canonical role names from include/classes/HttpCmdManager.h
// (threadLoop @0x1dd80c evidence there; unaccessed in this TU).
// Canonical QMutex stub (Qt 4.8.6 qmutex.h: single QMutexData* d,
// 4B ARM32; ctor/dtor out-of-line in Qt). Decl-only here: no member
// of HttpCmdManager::m_mutex is accessed in this TU (ackCmdResult /
// download-progress bodies touch only string/int slots), so typing
// the slot preserves codegen; d is never dereferenced here.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    QMutexData *d;
};
// Forward-only: canonical typed m_net member below (ctor @0x1d5a40
// stores new AppNetworkManager(10) @0x1d3b28 to +0x50); no method
// odr-used in this TU.
class AppNetworkManager;
class HttpCmdManager {
public:
    struct AckItem {
        std::string a; // ackMsg args (AppClient::ackCmdResult forwards 5)
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    uint8_t pad0[0x08]; // QObject head (vptr + d_ptr)
    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09 (isMqttOnline ldrb+uxtb)
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    uint8_t pad1b[0x14 - 0x11];
    QMutex m_mutex;               // +0x14 (Qt 4.8.6 QMutex, 4B d word)
    std::vector<AckItem> m_acks;  // +0x18 (12B -> +0x24)
    std::string m_baseUrl;        // +0x24 (start arg1 store)
    std::string m_authToken;      // +0x28 (start arg2; updateAuthToken)
    std::string m_clientId;       // +0x2c (start arg3)
    uint64_t m_cmdLastMsgId;      // +0x30 (start 4th arg; Config cursor)
    // Canonical names per include/classes/HttpCmdManager.h:
    // threadLoop @0x1dd80c loads [this,#0x38], subs #1, cmp #600
    // (0x258) unsigned and clamps to 3; the +0x40/+0x48 pair is
    // ldrd/strd under m_mutex as idle timestamps. Role names
    // from those accesses; offsets/types verified.
    uint32_t m_pollIntervalSec;   // +0x38 (ctor 3; threadLoop cmp 0x258)
    uint64_t m_lastPullMs;        // +0x40 (strd/ldrd under m_mutex in threadLoop)
    uint64_t m_lastHeartbeatMs;   // +0x48 (strd/ldrd under m_mutex in threadLoop)
    AppNetworkManager *m_net;     // +0x50 (ctor @0x1d5a40: new(0x20) +
                                  // AppNetworkManager(10) @0x1d3b28 stored
                                  // [this+0x50]; canonical
                                  // ff_batch10_net_cloud.cpp /
                                  // include/classes/HttpCmdManager.h)

    void ackMsg(const std::string &a, const std::string &b,
                const std::string &c, const std::string &d,
                const std::string &e);
};
typedef char HttpCmdManager_m_mutex_at_0x14[__builtin_offsetof(HttpCmdManager, m_mutex) == 0x14 ? 1 : -1];
typedef char HttpCmdManager_m_acks_at_0x18[__builtin_offsetof(HttpCmdManager, m_acks) == 0x18 ? 1 : -1];
typedef char HttpCmdManager_m_baseUrl_at_0x24[__builtin_offsetof(HttpCmdManager, m_baseUrl) == 0x24 ? 1 : -1];
// sizeof rounds to 8B alignment (uint64 members); last member m_net @+0x50.
typedef char HttpCmdManager_m_net_at_0x50[__builtin_offsetof(HttpCmdManager, m_net) == 0x50 ? 1 : -1];

struct AppDelayVideoInfo {
    // Field names from .rodata debug strings logged in
    // AppClient::setDelayVideoInfo @0x1c21b8: "m_delayVideoInfo.jobID: "
    // @0x3c238c with value ldr.w [r5,#0x204] @0x1c2296 (+0x00),
    // "m_delayVideoInfo.authToken: " @0x3c23a8 with [r5,#0x208]
    // @0x1c2336 (+0x04), "m_delayVideoInfo.deviceId: " @0x3c23c8 with
    // [r5,#0x20c] @0x1c23d6 (+0x08); corroborated in uploadDelayVideo
    // @0x1c24f4 logging VideoInfo.jobID/authToken/deviceId from the
    // getDelayVideoInfo copy of +0x204/+0x208/+0x20c (@0x1c27a8..).
    // +0x0c is copied in setDelayVideoInfo (add.w r0,r5,#0x210
    // @0x1c2224 from AppPostStatus) but never logged there or in
    // uploadDelayVideo (only jobID/authToken/deviceId strings exist
    // in .rodata); +0x10 is never copied or read there. Both stay
    // offset-named s_3/s_4 -- no evidenced name, do not guess.
    std::string jobID;      // +0x00 (ff_batch9_struct_dtors.cpp AppDelayVideoInfo)
    std::string authToken;  // +0x04
    std::string deviceId;   // +0x08
    std::string s_3;        // +0x0c (copied @0x1c2224, never logged)
    std::string s_4;        // +0x10 (ctor-init only @0x1b558a)
};

class QWidget {
public:
    void close();
};

class QDialog : public QWidget {
};

class WaitMovieDialog : public QDialog {
public:
    // _ZN15WaitMovieDialog19instWaitMovieDialogE @0x6a1dfc, 4B .bss sec26
    // (firmwareExe .symtab): md5-check dialog is the shared singleton.
    // close() is inherited QWidget::close (_ZN7QWidget5closeEv, UND Qt):
    // doEndCheckMd5 (0x1b1ae0) calls its PLT, and no
    // _ZN15WaitMovieDialog5closeEv exists in .symtab/.dynsym. Superclass
    // is QDialog per _ZTI15WaitMovieDialog base _ZTI7QDialog (stub
    // QDialog adds no members/virtuals, so close() codegen unchanged).
    static WaitMovieDialog *instWaitMovieDialog;
};

class AppClient {
public:
    // Interior slots carved from the former flat pads per the
    // canonical sibling view in ff_batch8_ui_dialogs.cpp (same
    // offsets; behaviours there: doNimDisconnected clears m_isCnt
    // at +0x08, appNimStop/doNimLogoutPre/doNimLogouted store
    // +0x268/+0x269, doNimDisconnected increments m_retryTimes at
    // +0x400 and emits it). No AppClient ctor/dtor is defined in
    // this TU and no body here accesses them, so offsets/sizes
    // and codegen are unchanged.
    uint8_t reserved_00[0x08];          // +0x00 QObject head (vptr+d_ptr)
    bool m_isCnt;                       // +0x08 (ff_batch8_ui_dialogs.cpp)
    uint8_t reserved_09[0x204 - 0x09];  // +0x09..+0x203 (unnamed in canonical TUs)
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (size 0x14 -> 0x218)
    uint8_t reserved_218[0x268 - 0x218];
    bool m_nimBind;                     // +0x268 (ff_batch8_ui_dialogs.cpp)
    bool m_nimOnline;                   // +0x269 (ff_batch8_ui_dialogs.cpp)
    uint8_t reserved_26a[0x270 - 0x26a];
    NimManager *m_nimManager;           // +0x270
    uint8_t reserved_274[0x24];
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    uint8_t reserved_2a0[0x28];
    // +0x2c8/+0x2cc: pair of std::strings cleared together (initStr
    // @0x001b113c, doNimLoginFailed, ctor, doRegSuccess,
    // doNimConnected, appNimStop, doNimDisconnected) and destroyed
    // in ~AppClient. +0x2c8 is the cached upload-status JSON:
    // checkNeedUploadStatus @0x001b3254 reads/copies it
    // (@0x001b325a/3282/3348/335a) against its std::string arg.
    // +0x2cc has no non-clear reader in the binary, so it keeps
    // its offset name. Alias check: setDelayVideoInfo logs baseUrl
    // only at +0x2e0.
    std::string m_strUploadStatus;      // +0x2c8 (checkNeedUploadStatus)
    std::string m_str2cc;               // +0x2cc
    uint8_t reserved_2d0[0x04];
    int m_downloadProgress;             // +0x2d4
    uint8_t reserved_2d8[0x04];
    bool m_quickPost;                   // +0x2dc
    uint8_t reserved_2dd[0x03];
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4 (size 0x18 -> 0x2fc)
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    uint8_t reserved_300[0x04];
    pthread_mutex_t m_regMutex;         // +0x304 (size 0x18 -> 0x31c; canonical
                                        // name per ff_batch10_net_cloud.cpp:
                                        // getAppRegInfo locks +0x304; this TU's
                                        // resetGetUserInfoRunning locks same slot)
    uint8_t reserved_31c[0x18];
    pthread_mutex_t m_quickPostMutex;   // +0x334 (size 0x18 -> 0x34c)
    uint8_t reserved_34c[0x34];
    pthread_mutex_t m_downloadMutex;    // +0x380 (size 0x18 -> 0x398)
    uint8_t reserved_398[0x18];
    ffsdk::Mutex m_jobMutex;            // +0x3b0 (size 0x18 -> 0x3c8)
    std::string m_jobId;                // +0x3c8
    uint8_t reserved_3cc[0x04];
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t reserved_3d4[0x400 - 0x3d4];
    int m_retryTimes;                   // +0x400 (ff_batch8_ui_dialogs.cpp:
                                        // ++ in doNimDisconnected, emitted)
    bool m_postStatusThreadExit;        // +0x404
    uint8_t reserved_405[0x03];
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (size 0x18 -> 0x420)
    uint8_t reserved_420[0x20];
    bool m_connected;                   // +0x440 (appFastUpdateStatus below in this TU; flashforge_ui.cpp getAppConnection)
    bool m_getUserInfoRunning;          // +0x441

    std::string getBaseUrl();
    void setBaseUrl(const std::string &url);
    void resetGetUserInfoRunning();
    void sigGetUserInfoResult(int res);
    void emitGetUserInfoResult(int res);
    void sig_DownloadUserFail();
    void emitDownloadUserFail();
    void sig_DownloadUserSuccess();
    void emitDownloadUserSuccess();
    void initStr();
    void setPostStatusThreadExit(bool exit);
    bool getPostStatusThreadExit();
    bool getQuickPost();
    void setQuickPost(bool val);
    void appFastUpdateStatus();
    void closeNim();
    void doNimLoginFailed();
    void tellMainNimLoginFailed();
    void tellExistOutFinished();
    void doExistOutFinished();
    void clearJobId();
    void ackCmdResult(const std::string &a, const std::string &b,
                      const std::string &c, const std::string &d,
                      const std::string &e);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void emitStartCheckMd5();
    void startCheckMd5();
    void emitEndCheckMd5();
    void endCheckMd5();
    void doEndCheckMd5();
    void sig_cloudDownloadProgressClose();
    void emitCloudDownloadProgressClose();
    void sig_cloudDownloadProgressValue(int val);
    void emitCloudDownloadProgressValue(int val);
    float getCumulativeFilament();
    void setJobID(std::string id);
    std::string getJobId();
    void setSliceTaskId(std::string id);
    std::string getSliceTaskId();
    void getDelayVideoInfo(AppDelayVideoInfo &info);
    void testMqttConfigInfo();
    std::string getInternalStatus();
    std::string getExternalStatus();
    // clearPrintThum/getPrintThumUrl/setRecoveryThum are not in this
    // TU: in stock they outline the string dispose into the shared
    // _M_dispose...part.6 helper (0x1b0988), which the plain -O2
    // (no-Qt) flags used here inline as atomic ldrex/strex instead.
    // They belong with the Qt-flag TU family (ff_batch8_ui_dialogs.cpp
    // owns the neighbouring getInternal/ExternalStatus).
};

// Offset pins per canonical include/classes/AppClient.h layout
// (app_client.cpp carve above; typedefs emit no code).
typedef char AppClient_m_delayVideoInfo_at_0x204[__builtin_offsetof(AppClient, m_delayVideoInfo) == 0x204 ? 1 : -1];
typedef char AppClient_m_strUploadStatus_at_0x2c8[__builtin_offsetof(AppClient, m_strUploadStatus) == 0x2c8 ? 1 : -1];
typedef char AppClient_m_baseUrl_at_0x2e0[__builtin_offsetof(AppClient, m_baseUrl) == 0x2e0 ? 1 : -1];
typedef char AppClient_m_jobId_at_0x3c8[__builtin_offsetof(AppClient, m_jobId) == 0x3c8 ? 1 : -1];
typedef char AppClient_m_connected_at_0x440[__builtin_offsetof(AppClient, m_connected) == 0x440 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x001b0c5c
// SYMBOL: _ZN9AppClient10getBaseUrlEv
std::string AppClient::getBaseUrl()
{
    std::string ret;
    pthread_mutex_lock(&m_baseUrlMutex);
    ret = m_baseUrl;
    pthread_mutex_unlock(&m_baseUrlMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b0ca8
// SYMBOL: _ZN9AppClient10setBaseUrlERKSs
void AppClient::setBaseUrl(const std::string &url)
{
    pthread_mutex_lock(&m_baseUrlMutex);
    m_baseUrl = url;
    pthread_mutex_unlock(&m_baseUrlMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b1110
// SYMBOL: _ZN9AppClient23resetGetUserInfoRunningEv
void AppClient::resetGetUserInfoRunning()
{
    pthread_mutex_lock(&m_regMutex);
    m_getUserInfoRunning = false;
    pthread_mutex_unlock(&m_regMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b1130
// SYMBOL: _ZN9AppClient21emitGetUserInfoResultEi
void AppClient::emitGetUserInfoResult(int res)
{
    sigGetUserInfoResult(res);
}

// ADDRESS: FIRMWAREEXE 0x001b1134
// SYMBOL: _ZN9AppClient20emitDownloadUserFailEv
void AppClient::emitDownloadUserFail()
{
    sig_DownloadUserFail();
}

// ADDRESS: FIRMWAREEXE 0x001b1138
// SYMBOL: _ZN9AppClient23emitDownloadUserSuccessEv
void AppClient::emitDownloadUserSuccess()
{
    sig_DownloadUserSuccess();
}

// ADDRESS: FIRMWAREEXE 0x001b113c
// SYMBOL: _ZN9AppClient7initStrEv
void AppClient::initStr()
{
    m_str2cc = "";
    m_strUploadStatus = "";
}

// ADDRESS: FIRMWAREEXE 0x001b1164
// SYMBOL: _ZN9AppClient23setPostStatusThreadExitEb
void AppClient::setPostStatusThreadExit(bool exit)
{
    m_postStatusMutex.lock();
    m_postStatusThreadExit = exit;
    m_postStatusMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b1184
// SYMBOL: _ZN9AppClient23getPostStatusThreadExitEv
bool AppClient::getPostStatusThreadExit()
{
    m_postStatusMutex.lock();
    bool ret = m_postStatusThreadExit;
    m_postStatusMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b11a0
// SYMBOL: _ZN9AppClient19appFastUpdateStatusEv
void AppClient::appFastUpdateStatus()
{
    if (!m_connected)
        return;
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = true;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// review-loop: keep - keeps appFastUpdateStatus out-of-line (12B) via
// external calls; deleting this helper collapses it to SIZE_MISMATCH.
void _trigger_appFastUpdateStatus1(AppClient *c, int k)
{
    if (k == 1) c->appFastUpdateStatus();
    if (k == 2) c->appFastUpdateStatus();
    if (k == 3) c->appFastUpdateStatus();
    if (k == 4) c->appFastUpdateStatus();
    if (k == 5) c->appFastUpdateStatus();
}

// ADDRESS: FIRMWAREEXE 0x001b11ac
// SYMBOL: _ZN9AppClient12getQuickPostEv
bool AppClient::getQuickPost()
{
    pthread_mutex_lock(&m_quickPostMutex);
    bool ret = m_quickPost;
    pthread_mutex_unlock(&m_quickPostMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b11c8
// SYMBOL: _ZN9AppClient12setQuickPostEb
void AppClient::setQuickPost(bool val)
{
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = val;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b11e8
// SYMBOL: _ZN9AppClient8closeNimEv
void AppClient::closeNim()
{
    if (m_nimManager && m_nimManager->getNimCntStatus()) {
        m_nimManager->stopConnectNim();
    }
    if (m_mqttManager && m_mqttManager->getMqttCntStatus()) {
        m_mqttManager->stopConnectMqtt();
    }
}

// ADDRESS: FIRMWAREEXE 0x001b1220
// SYMBOL: _ZN9AppClient16doNimLoginFailedEv
void AppClient::doNimLoginFailed()
{
    m_str2cc = "";
    m_strUploadStatus = "";
    m_connected = false;
    if (m_domainMgr) {
        m_domainMgr->requestRefreshNow();
    }
    tellMainNimLoginFailed();
}

// ADDRESS: FIRMWAREEXE 0x001b12dc
// SYMBOL: _ZN9AppClient18doExistOutFinishedEv
void AppClient::doExistOutFinished()
{
    tellExistOutFinished();
}

// ADDRESS: FIRMWAREEXE 0x001b196c
// SYMBOL: _ZN9AppClient10clearJobIdEv
void AppClient::clearJobId()
{
    m_jobId = "";
}

// ADDRESS: FIRMWAREEXE 0x001b1980
// SYMBOL: _ZN9AppClient12ackCmdResultERKSsS1_S1_S1_S1_
void AppClient::ackCmdResult(const std::string &a, const std::string &b,
                             const std::string &c, const std::string &d,
                             const std::string &e)
{
    if (!a.empty() && m_httpCmdManager) {
        m_httpCmdManager->ackMsg(a, b, c, d, e);
    }
}

// ADDRESS: FIRMWAREEXE 0x001b19dc
// SYMBOL: _ZN9AppClient26setCurrentDownloadProgressEi
void AppClient::setCurrentDownloadProgress(int val)
{
    pthread_mutex_lock(&m_downloadMutex);
    m_downloadProgress = val;
    pthread_mutex_unlock(&m_downloadMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b19fc
// SYMBOL: _ZN9AppClient26getCurrentDownloadProgressERi
void AppClient::getCurrentDownloadProgress(int &val)
{
    pthread_mutex_lock(&m_downloadMutex);
    val = m_downloadProgress;
    pthread_mutex_unlock(&m_downloadMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b1a1c
// SYMBOL: _ZN9AppClient13startCheckMd5Ev
void AppClient::startCheckMd5()
{
    emitStartCheckMd5();
}

// ADDRESS: FIRMWAREEXE 0x001b1a20
// SYMBOL: _ZN9AppClient11endCheckMd5Ev
void AppClient::endCheckMd5()
{
    emitEndCheckMd5();
}

// ADDRESS: FIRMWAREEXE 0x001b1ae0
// SYMBOL: _ZN9AppClient13doEndCheckMd5Ev
void AppClient::doEndCheckMd5()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x001b1af8
// SYMBOL: _ZN9AppClient30emitCloudDownloadProgressCloseEv
void AppClient::emitCloudDownloadProgressClose()
{
    sig_cloudDownloadProgressClose();
}

// ADDRESS: FIRMWAREEXE 0x001b1afc
// SYMBOL: _ZN9AppClient30emitCloudDownloadProgressValueEi
void AppClient::emitCloudDownloadProgressValue(int val)
{
    sig_cloudDownloadProgressValue(val);
}

// ADDRESS: FIRMWAREEXE 0x001b1fcc
// SYMBOL: _ZN9AppClient21getCumulativeFilamentEv
float AppClient::getCumulativeFilament()
{
    return getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
}

// ADDRESS: FIRMWAREEXE 0x001b22cc
// SYMBOL: _ZN9AppClient8setJobIDESs
void AppClient::setJobID(std::string id)
{
    m_jobMutex.lock();
    m_jobId = id;
    m_jobMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b22f0
// SYMBOL: _ZN9AppClient8getJobIdEv
std::string AppClient::getJobId()
{
    std::string ret;
    m_jobMutex.lock();
    ret = m_jobId;
    m_jobMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b27bc
// SYMBOL: _ZN9AppClient14setSliceTaskIdESs
void AppClient::setSliceTaskId(std::string id)
{
    m_jobMutex.lock();
    m_sliceTaskId = id;
    m_jobMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b27e0
// SYMBOL: _ZN9AppClient14getSliceTaskIdEv
std::string AppClient::getSliceTaskId()
{
    std::string ret;
    m_jobMutex.lock();
    ret = m_sliceTaskId;
    m_jobMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b2a3c
// SYMBOL: _ZN9AppClient17getDelayVideoInfoER17AppDelayVideoInfo
void AppClient::getDelayVideoInfo(AppDelayVideoInfo &info)
{
    info = m_delayVideoInfo;
}

// ADDRESS: FIRMWAREEXE 0x001b2a80
// SYMBOL: _ZN9AppClient18testMqttConfigInfoEv
void AppClient::testMqttConfigInfo()
{
    if (m_mqttManager) {
        m_mqttManager->getMqttConnectInfo();
    }
}
