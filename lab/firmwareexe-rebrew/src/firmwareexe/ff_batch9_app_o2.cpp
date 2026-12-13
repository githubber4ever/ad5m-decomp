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
// AliLiveUrlGenerator
// ============================================================

class AliLiveUrlGenerator {
public:
    std::string m_a;
    std::string m_b;
    std::string m_c;
    std::string m_d;

    AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d);
};

// ADDRESS: FIRMWAREEXE 0x002622e0
AliLiveUrlGenerator::AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d)
    : m_a(std::move(a)), m_b(std::move(b)), m_c(std::move(c)), m_d(std::move(d))
{
}

// ============================================================
// buzzerPlay::start
// ============================================================

extern void *PlayerThreadHandler(void *arg);

class buzzerPlay {
public:
    uint8_t pad0[0x10];
    bool m_running;       // +0x10
    uint8_t pad11[0x2b];
    pthread_t m_thread;   // +0x3c

    bool start();
};

// ADDRESS: FIRMWAREEXE 0x001a8f04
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
// restartWifiDevice
// ============================================================

// ADDRESS: FIRMWAREEXE 0x000a218c
void restartWifiDevice()
{
    system("cmd1");
    system("cmd2");
    system("cmd3");
    system("cmd4");
    system("cmd5");
    system("cmd6");
    system("cmd7");
    sync();
}

// ============================================================
// crashHandler
// ============================================================

extern char g_crashLogPath[512];
extern void writeCrashToFd(int fd, int sig, siginfo_t *info, void **frames, int n);

// ADDRESS: FIRMWAREEXE 0x000cd284
static __attribute__((used)) void crashHandler(int sig, siginfo_t *info, void *ucontext)
{
    (void)ucontext;
    void *frames[64];
    int n = backtrace(frames, 64);
    writeCrashToFd(STDERR_FILENO, sig, info, frames, n);
    if (g_crashLogPath[0] != '\0') {
        int fd = open(g_crashLogPath, O_WRONLY | O_CREAT | O_APPEND, 0666);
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

struct PolarDownloadCtx {
    uint8_t pad0[0x28];
    int m_progress;         // +0x28
    uint8_t pad2c[0x30];
    pthread_mutex_t m_mtx;  // +0x5c
};

// ADDRESS: FIRMWAREEXE 0x0015ee68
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
// domainsEqual
// ============================================================

struct region_domains {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
};

// ADDRESS: FIRMWAREEXE 0x001de8e8
static __attribute__((used)) bool domainsEqual(const region_domains &a, const region_domains &b)
{
    return a.s0 == b.s0 && a.s1 == b.s1 && a.s2 == b.s2 && a.s3 == b.s3 && a.s4 == b.s4;
}
