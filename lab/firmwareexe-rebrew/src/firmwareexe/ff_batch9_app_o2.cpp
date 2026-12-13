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
#include <utility>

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

// _ZL9s_logPath @0x6a1bbc, size 512, .bss LOCAL (ff_batch9_utils_app.cpp
// setCrashLogPath, literal pool 0x6a1bbb+1, bound 511). No exported
// g_crashLogPath symbol exists; crashHandler reads this TU-local buffer.
static char s_logPath[512];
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
// at +0x28, mutexes at +0x44/+0x5c -- this view keeps the +0x5c lock target
// downloadProgress() locks; only the +0x28 progress field is named here.
struct PolarDownloadCtx {
    uint8_t pad0[0x28];
    int m_progress;         // +0x28 (PolarClient::m_downloadProgress)
    uint8_t pad2c[0x30];
    pthread_mutex_t m_mtx;  // +0x5c (PolarClient second mutex)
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
        pthread_mutex_lock(&ctx->m_mtx);
        ctx->m_progress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_mtx);
    }
    return 0;
}

// ============================================================
// buzzerPlay::start
// ============================================================

extern void *PlayerThreadHandler(void *arg);

// Canonical layout from ff_batch10_ui_core.cpp (ctor/play/stop):
// +0x00..0x0f four std::string (m_str0/m_devPath/m_str2/m_str3),
// +0x10 m_isPlaying (same bool start() tests/sets), +0x14 std::queue
// (0x28B) -> pthread_t at +0x3c, +0x40 pthread_mutex_t. Keep pad bytes so
// this TU's start() codegen (offsets +0x10/+0x3c) is unchanged.
class buzzerPlay {
public:
    uint8_t pad0[0x10];
    bool m_running;       // +0x10 (m_isPlaying in canonical layout)
    uint8_t pad11[0x2b];
    pthread_t m_thread;   // +0x3c

    bool start();
};

// ADDRESS: FIRMWAREEXE 0x001a8f04
// SYMBOL: _ZN10buzzerPlay5startEv
bool buzzerPlay::start()
{
    if (m_running)
        return true;
    if (pthread_create(&m_thread, 0, PlayerThreadHandler, this) != 0)
        return false;
    m_running = true;
    return true;
}

// ============================================================
// domainsEqual
// ============================================================

struct region_domains {
    std::string api; // +0x00 (ff_batch9_polish.cpp: s0 is api/cloud domain,
                     // ff_batch10_net_cloud.cpp names it api; s1..s4 unnamed)
    std::string s1;  // +0x04
    std::string s2;  // +0x08
    std::string s3;  // +0x0c
    std::string s4;  // +0x10
};

// ADDRESS: FIRMWAREEXE 0x001de8e8
// SYMBOL: _ZL12domainsEqualRK14region_domainsS1_
static __attribute__((used)) bool domainsEqual(const region_domains &a, const region_domains &b)
{
    return a.api == b.api && a.s1 == b.s1 && a.s2 == b.s2 && a.s3 == b.s3 && a.s4 == b.s4;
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

// ADDRESS: FIRMWAREEXE 0x002622e0
// SYMBOL: _ZN19AliLiveUrlGeneratorC1ESsSsSsSs
AliLiveUrlGenerator::AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d)
    : m_pushDomain(std::move(a)), m_playDomain(std::move(b)), m_pushKey(std::move(c)), m_playKey(std::move(d))
{
}
