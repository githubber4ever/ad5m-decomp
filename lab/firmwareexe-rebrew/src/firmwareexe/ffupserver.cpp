// TU layout: -O0 -std=gnu++11 ffupserver cluster (CloudClient notify +
// ffupserver::UpdateServerImpl/NetworkManager). Companions with contiguous
// VAs and identical -O0 flags live in ff_batch8_o0_extra.cpp:
// CloudClient::saveRegistrationCodeToLocal 0x2c7498,
// UpdateServerImpl::checkUpdate 0x2cb9b0, downloadThreadFunc 0x2ce64c,
// progressCB 0x2d2fb8 (layouts there are the full UpdateServerImpl ones;
// this file's pad-only view shares only the m_stopDownload +0xe0 slot).
// Do not merge with -O2 Qt TUs.

#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>

struct StatusRsp;

class CloudClient {
public:
    typedef void (*StatusNotifyCb)(void *ctx, StatusRsp *rsp);
    typedef void (*ConnStatusNotifyCb)(void *ctx);

    uint8_t pad0[0x114];
    StatusNotifyCb m_statusCb;     // +0x114
    void *m_statusCtx;             // +0x118
    uint8_t pad1[0x1c];
    ConnStatusNotifyCb m_connCb;   // +0x138
    void *m_connCtx;               // +0x13c

    int doNotify(StatusRsp *rsp);
    int doConnectionStatusNotify();
};

// ADDRESS: FIRMWAREEXE 0x002c7fdc
// SYMBOL: _ZN11CloudClient8doNotifyEP9StatusRsp
int CloudClient::doNotify(StatusRsp *rsp)
{
    if (m_statusCb != 0) {
        m_statusCb(m_statusCtx, rsp);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c80bc
// SYMBOL: _ZN11CloudClient24doConnectionStatusNotifyEv
int CloudClient::doConnectionStatusNotify()
{
    if (m_connCb != 0) {
        m_connCb(m_connCtx);
    }
    return 0;
}

namespace ffupserver {

class UpdateServerImpl {
public:
    uint8_t pad0[0xe0];
    bool m_stopDownload; // +0xe0

    int stopDownload();
    bool threadExist(unsigned long tid);
    static bool isResponseCodeSuccess(int code);
};

// ADDRESS: FIRMWAREEXE 0x002ce630
// SYMBOL: _ZN10ffupserver16UpdateServerImpl12stopDownloadEv
int ffupserver::UpdateServerImpl::stopDownload()
{
    m_stopDownload = true;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002ceef8
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11threadExistEm
bool ffupserver::UpdateServerImpl::threadExist(unsigned long tid)
{
    if (tid == 0) {
        return false;
    }
    int ret = pthread_kill(tid, 0);
    if (ret == ESRCH) {
        return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x002cef2c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl21isResponseCodeSuccessEi
bool ffupserver::UpdateServerImpl::isResponseCodeSuccess(int code)
{
    return code == 200 || code == 0;
}

class NetworkManager {
public:
    double m_resumeFrom;                          // +0x00 (ff_batch10_o0_sdk2.cpp download(): m_resumeFrom=(double)pos, curl resume 30116)
    double m_field8;                              // +0x08
    int m_field10;                                // +0x10 (ctor init 1)
    int (*m_progressCb)(void *, double, double);  // +0x14
    void *m_progressCtx;                          // +0x18

    NetworkManager();
};

// ADDRESS: FIRMWAREEXE 0x002d2604
// SYMBOL: _ZN10ffupserver14NetworkManagerC2Ev
ffupserver::NetworkManager::NetworkManager()
    : m_resumeFrom(0.0),
      m_field8(0.0),
      m_field10(1),
      m_progressCb(0),
      m_progressCtx(0)
{
}

} // namespace ffupserver
