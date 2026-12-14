#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <execinfo.h>
#include <string>
#include <queue>
#include <utility>

// TU boundary (consolidation review): free-function / fragment TU, six
// unrelated rows @0xa218c..0x2622e0 (restartWifiDevice 0xa218c/0x5e B,
// crashHandler 0xcd284/0x64 B, downloadProgress 0x15ee68/0x4e B,
// buzzerPlay::start 0x1a8f04/0x2c B, domainsEqual 0x1de8e8/0x98 B,
// AliLiveUrlGenerator ctor 0x2622e0/0x28 B -- all verified nm -S;
// crashHandler sits 0xc0 B past writeCrashToFd 0xcd1c4 in
// ff_batch10_serial_free2.cpp), all -O2 -std=gnu++11. No two rows share
// a class TU with a scoped destination: buzzerPlay siblings live in
// ff_batch10_ui_core.cpp and AliLiveUrlGenerator siblings in
// ff_batch10_serial_free2.cpp (both outside this lane's writable
// scope; moving one row needs a `rebrew source rehome` update in the
// same change — rebrew-functions.toml and both destination files are
// out of scope here). buzzerPlay layout below is now the typed
// canonical one (queue at +0x14), verified to keep start() at
// 44/44B RELOC. Keep as-is until rehome is in scope.
// ============================================================
// restartWifiDevice
// ============================================================

// ADDRESS: FIRMWAREEXE 0x000a218c
// SYMBOL: _Z17restartWifiDevicev
void restartWifiDevice()
{
    system("echo 203 > /sys/class/gpio/export");
    system("echo out > /sys/class/gpio/gpio203/direction");
    system("echo 0 > /sys/class/gpio/gpio203/value");
    system("sleep 5");
    system("echo 1 > /sys/class/gpio/gpio203/value");
    system("sleep 1");
    system("echo 203 > /sys/class/gpio/unexport");
    sync();
}

// ============================================================
// crashHandler
// ============================================================

// _ZL9s_logPath @0x6a1bbc, size 512, .bss LOCAL (CrashBacktrace.cpp
// STT_FILE; ff_batch9_utils_app.cpp setCrashLogPath, literal pool
// 0x6a1bbb+1, bound 511). Single stock buffer shared with
// setCrashLogPath -- no exported g_crashLogPath symbol exists. Bind
// by asm name so the reloc references the stock local symbol, not a
// second TU-local copy that setCrashLogPath could never write.
extern char s_logPath[512] asm("_ZL9s_logPath");
static void writeCrashToFd(int fd, int sig, siginfo_t *info, void **frames, int n);

// ADDRESS: FIRMWAREEXE 0x000cd284
// SYMBOL: _ZL12crashHandleriP9siginfo_tPv
static __attribute__((used)) void crashHandler(int sig, siginfo_t *info, void *ucontext)
{
    (void)ucontext;
    void *frames[64];
    int n = backtrace(frames, 64);
    writeCrashToFd(STDERR_FILENO, sig, info, frames, n);
    if (s_logPath[0] != '\0') {
        int fd = open(s_logPath, O_WRONLY | O_CREAT | O_APPEND, 0666);
        if (fd >= 0) {
            writeCrashToFd(fd, sig, info, frames, n);
            close(fd);
        }
    }
    signal(sig, SIG_DFL);
    raise(sig);
    _exit(1);
}

// ============================================================
// downloadProgress (0x0015ee68)
// ============================================================

// Canonical owner: PolarClient (polar_flash_client.cpp) m_downloadProgress
// at +0x28, m_videoMutex at +0x44, m_dlMutex at +0x5c -- downloadProgress()
// locks m_dlMutex (set/getCurrentDownloadProgress guard +0x28 with it).
// Full ctor-typed head was tried here and regressed downloadProgress
// to NEAR_MATCHING (76/78B); keep the pad head below. The +0x30 span
// is now carved to the canonical polar_flash_client.cpp types/names
// (strings_0x30[3] + m_timerWord3c + m_statusTimer; +0x2c is
// m_currentPrintState there): this TU touches only +0x28/+0x5c
// (asm @0x15ee82 add.w r7,r6,#0x5c; @0x15eeaa str [r6,#0x28]), so
// typing/renaming +0x2c..+0x43 cannot change its codegen (verified).
class QTimer;
struct PolarDownloadCtx {
    uint8_t pad0[0x28];
    int m_downloadProgress;          // +0x28 (was m_progress)
    int m_currentPrintState;         // +0x2c (PolarClient ctor str 0 @0x15f486;
                                     // polar_flash_client.cpp canonical name)
    // Canonical PolarClient names per polar_flash_client.cpp:1323-1325
    // (was strings_0x30[3]): +0x30 account, +0x34 PIN, +0x38 serialNo
    // from polarCloudStart getter assigns @0x15fd14/@0x15fd3e/@0x15fd60.
    std::string m_polarCloudAccount;   // +0x30
    std::string m_polarCloudPINCode;   // +0x34
    std::string m_polarCloudSerialNo;  // +0x38
    int m_timerWord3c;               // +0x3c (polar_flash_client.cpp canonical)
    QTimer *m_statusTimer;           // +0x40 (cancelStatusUpdate @0x160e48:
                                     // ldr [r0,#0x40], stop/new QTimer+start)
    pthread_mutex_t m_videoMutex;    // +0x44 (PolarClient::m_videoMutex,
                                     // pthread_mutex_init @0x15f41a,
                                     // 0x18B -> +0x5c)
    pthread_mutex_t m_dlMutex;       // +0x5c (PolarClient::m_dlMutex)
};

// ADDRESS: FIRMWAREEXE 0x0015ee68
// SYMBOL: _ZL16downloadProgressPvdddd
static __attribute__((used)) int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                                                  double totalToUpload, double nowUploaded)
{
    (void)totalToUpload;
    (void)nowUploaded;
    if (totalToDownload >= 1.0) {
        PolarDownloadCtx *ctx = static_cast<PolarDownloadCtx *>(ptr);
        pthread_mutex_lock(&ctx->m_dlMutex);
        ctx->m_downloadProgress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_dlMutex);
    }
    return 0;
}

// ============================================================
// buzzerPlay::start
// ============================================================

// Stock _Z19PlayerThreadHandlerPv @0x1a95bc, 570B FUNC GLOBAL .text
// (C++ mangled): a plain `extern void* f(void*)` in this C++ TU emits
// the mangled name only if declared at namespace scope without
// extern "C"; keep exactly that (no extern "C", which would emit the
// nonexistent unmangled `PlayerThreadHandler` symbol). buzzerPlay::
// start @0x1a8f04 loads 0x1a95bd (thumb) into r2 for pthread_create.
void *PlayerThreadHandler(void *arg);

// Canonical layout from ff_batch10_ui_core.cpp (ctor/play/stop):
// +0x00..0x0f four std::string (m_exportPath "…/export",
// m_devPath "…/enable", m_periodPath "…/period",
// m_dutyCyclePath "…/duty_cycle" -- ctor @0x1a919c assigns those
// sysfs suffixes per pwmchip, ff_batch10_ui_core.cpp:1598),
// +0x10 m_isPlaying (start() tests/sets it), +0x14 std::queue
// (0x28B) -> pthread_t at +0x3c, +0x40 pthread_mutex_t.
// Names m_str0/m_str2/m_str3 kept in ff_batch10_ui_core.cpp twin
// (outside this lane); renames here are layout-neutral.
class buzzerPlay {
public:
    enum TuneId {
        TUNE_0 = 0
    };

    // Canonical layout per ff_batch10_ui_core.cpp (ctor/play/stop):
    // four std::string (m_exportPath/m_devPath/m_periodPath/
    // m_dutyCyclePath) +0x00..0x0f, m_isPlaying +0x10, pad 0x03,
    // std::queue +0x14 (0x28B) -> thread +0x3c, mutex +0x40. Typed
    // queue replaces the former 0x2b pad; start() touches only
    // +0x10/+0x3c, so its codegen is unchanged (verified: queue is
    // 0x28B, thread lands at +0x3c). PWM sysfs suffixes evidenced by
    // ctor assignments in ff_batch10_ui_core.cpp:1598-1614.
    std::string m_exportPath;    // +0x00 (was m_str0; "…/export")
    std::string m_devPath;       // +0x04 ("…/enable")
    std::string m_periodPath;    // +0x08 (was m_str2; "…/period")
    std::string m_dutyCyclePath; // +0x0c (was m_str3; "…/duty_cycle")
    bool m_isPlaying;      // +0x10 (start @0x1a8f06 ldrb [r0,#0x10],
                           // @0x1a8f2a strb [r4,#0x10])
    uint8_t bp_pad2[0x03]; // +0x11..0x13 (align m_queue; canonical ff_batch10_ui_core.cpp spelling)
    std::queue<TuneId> m_queue; // +0x14
    pthread_t m_thread;    // +0x3c
    pthread_mutex_t m_mutex; // +0x40

    bool start();
};

// ADDRESS: FIRMWAREEXE 0x001a8f04
// SYMBOL: _ZN10buzzerPlay5startEv
bool buzzerPlay::start()
{
    if (m_isPlaying)
        return true;
    if (pthread_create(&m_thread, 0, PlayerThreadHandler, this) != 0)
        return false;
    m_isPlaying = true;
    return true;
}

// ============================================================
// domainsEqual
// ============================================================

struct region_domains {
    // Field JSON keys per Config::setRegionDomains @0xf47e0
    // (ff_batch10_net_cloud.cpp: appUrl@0x3adde0, sliceWeb@0x3ade04,
    // web@0x3ade10, version@0x39792c, report@0x3ade14 for +0x00..+0x10).
    // ff_batch9_polish.cpp's api/s1..s4 view is the same slots; the
    // setRegionDomains loads are the primary evidence, so use them.
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10
};

// ADDRESS: FIRMWAREEXE 0x001de8e8
// SYMBOL: _ZL12domainsEqualRK14region_domainsS1_
static __attribute__((used)) bool domainsEqual(const region_domains &a, const region_domains &b)
{
    return a.appUrl == b.appUrl && a.sliceWeb == b.sliceWeb && a.web == b.web && a.version == b.version && a.report == b.report;
}

// ============================================================
// AliLiveUrlGenerator
// ============================================================

// Member names/offsets canonicalised from ff_batch10_serial_free2.cpp:
// +0x00 m_pushDomain, +0x04 m_playDomain, +0x08 m_pushKey, +0x0c m_playKey
// (all std::string, 4B on target; generateHLSPlayUrl uses m_playDomain/m_playKey).
class AliLiveUrlGenerator {
public:
    std::string m_pushDomain; // +0x00
    std::string m_playDomain; // +0x04
    std::string m_pushKey;    // +0x08
    std::string m_playKey;    // +0x0c

    AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d);
};

#if __cplusplus >= 201103L
#define ALI_LIVE_MOVE(s) std::move(s)
#else
#define ALI_LIVE_MOVE(s) s
#endif

// ADDRESS: FIRMWAREEXE 0x002622e0
// SYMBOL: _ZN19AliLiveUrlGeneratorC1ESsSsSsSs
AliLiveUrlGenerator::AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d)
    : m_pushDomain(ALI_LIVE_MOVE(a)), m_playDomain(ALI_LIVE_MOVE(b)), m_pushKey(ALI_LIVE_MOVE(c)), m_playKey(ALI_LIVE_MOVE(d))
{
}

#undef ALI_LIVE_MOVE
