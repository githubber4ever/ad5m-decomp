#include <algorithm>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <net/if.h>
#include <netinet/in.h>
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

namespace Utils {
bool isThreadExists(pthread_t tid);
int createThread(pthread_t *tid, void *(*fn)(void *), void *arg, unsigned int stackSize);
} // namespace Utils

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
void *multicastThreadFund(void *arg);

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

    std::string interfaceAddr(int sock, const std::string &ifname);
    bool multicastSupported(int sock, const std::string &ifname);
    int setTTL(int sock, int ttl);
    int setLoop(int sock, bool loop);
    int join(int sock, const std::string &group, const std::string &ifaddr);
    int mcastSock(const std::string &ifname);
    int bcastSock(const std::string &ifname);
    int start(const std::string &ifname1, const std::string &ifname2);
};

// COPY-ADDR: FIRMWAREEXE 0x0021053c
// COPY-SYM: _ZN13OrcaMulticast13interfaceAddrEiRKSs
std::string OrcaMulticast::interfaceAddr(int sock, const std::string &ifname) {
    struct ifreq ifr;
    strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ);
    if (ioctl(sock, SIOCGIFADDR, &ifr) < 0) {
        qDebug() << "SIOCGIFADDR error : " << QString(strerror(errno));
        return "";
    }
    return inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr);
}

// COPY-ADDR: FIRMWAREEXE 0x00210724
// COPY-SYM: _ZN13OrcaMulticast18multicastSupportedEiRKSs
bool OrcaMulticast::multicastSupported(int sock, const std::string &ifname) {
    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ);
    if (ioctl(sock, SIOCGIFFLAGS, &ifr) < 0) {
        qDebug() << "ioctl SIOCGIFFLAGS error:" << QString(strerror(errno));
        return false;
    }
    if (ifr.ifr_flags & IFF_MULTICAST) {
        return true;
    }
    qDebug() << "ifname (%s) not support multicast:" << QString().fromStdString(ifname);
    return false;
}

// COPY-ADDR: FIRMWAREEXE 0x00212578
// COPY-SYM: _ZN13OrcaMulticast4joinEiRKSsS1_
int OrcaMulticast::join(int sock, const std::string &group, const std::string &ifaddr) {
    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(group.c_str());
    if (ifaddr.empty()) {
        mreq.imr_interface.s_addr = htonl(INADDR_ANY);
    } else {
        inet_pton(AF_INET, ifaddr.c_str(), &mreq.imr_interface);
    }
    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        qDebug() << "setsockopt IPPROTO_IP, IP_ADD_MEMBERSHIP error" << QString(strerror(errno));
        return -1;
    }
    qDebug() << "interface: " << QString(inet_ntoa(mreq.imr_interface));
    qDebug() << "multiaddr: " << QString(inet_ntoa(mreq.imr_multiaddr));
    return 0;
}

// COPY-ADDR: FIRMWAREEXE 0x00212a28
// COPY-SYM: _ZN13OrcaMulticast9bcastSockERKSs
int OrcaMulticast::bcastSock(const std::string &ifname) {
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0) {
        qDebug() << "socket error: " << QString(strerror(errno));
        return -1;
    }

    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        qDebug() << "setsockopt SO_REUSEADDR error: " << QString(strerror(errno));
    }

    struct sockaddr_in sa;
    bzero(&sa, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(m_bcPort);
    std::string addr = interfaceAddr(sock, ifname);
    if (addr.empty()) {
        inet_pton(AF_INET, addr.c_str(), &sa.sin_addr);
    } else {
        sa.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    qDebug() << "ip address: " << QString().fromStdString(addr);

    if (bind(sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        qDebug() << "bind error: " << QString(strerror(errno));
        close(sock);
        return -1;
    }

    int bc = 1;
    int ret = setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &bc, sizeof(bc));
    if (ret < 0) {
        qDebug() << "setsockopt SO_BROADCAST error, %d, %s : " << ret << QString(strerror(errno));
        return -1;
    }
    return sock;
}

// COPY-ADDR: FIRMWAREEXE 0x00213530
// COPY-SYM: _Z13getSocketAddriRj
int getSocketAddr(int sock, unsigned int &addr) {
    struct sockaddr_in sa;
    socklen_t len = sizeof(sa);
    if (getsockname(sock, (struct sockaddr *)&sa, &len) < 0) {
        qDebug() << "getsockname error: " << QString(strerror(errno));
        return -1;
    }
    addr = sa.sin_addr.s_addr;
    return 0;
}

// COPY-ADDR: FIRMWAREEXE 0x00215c20
// COPY-SYM: _ZN13OrcaMulticast9mcastSockERKSs
int OrcaMulticast::mcastSock(const std::string &ifname) {
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0) {
        qDebug() << "socket error : " << QString(strerror(errno));
        return -1;
    }

    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        qDebug() << "setsockopt SO_REUSEADDR error: " << QString(strerror(errno));
    }

    struct sockaddr_in sa;
    bzero(&sa, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(m_mcPort);
    std::string addr = interfaceAddr(sock, ifname);
    if (addr.empty()) {
        inet_pton(AF_INET, addr.c_str(), &sa.sin_addr);
    } else {
        sa.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    qDebug() << "ip address: " << QString().fromStdString(addr);

    if (bind(sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        qDebug() << "bind error: " << QString(strerror(errno));
        close(sock);
        return -1;
    }

    setTTL(sock, 4);
    setLoop(sock, false);
    if (join(sock, "225.0.0.9", addr) < 0) {
        qDebug("multi join error");
        close(sock);
        return -1;
    }
    return sock;
}

// COPY-ADDR: FIRMWAREEXE 0x002164b0
// COPY-SYM: _ZN13OrcaMulticast5startERKSsS1_
int OrcaMulticast::start(const std::string &ifname1, const std::string &ifname2) {
    if (ifname1.empty() && ifname2.empty()) {
        qDebug("ifname1 & ifname2 are empty");
        return -1;
    }
    m_ifname1 = ifname1;
    m_ifname2 = ifname2;
    if (m_ifname1 == m_ifname2) {
        m_ifname2 = "";
    }
    if (m_mcSock1 > 0) {
        qDebug("already running");
        return -1;
    }
    if (Utils::isThreadExists(m_threadId)) {
        qDebug("alread running");
        return -1;
    }
    if (!m_ifname1.empty()) {
        m_mcSock1 = mcastSock(m_ifname1);
        if (m_mcSock1 < 0) {
            qDebug("create socket 1 error");
            return -1;
        }
        m_bcSock1 = bcastSock(m_ifname1);
        if (m_bcSock1 < 0) {
            qDebug("create bc socket 1 error");
            return -1;
        }
    }
    if (!m_ifname2.empty()) {
        m_mcSock2 = mcastSock(m_ifname2);
        if (m_mcSock2 < 0) {
            qDebug("create socket 2 error");
            return -1;
        }
        m_bcSock2 = bcastSock(m_ifname2);
        if (m_bcSock2 < 0) {
            qDebug("create bc socket 2 error");
            return -1;
        }
    }
    int ret = Utils::createThread(&m_threadId, multicastThreadFund, this, 1024 * 1024);
    if (ret < 0) {
        qDebug() << "pthread_create error : " << ret;
        return -1;
    }
    qDebug("multicast start");
    return 0;
}

void *multicastThreadFund(void *arg) {
    auto *multicast = static_cast<OrcaMulticast *>(arg);
    if (!multicast) {
        qDebug("multicast thread param invalid");
        static int invalidArgument = -1;
        pthread_exit(&invalidArgument);
    }

    qDebug("multicast thread start");
    MulticastReply reply;
    bzero(&reply, sizeof(reply));
    reply.field18 = htons(multicast->m_field18);
    reply.field1a = htons(multicast->m_field1a);
    reply.port10 = htons(multicast->m_port10);
    reply.field1c = htons(multicast->m_field1c);
    reply.field22 = multicast->m_field22;
    reply.field16 = htons(multicast->m_field16);
    reply.field1e = htons(multicast->m_field1e);
    const uint64_t capability = getDeviceCapability();
    reply.capability = (uint64_t(htonl(uint32_t(capability))) << 32)
                     | htonl(uint32_t(capability >> 32));
    strncpy(reply.version, QString("5.2.0 20261110").section(" ", 0, 0)
                               .toStdString().c_str(), sizeof(reply.version) - 1);

    const int maxFd = std::max(std::max(multicast->m_mcSock1, multicast->m_mcSock2),
                               std::max(multicast->m_bcSock1, multicast->m_bcSock2));
    for (;;) {
        fd_set readable;
        FD_ZERO(&readable);
        const int fd0 = multicast->m_mcSock1;
        if (fd0 > 0 && fd0 < FD_SETSIZE) {
            FD_SET(fd0, &readable);
        }
        const int fd1 = multicast->m_mcSock2;
        if (fd1 > 0 && fd1 < FD_SETSIZE) {
            FD_SET(fd1, &readable);
        }
        const int fd2 = multicast->m_bcSock1;
        if (fd2 > 0 && fd2 < FD_SETSIZE) {
            FD_SET(fd2, &readable);
        }
        const int fd3 = multicast->m_bcSock2;
        if (fd3 > 0 && fd3 < FD_SETSIZE) {
            FD_SET(fd3, &readable);
        }
        timeval timeout = {10, 0};
        const int ready = select(std::min(maxFd, FD_SETSIZE - 1) + 1, &readable,
                                 nullptr, nullptr, &timeout);
        if (ready <= 0) {
            if (ready != 0) {
                qDebug() << "select error: " << QString(strerror(errno));
            }
            continue;
        }

        qDebug("message arrived");
        memset(reply.sn, 0, sizeof(reply.sn));
        strncpy(reply.sn, multicast->m_sn.c_str(), sizeof(reply.sn));
        memset(reply.name, 0, sizeof(reply.name));
        strncpy(reply.name, multicast->m_name.c_str(), sizeof(reply.name));
        reply.statusCode = htons(multicast->statusCode());
        reply.field20 = multicast->getField20();
        reply.field21 = multicast->getField21();

        const int selected0 = multicast->m_mcSock1;
        if (selected0 > 0 && selected0 < FD_SETSIZE && FD_ISSET(selected0, &readable)) {
            qDebug("socket 1 message arrived");
            if (processSocket(selected0, reply) < 0) {
                qDebug("recv data from socket 1 error");
            }
        }
        const int selected1 = multicast->m_mcSock2;
        if (selected1 > 0 && selected1 < FD_SETSIZE && FD_ISSET(selected1, &readable)) {
            qDebug("socket 2 message arrived");
            if (processSocket(selected1, reply) < 0) {
                qDebug("recv data from sock 2 error");
            }
        }
        const int selected2 = multicast->m_bcSock1;
        if (selected2 > 0 && selected2 < FD_SETSIZE && FD_ISSET(selected2, &readable)) {
            qDebug("BC socket 1 message arrived");
            if (processSocket(selected2, reply) < 0) {
                qDebug("recv data from bc sock 2 error");
            }
        }
        const int selected3 = multicast->m_bcSock2;
        if (selected3 > 0 && selected3 < FD_SETSIZE && FD_ISSET(selected3, &readable)) {
            qDebug("BC socket 2 message arrived");
            if (processSocket(selected3, reply) < 0) {
                qDebug("recv data from bc sock 2 error");
            }
        }
    }
}
