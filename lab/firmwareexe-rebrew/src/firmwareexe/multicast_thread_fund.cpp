#include <algorithm>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
} // namespace ffsdk

uint64_t getDeviceCapability();

struct MulticastReply {
    char name[128];         // +0x000
    uint32_t ip;            // +0x080
    uint16_t port10;        // +0x084
    uint16_t field18;       // +0x086
    uint16_t field1a;       // +0x088
    uint16_t statusCode;    // +0x08a
    uint16_t field1c;       // +0x08c
    uint16_t field16;       // +0x08e
    uint8_t field20;        // +0x090
    uint8_t field21;        // +0x091
    char sn[128];           // +0x092
    uint16_t field1e;       // +0x112
    uint8_t field22;        // +0x114
    uint8_t pad_115[3];     // +0x115
    char version[32];       // +0x118
    uint64_t capability;    // +0x138
};

int processSocket(int sock, const MulticastReply &reply);

class OrcaMulticast {
public:
    std::string m_name;      // +0x00
    std::string m_sn;        // +0x04
    std::string m_ifname1;   // +0x08
    std::string m_ifname2;   // +0x0c
    uint16_t m_port10;       // +0x10
    uint16_t m_mcPort;       // +0x12
    uint16_t m_bcPort;       // +0x14
    uint16_t m_field16;      // +0x16
    uint16_t m_field18;      // +0x18
    uint16_t m_field1a;      // +0x1a
    uint16_t m_field1c;      // +0x1c
    uint16_t m_field1e;      // +0x1e
    uint8_t m_field20;       // +0x20
    uint8_t m_field21;       // +0x21
    uint8_t m_field22;       // +0x22
    uint8_t pad_23;          // +0x23
    ffsdk::Mutex m_mutex;    // +0x24 (24 bytes -> +0x3c)
    pthread_t m_threadId;    // +0x3c
    int m_mcSock1;           // +0x40
    int m_mcSock2;           // +0x44
    int m_bcSock1;           // +0x48
    int m_bcSock2;           // +0x4c

    uint16_t statusCode() const;
    inline uint8_t getField20() {
        ffsdk::MutexLocker locker(&m_mutex);
        return m_field20;
    }
    inline uint8_t getField21() {
        ffsdk::MutexLocker locker(&m_mutex);
        return m_field21;
    }
};

// Draft for 0x00215474 (_Z19multicastThreadFundPv)
void *multicastThreadFund(void *arg) {
    int ret = 0;
    OrcaMulticast *multicast = static_cast<OrcaMulticast *>(arg);
    if (!multicast) {
        qDebug("multicast thread param invalid");
        ret = -1;
        pthread_exit(&ret);
    }

    qDebug("multicast thread start");
    MulticastReply reply;
    bzero(&reply, sizeof(reply));
    reply.field18 = htons(multicast->m_field18);
    reply.field1a = htons(multicast->m_field1a);
    reply.field1c = htons(multicast->m_field1c);
    reply.port10 = htons(multicast->m_port10);
    reply.field16 = htons(multicast->m_field16);
    reply.field1e = htons(multicast->m_field1e);
    reply.field22 = multicast->m_field22;
    uint64_t capability = getDeviceCapability();
    reply.capability = __builtin_bswap64(capability);
    strncpy(reply.version, QString("5.2.0 20261110").section(" ", 0, 0)
                               .toStdString().c_str(), sizeof(reply.version) - 1);

    int maxFd = multicast->m_mcSock1;
    if (multicast->m_mcSock2 > maxFd) maxFd = multicast->m_mcSock2;
    if (multicast->m_bcSock1 > maxFd) maxFd = multicast->m_bcSock1;
    if (multicast->m_bcSock2 > maxFd) maxFd = multicast->m_bcSock2;
    for (;;) {
        fd_set readable;
        FD_ZERO(&readable);
        if (multicast->m_mcSock1 > 0) {
            FD_SET(multicast->m_mcSock1, &readable);
        }
        if (multicast->m_mcSock2 > 0) {
            FD_SET(multicast->m_mcSock2, &readable);
        }
        if (multicast->m_bcSock1 > 0) {
            FD_SET(multicast->m_bcSock1, &readable);
        }
        if (multicast->m_bcSock2 > 0) {
            FD_SET(multicast->m_bcSock2, &readable);
        }
        struct timeval timeout = {10, 0};
        ret = select(maxFd + 1, &readable, NULL, NULL, &timeout);
        if (ret > 0) {
            qDebug("message arrived");
            memset(reply.sn, 0, sizeof(reply.sn));
            strncpy(reply.sn, multicast->m_sn.c_str(), sizeof(reply.sn));
            memset(reply.name, 0, sizeof(reply.name));
            strncpy(reply.name, multicast->m_name.c_str(), sizeof(reply.name));
            reply.statusCode = htons(multicast->statusCode());
            reply.field20 = multicast->getField20();
            reply.field21 = multicast->getField21();

            if (FD_ISSET(multicast->m_mcSock1, &readable)) {
                qDebug("socket 1 message arrived");
                ret = processSocket(multicast->m_mcSock1, reply);
                if (ret < 0) {
                    qDebug("recv data from socket 1 error");
                }
            }
            if (FD_ISSET(multicast->m_mcSock2, &readable)) {
                qDebug("socket 2 message arrived");
                if (processSocket(multicast->m_mcSock2, reply) < 0) {
                    qDebug("recv data from sock 2 error");
                }
            }
            if (FD_ISSET(multicast->m_bcSock1, &readable)) {
                qDebug("BC socket 1 message arrived");
                if (processSocket(multicast->m_bcSock1, reply) < 0) {
                    qDebug("recv data from bc sock 2 error");
                }
            }
            if (FD_ISSET(multicast->m_bcSock2, &readable)) {
                qDebug("BC socket 2 message arrived");
                if (processSocket(multicast->m_bcSock2, reply) < 0) {
                    qDebug("recv data from bc sock 2 error");
                }
            }
        } else if (ret < 0) {
            qDebug() << "select error: " << QString(strerror(errno));
        }
    }
}

// UNPROMOTED-CTX: steer partial inlining of std::string::_Rep::_M_dispose.part.0
void _orca_mc_dispose_ctx(std::string &a, std::string &b, const char *s) {
    std::string x(s);
    a = x;
    b = x;
}
