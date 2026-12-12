#include <stdint.h>
#include <pthread.h>
#include <string>

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x24];
    void lock();
    void unlock();
};
}

class MqttManager {
public:
    void getMqttConnectInfo();
};

class HttpCmdManager {
public:
    void ackMsg(const std::string &a, const std::string &b,
                const std::string &c, const std::string &d,
                const std::string &e);
};

class AppClient {
public:
    uint8_t pad0[0x298];
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    uint8_t pad1[0x34];
    int m_downloadProgress;             // +0x2d4
    uint8_t pad2[0x04];
    bool m_quickPost;                   // +0x2dc
    uint8_t pad3[0x27];
    pthread_mutex_t m_userInfoMutex;    // +0x304 (size 0x18 -> 0x31c)
    uint8_t pad4[0x18];
    pthread_mutex_t m_quickPostMutex;   // +0x334 (size 0x18 -> 0x34c)
    uint8_t pad5[0x34];
    pthread_mutex_t m_downloadMutex;    // +0x380 (size 0x18 -> 0x398)
    uint8_t pad6[0x6c];
    bool m_postStatusThreadExit;        // +0x404
    uint8_t pad7[0x03];
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (size 0x24 -> 0x42c)
    uint8_t pad8[0x15];
    bool m_getUserInfoRunning;          // +0x441

    void resetGetUserInfoRunning();
    void sigGetUserInfoResult(int res);
    void emitGetUserInfoResult(int res);
    void sig_DownloadUserFail();
    void emitDownloadUserFail();
    void sig_DownloadUserSuccess();
    void emitDownloadUserSuccess();
    void setPostStatusThreadExit(bool exit);
    bool getPostStatusThreadExit();
    bool getQuickPost();
    void setQuickPost(bool val);
    void tellExistOutFinished();
    void doExistOutFinished();
    void ackCmdResult(const std::string &a, const std::string &b,
                      const std::string &c, const std::string &d,
                      const std::string &e);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void emitStartCheckMd5();
    void startCheckMd5();
    void emitEndCheckMd5();
    void endCheckMd5();
    void sig_cloudDownloadProgressClose();
    void emitCloudDownloadProgressClose();
    void sig_cloudDownloadProgressValue(int val);
    void emitCloudDownloadProgressValue(int val);
    void testMqttConfigInfo();
};

// ADDRESS: FIRMWAREEXE 0x001b1110
void AppClient::resetGetUserInfoRunning()
{
    pthread_mutex_lock(&m_userInfoMutex);
    m_getUserInfoRunning = false;
    pthread_mutex_unlock(&m_userInfoMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b1130
void AppClient::emitGetUserInfoResult(int res)
{
    sigGetUserInfoResult(res);
}

// ADDRESS: FIRMWAREEXE 0x001b1134
void AppClient::emitDownloadUserFail()
{
    sig_DownloadUserFail();
}

// ADDRESS: FIRMWAREEXE 0x001b1138
void AppClient::emitDownloadUserSuccess()
{
    sig_DownloadUserSuccess();
}

// ADDRESS: FIRMWAREEXE 0x001b1164
void AppClient::setPostStatusThreadExit(bool exit)
{
    m_postStatusMutex.lock();
    m_postStatusThreadExit = exit;
    m_postStatusMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b1184
bool AppClient::getPostStatusThreadExit()
{
    m_postStatusMutex.lock();
    bool ret = m_postStatusThreadExit;
    m_postStatusMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b11ac
bool AppClient::getQuickPost()
{
    pthread_mutex_lock(&m_quickPostMutex);
    bool ret = m_quickPost;
    pthread_mutex_unlock(&m_quickPostMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b11c8
void AppClient::setQuickPost(bool val)
{
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = val;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b12dc
void AppClient::doExistOutFinished()
{
    tellExistOutFinished();
}

// ADDRESS: FIRMWAREEXE 0x001b1980
void AppClient::ackCmdResult(const std::string &a, const std::string &b,
                             const std::string &c, const std::string &d,
                             const std::string &e)
{
    if (!a.empty() && m_httpCmdManager) {
        m_httpCmdManager->ackMsg(a, b, c, d, e);
    }
}

// ADDRESS: FIRMWAREEXE 0x001b19dc
void AppClient::setCurrentDownloadProgress(int val)
{
    pthread_mutex_lock(&m_downloadMutex);
    m_downloadProgress = val;
    pthread_mutex_unlock(&m_downloadMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b19fc
void AppClient::getCurrentDownloadProgress(int &val)
{
    pthread_mutex_lock(&m_downloadMutex);
    val = m_downloadProgress;
    pthread_mutex_unlock(&m_downloadMutex);
}

// ADDRESS: FIRMWAREEXE 0x001b1a1c
void AppClient::startCheckMd5()
{
    emitStartCheckMd5();
}

// ADDRESS: FIRMWAREEXE 0x001b1a20
void AppClient::endCheckMd5()
{
    emitEndCheckMd5();
}

// ADDRESS: FIRMWAREEXE 0x001b1af8
void AppClient::emitCloudDownloadProgressClose()
{
    sig_cloudDownloadProgressClose();
}

// ADDRESS: FIRMWAREEXE 0x001b1afc
void AppClient::emitCloudDownloadProgressValue(int val)
{
    sig_cloudDownloadProgressValue(val);
}

// ADDRESS: FIRMWAREEXE 0x001b2a80
void AppClient::testMqttConfigInfo()
{
    if (m_mqttManager) {
        m_mqttManager->getMqttConnectInfo();
    }
}
