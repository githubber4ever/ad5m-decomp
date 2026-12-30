// AppClient::AppClient (0x001b54a4, 2894 B)
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

#include <atomic>
#include <cstdint>
#include <iostream>
#include <pthread.h>
#include <string>

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    ~Value();
};
} // namespace Json

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
    ~AppPrintingInfo();
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo;
    bool b104;
    bool b105;
    ~AppPostStatus();
};

struct AppDownloadInfo {
    std::string s_0, s_1, s_2, s_3, s_4;
    ~AppDownloadInfo();
};

struct AppDelayVideoInfo {
    std::string jobID, authToken, deviceId, s_3, s_4;
    ~AppDelayVideoInfo();
};

struct AppLocalIDInfo {
    std::string s_0, s_1, s_2, s_3;
    ~AppLocalIDInfo();
};

struct OssUploadInfo {
    std::string s_0, s_1, s_2, s_3;
    ~OssUploadInfo();
};

struct NimRegInfo {
    std::string a, b;
    int64_t id;
    std::string c, d, e;
    ~NimRegInfo();
};

struct MqttMgrRegInfo {
    std::string server, sn, mqttPassword, mqttName, gTopic, pTopic, deviceId;
    std::string s_7, s_8, s_9;
    ~MqttMgrRegInfo();
};

class NimManager : public QObject {
    uint8_t pad[0x38 - sizeof(QObject)];
public:
    NimManager();
};

class MqttManager : public QObject {
    uint8_t pad[0x44 - sizeof(QObject)];
public:
    MqttManager(QObject *parent = 0);
    ~MqttManager();
    static MqttManager &getInstance()
    {
        static MqttManager instance(0);
        return instance;
    }
};

class HttpCmdManager : public QObject {
    uint8_t pad[0x58 - sizeof(QObject)];
public:
    HttpCmdManager(QObject *parent = 0);
};

class GlobalDomainManager : public QObject {
    uint8_t pad[0x60 - sizeof(QObject)];
public:
    GlobalDomainManager(QObject *parent = 0);
    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
};

class AppNetworkManager {
    uint8_t pad[0x20];
public:
    AppNetworkManager(long retryCount);
};

class AppClient : public QObject {
public:
    bool m_isCnt;                       // +0x008
    AppRegInfo m_appRegInfo;            // +0x010
    AppPostStatus m_appPostStatus;      // +0x090
    AppDownloadInfo m_downloadInfo;     // +0x198
    uint32_t m_pad1ac;                  // +0x1ac
    AppPrintingInfo m_printingInfo;     // +0x1b0
    AppDelayVideoInfo m_delayVideoInfo; // +0x204
    AppLocalIDInfo m_localIdInfo;       // +0x218
    OssUploadInfo m_ossUploadInfo;      // +0x228
    ffsdk::Mutex m_mutex238;            // +0x238
    ffsdk::Mutex m_mutex250;            // +0x250
    bool m_b268;                        // +0x268
    bool m_b269;                        // +0x269
    bool m_b26a;                        // +0x26a
    bool m_b26b;                        // +0x26b
    std::atomic<bool> m_b26c;           // +0x26c
    std::atomic<bool> m_b26d;           // +0x26d
    NimManager *m_nimManager;           // +0x270
    uint32_t m_pad274;                  // +0x274
    NimRegInfo m_nimRegInfo;            // +0x278 (0x20 B)
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    MqttMgrRegInfo m_mqttRegInfo;       // +0x2a0
    std::string m_s2c8;                 // +0x2c8
    std::string m_s2cc;                 // +0x2cc
    int m_i2d0;                         // +0x2d0
    uint32_t m_pad2d4[3];               // +0x2d4..+0x2df
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_mutex2e4;         // +0x2e4
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    int m_i300;                         // +0x300
    pthread_mutex_t m_mutex304;         // +0x304
    pthread_mutex_t m_mutex31c;         // +0x31c
    pthread_mutex_t m_mutex334;         // +0x334
    ffsdk::Mutex m_mutex34c;            // +0x34c
    ffsdk::Mutex m_mutex364;            // +0x364
    SerialObject *m_serial;             // +0x37c
    pthread_mutex_t m_mutex380;         // +0x380
    ffsdk::Mutex m_mutex398;            // +0x398
    ffsdk::Mutex m_mutex3b0;            // +0x3b0
    std::string m_s3c8;                 // +0x3c8
    std::string m_s3cc;                 // +0x3cc
    std::string m_s3d0;                 // +0x3d0
    uint64_t m_u3d8;                    // +0x3d8
    QString m_q3e0;                     // +0x3e0
    std::string m_s3e4;                 // +0x3e4
    std::string m_s3e8;                 // +0x3e8
    bool m_b3ec;                        // +0x3ec
    int m_retryCount;                   // +0x3f0
    AppNetworkManager *m_netMgr;        // +0x3f4
    QTimer *m_timer;                    // +0x3f8
    int m_i3fc;                         // +0x3fc
    uint32_t m_pad400;                  // +0x400
    bool m_b404;                        // +0x404
    ffsdk::Mutex m_mutex408;            // +0x408
    std::string m_s420;                 // +0x420
    std::string m_s424;                 // +0x424
    Json::Value m_json428;              // +0x428
    bool m_b440;                        // +0x440
    bool m_b441;                        // +0x441

    AppClient(const AppRegInfo &info, const std::string &url, int retryCount);
    void initData();
};

// ADDRESS: FIRMWAREEXE 0x001b54a4
// SYMBOL: _ZN9AppClientC2ERK10AppRegInfoRKSsi
AppClient::AppClient(const AppRegInfo &info, const std::string &url, int retryCount)
    : QObject(0),
      m_appRegInfo(info),
      m_baseUrl(url),
      m_retryCount(retryCount),
      m_json428(Json::nullValue)
{
    qCritical() << "../source/app/appClient.cpp" << "AppClient" << " cloudseverurl " << QString::fromStdString(m_baseUrl);
    std::cout << "appclient url = " << m_baseUrl << std::endl;
    m_i300 = 0;
    m_b3ec = true;
    m_isCnt = false;
    m_b268 = false;
    m_b269 = false;
    m_i3fc = 0;
    m_b441 = false;
    m_b26a = false;
    m_b26b = false;
    m_b26c = false;
    m_b26d = false;
    m_b440 = false;
    m_s2c8 = "";
    m_i2d0 = 0;
    m_s2cc = "";
    m_s420 = m_appRegInfo.s10;
    m_s3d0 = "";
    m_u3d8 = 0;
    m_s3cc = "";

    pthread_mutex_init(&m_mutex304, 0);
    pthread_mutex_init(&m_mutex380, 0);
    pthread_mutex_init(&m_mutex31c, 0);
    pthread_mutex_init(&m_mutex334, 0);
    pthread_mutex_init(&m_mutex2e4, 0);

    m_serial = SerialObject::getInstance(QString(""), 202);
    m_netMgr = new AppNetworkManager(m_retryCount);
    m_domainMgr = new GlobalDomainManager(this);
    m_domainMgr->setDeviceInfo(m_appRegInfo.s10, m_appRegInfo.s18, m_appRegInfo.s30);
    connect(m_domainMgr, "2sigDomainChanged(std::string)", this, "1slotDomainChanged(std::string)");
    connect(m_domainMgr, "2sigAccountCleared()", this, "1slotAccountCleared()");

    m_mutex408.lock();
    m_b404 = false;
    m_mutex408.unlock();

    connect(this, "2sig_regSuccess()", this, "1doRegSuccess()");
    connect(this, "2emitLightControl(std::string)", this, "1doLightControl(std::string)");
    connect(this, "2emitCalibration(std::string,std::string)", this, "1doCalibration(std::string,std::string)");
    connect(this, "2emitReName(std::string)", this, "1doReName(std::string)");
    connect(this, "2emitUpdateDetail()", this, "1doNimUpdateMsg()");
    connect(this, "2emitCircleFanControl(std::string,std::string)", this, "1doCircleFanControl(std::string,std::string)");
    connect(this, "2emitTemperatureControl(int,int,int,int)", this, "1doTemperatureControl(int,int,int,int)");
    connect(this, "2emitNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)", this, "1doNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)");
    connect(this, "2emitPrintAction(std::string,std::string)", this, "1doPrintAction(std::string,std::string)");
    connect(this, "2emitPrintSetControl(float,int,int,int)", this, "1doPrintSetControl(float,int,int,int)");
    connect(this, "2emitCameraControl(std::string)", this, "1doCameraControl(std::string)");
    connect(this, "2sig_DownloadUserSuccess()", this, "1doDownloadUserSuccess()");
    connect(this, "2sig_DownloadUserFail()", this, "1doDownloadUserFail()");
    connect(this, "2emitPowerOff(std::string,int)", this, "1doPowerOff(std::string,int)");
    connect(this, "2emitChangeUserInfo(std::string,std::string)", this, "1doChangeUserInfo(std::string,std::string)");
    connect(this, "2emitRemoveFromServer()", this, "1doRemoveFromServer()");
    connect(this, "2emitLocalFileUpdate()", this, "1threadLocalFileUpdate()");
    connect(this, "2tellExistOutFinished()", this, "1slotExistOutFinished()");
    connect(this, "2emitStateControl(std::string)", this, "1doStateControl(std::string)");
    connect(this, "2emitStartCheckMd5()", this, "1doStartCheckMd5()");
    connect(this, "2emitEndCheckMd5()", this, "1doEndCheckMd5()");
    connect(this, "2emitCloudSliceTaskSame(std::string)", this, "1doCloudSliceTaskSame(std::string)");
    connect(this, "2emitCloudSliceStartDeviceRet(std::string, std::string)", this, "1doCloudSliceStartDeviceRet(std::string, std::string)");

    m_nimManager = new NimManager();
    connect(m_nimManager, "2sigNimConnected()", this, "1doNimConnected()");
    connect(m_nimManager, "2sigLogoutPre()", this, "1doNimLogoutPre()");
    connect(m_nimManager, "2sigLogouted()", this, "1doNimLogouted()");
    connect(m_nimManager, "2sigNimDisconnected()", this, "1doNimDisconnected()");
    connect(m_nimManager, "2sigUpdateMsg()", this, "1doNimUpdateMsg()");
    connect(m_nimManager, "2sigNimRecvMsg(std::string)", this, "1slotMqttMsg(std::string)");
    connect(m_nimManager, "2sigNimLoginFailed()", this, "1doNimLoginFailed()");

    m_mqttManager = &MqttManager::getInstance();
    m_httpCmdManager = new HttpCmdManager(this);

    connect(m_mqttManager, "2sigMqttConnected()", this, "1doNimConnected()");
    connect(m_mqttManager, "2sigNimRecvMsg(std::string)", this, "1slotMqttMsg(std::string)");
    connect(m_httpCmdManager, "2sigCmdMsg(std::string)", this, "1slotHttpCmdMsg(std::string)");
    connect(m_mqttManager, "2sigLogouted()", this, "1doNimLogouted()");
    connect(m_mqttManager, "2sigMqttLoginFailed()", this, "1doNimLoginFailed()");
    connect(m_mqttManager, "2sigMqttDisconnected()", this, "1doNimDisconnected()");
    connect(m_mqttManager, "2sigUpdateMsg()", this, "1doNimUpdateMsg()");
    connect(m_mqttManager, "2sigMqttConnectLost()", this, "1doConnectLost()");
    connect(m_mqttManager, "2sigSystemNoticeMsg(std::string,std::string)", this, "1slotSystemNoticeMsg(std::string,std::string)");
    connect(m_mqttManager, "2sigPrivateNoticeMsg(std::string,std::string,std::string)", this, "1slotSPrivateNoticeMsg(std::string,std::string,std::string)");

    m_timer = new QTimer(0);
    connect(m_timer, "2timeout()", this, "1slotCheckLocalPrintId()");
    initData();
}
