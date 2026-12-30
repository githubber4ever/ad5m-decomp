#include <QtCore/QDebug>
#include <QtCore/QString>

#include <arpa/inet.h>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <sys/socket.h>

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

static const char *__attribute__((used)) s_rodata_anchor_ps()
{
    return __func__;
}

int getSocketAddr(int sock, uint32_t &ip);

// ADDRESS: FIRMWAREEXE 0x002136e0
// SYMBOL: _Z13processSocketiRK14MulticastReply
int processSocket(int sock, const MulticastReply &reply)
{
    int ret = 0;
    MulticastReply buf;
    memcpy(&buf, &reply, sizeof(buf));
    if (getSocketAddr(sock, buf.ip) != 0)
        return -1;

    struct sockaddr_in addr;
    bzero(&addr, sizeof(addr));
    socklen_t len = sizeof(addr);
    char recvBuf[1025];
    int n = recvfrom(sock, recvBuf, sizeof(recvBuf) - 1, 0, reinterpret_cast<struct sockaddr *>(&addr), &len);
    if (n < 0) {
        qDebug() << "recvfrom error: " << QString(strerror(errno));
        ret = n;
        return ret;
    }
    recvBuf[n] = '\0';

    qDebug() << "receive from %s:%d : " << QString(inet_ntoa(addr.sin_addr)) << ntohs(addr.sin_port);
    qDebug() << "receive from buf : " << QString(recvBuf);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "sn: " << QString(buf.sn);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "pname: " << QString(buf.name);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_port: " << buf.port10;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "ip: " << buf.ip;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_status: " << buf.statusCode;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_connectMode: " << buf.field20;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_bindStatus: " << buf.field21;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_vid: " << buf.field18;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_pid: " << buf.field1a;
#line 487 "../source/httplib/orcaMulticast.cpp"
    qDebug() << __func__ << __LINE__ << "version: " << QString(buf.version);

    int sent = sendto(sock, &buf, sizeof(buf), 0, reinterpret_cast<struct sockaddr *>(&addr), len);
    if (sent < 0) {
        qDebug() << "sendto error: " << QString(strerror(errno));
        ret = sent;
        return ret;
    }
    return ret;
}
