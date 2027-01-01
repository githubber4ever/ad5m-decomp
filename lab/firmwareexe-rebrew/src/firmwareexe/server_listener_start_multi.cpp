#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

static const char *__attribute__((used)) s_rodata_anchor_smc() { return __func__; }

namespace ffsdk {
struct DeviceEvent;

class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    pthread_mutex_t *mutex();
};

class CommServer {
public:
    class CommListener {
    public:
        CommListener();
        virtual ~CommListener() {}
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };
};
} // namespace ffsdk

class Config {
public:
    std::string getPrinterName();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class OrcaMulticast {
public:
    void setPrinterName(const std::string &name);
    int start(const std::string &device, const std::string &arg);
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint32_t m_listenerWord0c;      // +0x0c
    uint32_t m_listenerWord10;      // +0x10
    union {
        const char *m_statusNames[27]; // +0x14..+0x7f
        struct {
            const char *m_statusNamesPad[26];
            bool m_multicastCntStatus; // +0x7c
        };
    };
    OrcaMulticast *m_multicast;     // +0x80
    std::string m_printerName;      // +0x84
    std::string m_device;           // +0x88
    uint32_t m_word8c;              // +0x8c
    int64_t m_fileSize;             // +0x90..+0x97
    int64_t m_recvSize;             // +0x98..+0x9f
    int64_t m_totalSize;            // +0xa0..+0xa7
    QFile m_tofile;                 // +0xa8..+0xaf
    int m_sendFileCount;            // +0xb0
    QTimer *m_checkSendFileTimer;   // +0xb4
    QTimer *m_checkHeartBeatTimer;  // +0xb8
    int m_heatBeatValue;            // +0xbc
    int m_heatBeatLastValue;        // +0xc0
    int m_heatBeatRepeatCount;      // +0xc4
    ffsdk::Mutex m_heatBeatMutex;   // +0xc8..+0xdf
    ffsdk::Mutex m_multicastMutex;  // +0xe0..+0xf7

    void setMulticaseCntStatus(bool status) {
        m_multicastMutex.lock();
        m_multicastCntStatus = status;
        m_multicastMutex.unlock();
    }
    bool getMulticaseCntStatus() {
        m_multicastMutex.lock();
        bool ret = m_multicastCntStatus;
        m_multicastMutex.unlock();
        return ret;
    }

    void startMultiCase(std::string dev);
};

// Draft for 0x000ff54c (_ZN14ServerListener14startMultiCaseESs)
void ServerListener::startMultiCase(std::string dev)
{
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "getMulticaseCntStatus : " << (getMulticaseCntStatus() ? "true" : "false");
    if (getMulticaseCntStatus()) {
        return;
    }
    qCritical() << "====" << "../source/common/ServerListener.cpp" << __func__ << "Device:" << QString().fromStdString(dev);
    m_printerName = getConfigFile()->configFile()->getPrinterName();
    m_multicast->setPrinterName(m_printerName);
    if (dev != std::string("none")) {
        m_device = dev;
    }
    int ret = m_multicast->start(m_device, "");
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "ret : " << ret;
    setMulticaseCntStatus(true);
}
