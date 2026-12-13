// TU layout (consolidated): -O2 net/clients remainder cluster, bodies in
// strict firmwareExe VA order grouped by owning class (ClientAPI
// 0x00150994, PolarClient/DownLoadFile 0x0016af54, AppClient threads +
// AppNetworkManager/HttpCmdManager/GlobalDomainManager
// 0x001b9920..0x001e4f68, VideoNetwork/OrcaMulticast/RTMPControl
// (get/setIsConnect 0x00226594/0x002265b0 before X264Encode 0x002265d0)/
// NimManager callbacks 0x0020f914..0x00255360). Per-class companions
// (moc trio, destructors, slots) are bound in moc_metacast.cpp /
// ff_batch7_dtors.cpp / ff_batch7_moc.cpp and class TUs elsewhere - not
// moved here. Default -O2 cflags (toml, no per-row overrides). Bodies
// unchanged; do not merge with -O0 ffsdk TUs.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>

// Real Qt 4.8.6 QMutex (single QMutexData* d, 4B on ARM32; qmutex.h)
// when built with the Qt include path; stub fallback preserves RELOC
// matches under the default no-Qt cflags. RTMPControl is a QObject
// subclass (staticMetaObject @0x3e5cb0, qt_metacall @0x00271594) whose
// base is already absorbed into m_isConnect's +0x455 offset below via
// pad0, so no base is added in this TU (get/setIsConnect only touch
// +0x455 and the mutex at +0x458, asm @0x00226594/@0x002265b0).
#if defined(__has_include) && __has_include(<QtCore/QMutex>)
#include <QtCore/QMutex>
#else
// Stub fallback: explicit QMutexData* d matches real Qt 4.8.6 qmutex.h
// layout (single 4B pointer on ARM32), so RTMPControl::m_mutex stays
// at +0x458 and sizeof(QMutex)==4; lock()/unlock() are out-of-line
// (_ZN6QMutex4lockEv/_ZN6QMutex6unlockEv UND Qt), so codegen unchanged.
class QMutexData;
class QMutex {
public:
    void lock();
    void unlock();
private:
    QMutexData *d;
};
#endif

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

class AppClient {
public:
    uint8_t m_pad0[0x3ec];
    bool m_localFileUpdateStatus; // +0x3ec (setLocalFileUpdateStatus
    // _ZN9AppClient24setLocalFileUpdateStatusEb @0x1b19d4: strb [r0,#0x3ec];
    // appLocalFileListThread @0x1cd5b0 clears/sets it around
    // doLocalFileUpdate; flashforge_ui.cpp canonical spelling)
    void doExistOut();
    void doLocalFileUpdate();
};

class HttpCmdManager {
public:
    void threadLoop();
    static void *httpCmdThread(void *arg);
};

class GlobalDomainManager {
public:
    uint8_t m_pad0[0x50];
    uint64_t m_rngState; // +0x50
    void threadLoop();
    uint64_t nextRandom();
    static void *domainThread(void *arg);
};

class NimManager {
public:
    void disconnectNim();
    void nimLogoutSucess();
};

class PolarClient {
public:
    void statusUpdate();
    void polarPictureUpdate();
};

class ClientAPI {
public:
    uint8_t m_pad0[8];
    int m_fd;        // +8
    char *m_buf;     // +12
    uint8_t m_pad1[4];
    int m_len;       // +20
    int m_pos;       // +24
    void clientClose();
    int clientSend(std::string data);
};

class DownLoadFile {
public:
    long m_timeout;               // +0
    long m_connectTime;           // +4
    // pthread_mutex_t kept verbatim: ctor @0x16c21c ads #8/#0x20 ->
    // pthread_mutex_init; get/setTimeout @0x16bdb4/@0x16bdd0 lock +8,
    // get/setConnectTime @0x16bded/@0x16be08 lock +0x20 via direct
    // pthread_mutex_lock calls, so a typed ffsdk::Mutex member would
    // change codegen (verified: compile error + PLT diff). Same shape
    // for AppNetworkManager/VideoNetwork below (+4, ctor ads #4).
    pthread_mutex_t m_timeoutMtx; // +8 (24 bytes)
    pthread_mutex_t m_connectMtx; // +32 (24 bytes)

    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    long getTimeout();
    int setTimeout(long timeout);
    long getConnectTime();
    int setConnectTime(long timeout);
};

class AppNetworkManager {
public:
    long m_timeout;        // +0
    pthread_mutex_t m_mtx; // +4
    long getTimeout();
    int setTimeout(long timeout);
};

class VideoNetwork {
public:
    long m_timeout;        // +0
    pthread_mutex_t m_mtx; // +4
    long getTimeout();
    int setTimeout(long timeout);
};

class OrcaMulticast {
public:
    // Values evidenced by statusCode() (ff_batch7_app.cpp @0x0020ff14):
    // compares m_status against 1, 2, 3; 0 is the fallthrough return.
    // Enumerator names are not in qt_meta strings / nm output, so they
    // are deliberately not invented here.
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00 (printerName/setPrinterName pass this as the string object)
    uint8_t m_pad0[0x1c];           // +0x04..+0x1f
    uint8_t m_connectMode;        // +0x20 (getConnectMode: ldrb [r4,#0x20] @0x0020fe64)
    bool m_bindStatus;            // +0x21 (getBindStatus: ldrb [r4,#0x21] @0x0020fe84)
    uint8_t m_pad1[2];              // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex; // +0x24 (MutexLocker(this+0x24) in every accessor; 0x18 -> ends +0x3c)
    pthread_t m_tid;              // +0x3c (stop: ldr [r0,#0x3c] @0x0020ff48)
    int m_fd1;                    // +0x40 (stop)
    int m_fd2;                    // +0x44 (stop)
    int m_fd3;                    // +0x48 (stop)
    int m_fd4;                    // +0x4c (stop)
    ConnectStatus m_status;       // +0x50 (status: ldr [r4,#0x50] @0x0020fed4; statusCode: ldr [r4,#0x50])

    uint8_t getConnectMode();
    bool getBindStatus();
    ConnectStatus status() const;
    void setStatus(ConnectStatus s);
};
typedef OrcaMulticast::ConnectStatus OrcaConnectStatus;


struct x264_nal_t_stub { uint8_t m_pad[32]; };
struct x264_picture_t_stub {
    uint8_t m_pad0[60];
    unsigned char *plane[3];
    uint8_t m_pad1[120];
};

extern "C" void x264_picture_init(x264_picture_t_stub *);
extern "C" int x264_encoder_encode(void *, x264_nal_t_stub **, int *, x264_picture_t_stub *, x264_picture_t_stub *);
extern "C" void rtmpX264EncodeFailLog(const char *);

class RTMPControl {
public:
    uint8_t m_pad0[0x374];
    x264_nal_t_stub *m_nal;      // +0x374
    x264_picture_t_stub m_pic;  // +0x378
    uint8_t m_pad1[0x438 - (0x378 + sizeof(x264_picture_t_stub))];
    void *m_enc;                // +0x438
    uint8_t m_pad2[0x454 - 0x43c];
    bool m_encodeFlag;         // +0x454
    bool m_isConnect;          // +0x455
    uint8_t m_pad3[2];
    QMutex m_mutex;            // +0x458

    int X264Encode(unsigned char *img, int *result);
    bool getIsConnect();
    void setIsConnect(bool v);
};

// ============================================================
// ClientAPI
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00150994
// SYMBOL: _ZN9ClientAPI11clientCloseEv
void ClientAPI::clientClose()
{
    memset(m_buf, 0, 4096);
    m_len = 0;
    m_pos = 0;
    close(m_fd);
    m_fd = -1;
}

// ADDRESS: FIRMWAREEXE 0x001509b8
// SYMBOL: _ZN9ClientAPI10clientSendESs
int ClientAPI::clientSend(std::string data)
{
    return send(m_fd, data.c_str(), strlen(data.c_str()), 0);
}

// ============================================================
// PolarClient / DownLoadFile
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0016af54
// SYMBOL: _Z17polarUpdateStatusPv
void *polarUpdateStatus(void *arg)
{
    PolarClient *c = static_cast<PolarClient *>(arg);
    while (true) {
        pthread_testcancel();
        c->statusUpdate();
        c->polarPictureUpdate();
        sleep(5);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016bda0
// SYMBOL: _ZN12DownLoadFile14write_func_bufEPvjjS0_
size_t DownLoadFile::write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    memcpy(userdata, ptr, total);
    return total;
}

// ADDRESS: FIRMWAREEXE 0x0016bdb4
// SYMBOL: _ZN12DownLoadFile10getTimeoutEv
long DownLoadFile::getTimeout()
{
    pthread_mutex_lock(&m_timeoutMtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_timeoutMtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016bdd0
// SYMBOL: _ZN12DownLoadFile10setTimeoutEl
int DownLoadFile::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_timeoutMtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_timeoutMtx);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0016bdec
// SYMBOL: _ZN12DownLoadFile14getConnectTimeEv
long DownLoadFile::getConnectTime()
{
    pthread_mutex_lock(&m_connectMtx);
    long v = m_connectTime;
    pthread_mutex_unlock(&m_connectMtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016be08
// SYMBOL: _ZN12DownLoadFile14setConnectTimeEl
int DownLoadFile::setConnectTime(long timeout)
{
    pthread_mutex_lock(&m_connectMtx);
    m_connectTime = timeout;
    pthread_mutex_unlock(&m_connectMtx);
    return 0;
}

// ============================================================
// AppClient / AppNetworkManager / HttpCmdManager / GlobalDomainManager
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001b9920
// SYMBOL: _Z14existOutThreadPv
void *existOutThread(void *arg)
{
    static_cast<AppClient *>(arg)->doExistOut();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001cd5b0
// SYMBOL: _Z22appLocalFileListThreadPv
void *appLocalFileListThread(void *arg)
{
    AppClient *c = static_cast<AppClient *>(arg);
    c->m_localFileUpdateStatus = false;
    c->doLocalFileUpdate();
    c->m_localFileUpdateStatus = true;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001d37d4
// SYMBOL: _ZN17AppNetworkManager10getTimeoutEv
long AppNetworkManager::getTimeout()
{
    pthread_mutex_lock(&m_mtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_mtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x001d37ec
// SYMBOL: _ZN17AppNetworkManager10setTimeoutEl
int AppNetworkManager::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_mtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_mtx);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001ddf80
// SYMBOL: _ZN14HttpCmdManager13httpCmdThreadEPv
void *HttpCmdManager::httpCmdThread(void *arg)
{
    if (!arg)
        pthread_exit(0);
    static_cast<HttpCmdManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// The stock 68B body is code(56B) + nop.w pad(4B) + 8B pool: GCC
// 8-aligns the literal pool within .text, so the pad appears only
// when this function starts at 4 mod 8 in the section (as linked
// at 0x1df264). httpCmdThread above ends 0 mod 8 in this TU, so
// skip 4B to reproduce the stock offset. Fragile to preceding
// function size changes; recheck with rebrew test on this symbol.
__asm__(".balign 4\n.skip 4\n");

// ADDRESS: FIRMWAREEXE 0x001df264
// SYMBOL: _ZN19GlobalDomainManager10nextRandomEv
uint64_t GlobalDomainManager::nextRandom()
{
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

// ADDRESS: FIRMWAREEXE 0x001e4f68
// SYMBOL: _ZN19GlobalDomainManager12domainThreadEPv
void *GlobalDomainManager::domainThread(void *arg)
{
    if (!arg)
        pthread_exit(0);
    static_cast<GlobalDomainManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// ============================================================
// VideoNetwork / OrcaMulticast / RTMPControl / NimManager
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0020f914
// SYMBOL: _ZN12VideoNetwork10getTimeoutEv
long VideoNetwork::getTimeout()
{
    pthread_mutex_lock(&m_mtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_mtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0020f92c
// SYMBOL: _ZN12VideoNetwork10setTimeoutEl
int VideoNetwork::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_mtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_mtx);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0020fe64
// SYMBOL: _ZN13OrcaMulticast14getConnectModeEv
uint8_t OrcaMulticast::getConnectMode()
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_connectMode;
}

// ADDRESS: FIRMWAREEXE 0x0020fe84
// SYMBOL: _ZN13OrcaMulticast13getBindStatusEv
bool OrcaMulticast::getBindStatus()
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_bindStatus;
}

// ADDRESS: FIRMWAREEXE 0x0020fed4
// SYMBOL: _ZNK13OrcaMulticast6statusEv
OrcaConnectStatus OrcaMulticast::status() const
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x0020fef4
// SYMBOL: _ZN13OrcaMulticast9setStatusENS_13ConnectStatusE
void OrcaMulticast::setStatus(OrcaMulticast::ConnectStatus s)
{
    ffsdk::MutexLocker locker(&m_mutex);
    m_status = s;
}

// ADDRESS: FIRMWAREEXE 0x00226594
// SYMBOL: _ZN11RTMPControl12getIsConnectEv
bool RTMPControl::getIsConnect()
{
    m_mutex.lock();
    bool v = m_isConnect;
    m_mutex.unlock();
    return v;
}

// ADDRESS: FIRMWAREEXE 0x002265b0
// SYMBOL: _ZN11RTMPControl12setIsConnectEb
void RTMPControl::setIsConnect(bool v)
{
    m_mutex.lock();
    m_isConnect = v;
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x002265d0
// SYMBOL: _ZN11RTMPControl10X264EncodeEPhPi
int RTMPControl::X264Encode(unsigned char *img, int *result)
{
    x264_picture_t_stub pic;
    if (m_encodeFlag)
        return 0;
    // i is the guard result (0 on the loop path); seeding the loop
    // variable from it is what the stock codegen does (moveq/movne
    // into r3, reused as the loop index). dst0[i-1] after i += 2
    // likewise matches the stock add.w/strb [lr,#-1] scheduling.
    int i = (!img || !result);
    if (i)
        return 0;
    if (!m_enc)
        return 0;
    {
        unsigned char *dst1 = m_pic.plane[1] - 1;
        unsigned char *dst2 = m_pic.plane[2] - 1;
        unsigned char *dst0 = m_pic.plane[0];
        unsigned char *src = img;
        do {
            dst0[i] = img[i << 1];
            src += 4;
            *++dst1 = src[-3];
            i += 2;
            dst0[i - 1] = src[-2];
            *++dst2 = src[-1];
        } while (i != 307200);
    }
    x264_picture_init(&pic);
    if (x264_encoder_encode(m_enc, &m_nal, result, &m_pic, &pic) >= 0)
        return 1;
    rtmpX264EncodeFailLog("x264_encoder_encode failed");
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002551b0
// SYMBOL: _Z15NimDisconnectCBPKcPKv
void NimDisconnectCB(const char *, const void *user_data)
{
    const_cast<NimManager *>(static_cast<const NimManager *>(user_data))->disconnectNim();
}

// ADDRESS: FIRMWAREEXE 0x00255360
// SYMBOL: _Z11NimLogoutCBPKcPKv
void NimLogoutCB(const char *, const void *user_data)
{
    const_cast<NimManager *>(static_cast<const NimManager *>(user_data))->nimLogoutSucess();
}
