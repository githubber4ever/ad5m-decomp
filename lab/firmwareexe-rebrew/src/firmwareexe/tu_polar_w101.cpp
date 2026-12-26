#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional>
#include <iostream>
#include <fstream>
#include <sstream>

#include <QObject>
#include <QString>
#include <QTextStream>
#include <QTimer>
#include <QMutex>
#include <QWidget>
#include <QFile>
#include <QFileInfo>

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_polar_w101_rodata_anchor() { return __func__; }

void *thread_polarSendVideo(void *arg);
void *polarUpdateStatus(void *arg);
int getNetworkMac(std::string eth, std::string &mac);

namespace ffsdk {
class FileManager {
public:
    static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb = nullptr);
};
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

class DownLoadFile {
public:
    uint8_t pad[0x54];
    DownLoadFile(long connectTimeout = 0, long timeout = 0);
    ~DownLoadFile();
    void setConnectTime(long t);
    void setTimeout(long t);
    void abortDownloadFile(bool flag);
    int downloadSaveToFile(const std::string &url, const std::string &savePath,
                           int (*progressCb)(void *, double, double, double, double), void *clientp);
    int postFormData(const std::string &s1, const std::string &s2, const std::string &s3,
                     const std::string &s4, const std::string &s5, const std::string &s6,
                     const std::string &s7, const std::string &s8, std::string s9,
                     std::string s10, char *out);
};

class Print {
public:
    static Print *instPrint;
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    void setLeftNozzleTemp(int temp);
};

class Config {
public:
    bool getCameraVideoStatus();
    std::string getPolarCloudAccount();
    std::string getPolarCloudPINCode();
    std::string getPolarCloudSerialNo();
    std::string getPrinterSerialNumber();
    void setPolarCloudSerialNo(const std::string &sn);
    void setPolarCloudStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class ConfirmDialog : public QWidget {
public:
    static ConfirmDialog *instConfirmDialog;
};

class ChangeFilament {
public:
    static ChangeFilament *instChangeFilament;
};

class SelectDialog {
public:
    static SelectDialog *instSelectDialog;
};

class MainWindow {
public:
    uint8_t pad0[0x130];
    int m_cloudState; // +0x130
    uint8_t pad1[0x5c];
    int m_polarState; // +0x190

    void setMainMachineStatus(Machine_Status status);
    int getMainMachineStatus();
    bool getNetworkConnectStatus();
    QString getMainNetworkIp();
    static MainWindow *instMainWindow;
};

struct PrintContinueConfig {
    QString status;          // +0x00
    QString file;            // +0x04
    QString s1;              // +0x08
    QString s2;              // +0x0c
    int i0;                  // +0x10
    int i1;                  // +0x14
    float i2;                // +0x18
    int speedPrinting;       // +0x1c
    int i3;                  // +0x20
    int i4;                  // +0x24
    int i5;                  // +0x28
    int i6;                  // +0x2c
    int i7;                  // +0x30
    QString sE8;             // +0x34
    QString coolLeftFan;     // +0x38
    QString coolRightFan;    // +0x3c
    QString chamberFan;      // +0x40
    QString clearFan;        // +0x44
    QString zAdjustPrinting; // +0x48
    int i8;                  // +0x4c
    QString s3;              // +0x50
    QString s4;              // +0x54
    QString s5;              // +0x58
    QString s6;              // +0x5c
    int i9;                  // +0x60
    int i10;                 // +0x64
    QString excludeObjects;  // +0x68
};

class CPowerSavingModeFile {
public:
    void getPowerSavingMode(PrintContinueConfig &cfg);
    void setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile *PowerSavingModeFile();

namespace ssio {
class message {
public:
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2,
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };
    typedef std::shared_ptr<message> ptr;
    class list {
        std::vector<message::ptr> m_vector;
    public:
        list() {}
        list(const message::ptr &msg) {
            if (msg) {
                m_vector.push_back(msg);
            }
        }
    };

    flag _flag;
    message(flag f) : _flag(f) {}
    virtual ~message() {}
    flag get_flag() const { return _flag; }
    virtual bool get_bool() const { assert(false); return false; }
    virtual int64_t get_int() const { assert(false); return 0; }
    virtual double get_double() const { assert(false); return 0.0; }
    virtual const std::string &get_string() const { assert(false); static std::string s; return s; }
    virtual const std::shared_ptr<const std::string> &get_binary() const { assert(false); static std::shared_ptr<const std::string> s; return s; }
    virtual const std::vector<ptr> &get_vector() const { assert(false); static std::vector<ptr> v; return v; }
    virtual std::vector<ptr> &get_vector() { assert(false); static std::vector<ptr> v; return v; }
    virtual const std::map<std::string, ptr> &get_map() const { assert(false); static std::map<std::string, ptr> m; return m; }
    virtual std::map<std::string, ptr> &get_map() { assert(false); static std::map<std::string, ptr> m; return m; }
};

class int_message : public message {
public:
    int64_t _v;
    int_message(int64_t v) : message(flag_integer), _v(v) {}
    virtual int64_t get_int() const { return _v; }
    virtual double get_double() const { return static_cast<double>(_v); }
    static message::ptr create(int64_t v) { return message::ptr(new int_message(v)); }
};

class double_message : public message {
public:
    double _v;
    double_message(double v) : message(flag_double), _v(v) {}
    virtual double get_double() const { return _v; }
    static message::ptr create(double v) { return message::ptr(new double_message(v)); }
};

class string_message : public message {
public:
    std::string _v;
    string_message(const std::string &v) : message(flag_string), _v(v) {}
    string_message(std::string &&v) : message(flag_string), _v(std::move(v)) {}
    virtual const std::string &get_string() const { return _v; }
    static message::ptr create(const std::string &v) { return message::ptr(new string_message(v)); }
    static message::ptr create(std::string &&v) { return message::ptr(new string_message(std::move(v))); }
};

class object_message : public message {
public:
    std::map<std::string, message::ptr> _v;
    object_message() : message(flag_object) {}
    virtual std::map<std::string, message::ptr> &get_map() { return _v; }
    virtual const std::map<std::string, message::ptr> &get_map() const { return _v; }
    static message::ptr create() { return message::ptr(new object_message()); }
};

class socket {
public:
    typedef std::function<void(const std::string &, const message::ptr &, bool, message::list &)> event_listener_aux;
    void on(const std::string &event_name, const event_listener_aux &func);
    void io_emit(const std::string &name, const message::list &msglist = message::list(), const std::function<void(const message::list &)> &ack = nullptr);
    void off_all();
    void off_error();
    void close();
};
class client {
public:
    enum close_reason {
        close_reason_normal = 0,
        close_reason_drop = 1
    };
    client();
    ~client();
    void set_fail_listener(const std::function<void()> &l);
    void set_close_listener(const std::function<void(const close_reason &)> &l);
    void set_socket_open_listener(const std::function<void(const std::string &)> &l);
    void set_socket_close_listener(const std::function<void(const std::string &)> &l);
    void set_reconnect_listener(const std::function<void(unsigned int, unsigned int)> &l);
    void connect(const std::string &uri);
    void close();
    const std::shared_ptr<ssio::socket> &socket(const std::string &nsp = "");
};
}

class PolarClient : public QObject {
    Q_OBJECT
public:
    DownLoadFile *m_downloadFile;     // +0x08
    bool m_downloadFileFlag;          // +0x0c
    std::string string_0x10;          // +0x10
    std::string string_0x14;          // +0x14
    std::string m_printerJobId;       // +0x18
    bool m_printingFlag;              // +0x1c
    uint8_t pad1d[0x03];              // +0x1d..+0x1f
    int m_currentJobState;            // +0x20
    bool m_stopFlag;                  // +0x24
    bool m_sendFlag;                  // +0x25
    bool m_cloudStarted;              // +0x26
    uint8_t pad27;                    // +0x27
    int m_downloadProgress;           // +0x28
    int m_currentPrintState;          // +0x2c
    std::string m_polarCloudAccount;  // +0x30
    std::string m_polarCloudPINCode;  // +0x34
    std::string m_polarCloudSerialNo; // +0x38
    int m_timerWord3c;                // +0x3c
    pthread_t m_statusThread;         // +0x40
    pthread_mutex_t m_videoMutex;     // +0x44
    pthread_mutex_t m_dlMutex;        // +0x5c
    pthread_mutex_t m_jobMutex;       // +0x74
    pthread_mutex_t m_mutex_8c;       // +0x8c
    std::string s_a4, s_a8, s_ac, s_b0, s_b4, s_b8; // +0xa4..+0xb8
    std::string s_bc, s_c0, s_c4, s_c8, s_cc, s_d0; // +0xbc..+0xd0
    std::string s_d4, s_d8, s_dc, s_e0, s_e4, s_e8; // +0xd4..+0xe8
    bool m_sendingVideoFlag;          // +0xec
    uint8_t pad_ed[0x03];             // +0xed..+0xef
    std::string string_0xf0;          // +0xf0
    bool m_sendingVideo;              // +0xf4
    uint8_t pad_f5[0x03];             // +0xf5..+0xf7
    QTimer *m_networkTimer;           // +0xf8
    int m_networkCheckCount;          // +0xfc
    struct ClientGroup {              // +0x100 sizeof 0x10
        QMutex m_clientMutex;         // +0x100
        std::shared_ptr<ssio::socket> m_socket; // +0x104/+0x108
        ssio::client *m_clientObject; // +0x10c
    } m_client;                       // +0x100..+0x110

    PolarClient();
    virtual ~PolarClient();

    void setSendingVideoFlag(bool flag);
    bool getSendingVideoFlag();
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void setPrintingFlag(bool flag);
    void setPolarPrinterJobId(std::string jobId);
    void getUrl(std::string type);
    void registerDevice();
    void hello(std::string sig);
    void statusUpdate();

    std::string readFileIntoString(char *filename);
    void polarCloudStart();
    void emitCloudErrorDialogShow(QString title, QString msg);
    void emitCloudDownloadProgressShow(QString title, QString msg);
    void func_emit_cloudPrint(QString file);
    void file_download_completed(QString gcodeFile);
    void slot_connect_cloud();
    void cancelStatusUpdate();
    void polarCloudStop();
    void handleCmdRegisterResponse(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdResume(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdTemperature(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdDelete(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdUnregisterResponse(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void sendCameraVideo();
    void handleCmdGetUrlResponse(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void unregister();
    void OnFailed();
    void OnReconnecting();
    void OnReconnected();
    void OnClosed(const ssio::client::close_reason &reason);
    void OnSocketOpened(const std::string &nsp);
    void slot_reconnect();
    void OnSocketClosed(const std::string &nsp);
    void handleCmdHelloResponse(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void sendPolarCameraVideo(QString path);
    void getIPAndMAC(QString &ip, QString &mac);
    void execOut(QString &cmd, QString &out);
    void handleCmdWelcome(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void slot_checkNetwork();
    void emitCloudDownloadProgressClose();
    int sendPrintingStatus(QString status);
    int sendIdleStatus();
    void handleCmdPrint(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdCancel(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void handleCmdPause(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void OnNewMessage(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp);
    void polarPictureUpdate();

signals:
    void sig_Register_success();
    void sig_start_Register(QString _t1);
    void sig_conneted_polarcloud();
    void sig_error_close_polarcloud();
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_emitShotPic();
    void sig_reconnect();
};

static_assert(offsetof(PolarClient, m_statusThread) == 0x40, "m_statusThread");
static_assert(offsetof(PolarClient, m_videoMutex) == 0x44, "m_videoMutex");
static_assert(offsetof(PolarClient, m_sendingVideoFlag) == 0xec, "m_sendingVideoFlag");
static_assert(offsetof(PolarClient, m_sendingVideo) == 0xf4, "m_sendingVideo");
static_assert(offsetof(PolarClient, m_networkTimer) == 0xf8, "m_networkTimer");
static_assert(offsetof(PolarClient, m_client.m_clientMutex) == 0x100, "m_clientMutex");
static_assert(offsetof(PolarClient, m_client.m_clientObject) == 0x10c, "m_clientObject");
static_assert(sizeof(PolarClient) == 0x110, "PolarClient size");


// ADDRESS: FIRMWAREEXE 0x00160fa4
// SYMBOL: _ZN11PolarClient25handleCmdRegisterResponseERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
void PolarClient::handleCmdRegisterResponse(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp)
{
    (void)name;
    (void)isAck;
    (void)ack_resp;
    std::string status = data->get_map()["status"]->get_string();
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 568 << "status=" << QString::fromStdString(status);
    if (status == "SUCCESS") {
        m_polarCloudSerialNo = data->get_map()["serialNumber"]->get_string();
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 573 << "serialNumber=" << QString::fromStdString(m_polarCloudSerialNo);
        if (m_polarCloudSerialNo.size() == 8 && m_polarCloudSerialNo.substr(0, 2) == "FF") {
            getConfigFile()->configFile()->setPolarCloudSerialNo(m_polarCloudSerialNo);
        }
        m_client.m_clientObject->close();
    } else {
        auto it = data->get_map().find("reason");
        if (it != data->get_map().end()) {
            std::string reason = data->get_map()["reason"]->get_string();
            qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 585 << "reason=" << QString::fromStdString(reason);
            if (reason == "EMAIL_PIN_ERROR") {
                emitCloudErrorDialogShow("", tr("The supplied e-mail or PIN\ndoes not match an existing\nPolar Cloud account or PIN."));
            } else if (reason == "FORBIDDEN") {
                emitCloudErrorDialogShow("", tr("Printer already exists with\nthe MAC and it is not owned\nby the supplied account.") + tr("\nPlease remove the printer on cloud\nthen try again."));
            } else if (reason == "MFG_MISSING") {
                emitCloudErrorDialogShow("", tr("The register command from the\nprinter is missing the required\nmfg field."));
            } else if (reason == "MFG_UNKNOWN") {
                emitCloudErrorDialogShow("", tr("The mfg field in the register\ncommand specifies an unrecognized\nmanufacture."));
            } else if (reason == "SERVER_ERROR") {
                emitCloudErrorDialogShow("", tr("A server error of some sort\nhas occurred; try again in a bit."));
            } else {
                emitCloudErrorDialogShow("", QString::fromStdString(reason));
            }
        } else {
            emitCloudErrorDialogShow("", tr("\"reason\" field is none."));
        }
        emit sig_error_close_polarcloud();
        m_cloudStarted = false;
        getConfigFile()->configFile()->setPolarCloudStatus(false);
        MainWindow::instMainWindow->m_cloudState = 0;
        m_client.m_clientObject->close();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00165ee4
// UNPROMOTED_SYMBOL: _ZN11PolarClient14registerDeviceEv
void PolarClient::registerDevice()
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 1345 << "email=" << QString::fromStdString(m_polarCloudAccount) << "pin=" << QString::fromStdString(m_polarCloudPINCode);
    ssio::message::ptr msg = ssio::object_message::create();
    msg->get_map().insert(std::make_pair("mfg", ssio::string_message::create(std::string("ff"))));
    msg->get_map().insert(std::make_pair("email", ssio::string_message::create(m_polarCloudAccount)));
    msg->get_map().insert(std::make_pair("pin", ssio::string_message::create(m_polarCloudPINCode)));
    msg->get_map().insert(std::make_pair("publicKey", ssio::string_message::create(readFileIntoString((char *)"/opt/key.pub"))));
    std::string mfgSn = getConfigFile()->configFile()->getPrinterSerialNumber();
    msg->get_map().insert(std::make_pair("mfgSn", ssio::string_message::create(mfgSn)));
    ssio::message::ptr myInfo = ssio::object_message::create();
    std::string mac;
    getNetworkMac("eth0", mac);
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 1363 << "MAC:" << QString::fromStdString(mac);
    myInfo->get_map()["MAC"] = ssio::string_message::create(mac);
    msg->get_map().insert(std::make_pair("myInfo", myInfo));
    m_client.m_clientObject->socket()->io_emit("register", msg);
}


struct ThreadDownloadFileArg {
    PolarClient *client;
    std::string url;
    std::string filePath;
};

static void *threadDownloadFile(void *arg);
static ThreadDownloadFileArg s_downloadArg;

// UNPROMOTED: FIRMWAREEXE 0x00168da4
// UNPROMOTED_SYMBOL: _ZN11PolarClient14handleCmdPrintERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
void PolarClient::handleCmdPrint(const std::string &name, const std::shared_ptr<ssio::message> &data, bool isAck, ssio::message::list &ack_resp)
{
    (void)name;
    (void)isAck;
    (void)ack_resp;
    int machineStatus = MainWindow::instMainWindow->getMainMachineStatus();
    if (machineStatus != 0 && machineStatus != 16) {
        return;
    }
    std::string serialNumber = data->get_map()["serialNumber"]->get_string();
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 693 << "serialNumber=" << QString::fromStdString(serialNumber);
    if (serialNumber == m_polarCloudSerialNo) {
        MainWindow::instMainWindow->m_cloudState = 3;
    }
    MainWindow::instMainWindow->m_polarState = 3;
    statusUpdate();
    auto itJobId = data->get_map().find("jobId");
    if (itJobId != data->get_map().end()) {
        {
            std::string jobId = data->get_map()["jobId"]->get_string();
            setPolarPrinterJobId(jobId);
            qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 707 << "jobId=" << QString::fromStdString(jobId);
        }
        auto itJobName = data->get_map().find("jobName");
        if (itJobName != data->get_map().end()) {
            string_0x14 = data->get_map()["jobName"]->get_string();
            qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 717 << "jobName=" << QString::fromStdString(string_0x14);
            auto itGcode = data->get_map().find("gcodeFile");
            if (itGcode != data->get_map().end()) {
                string_0x10 = data->get_map()["gcodeFile"]->get_string();
                qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 728 << "gcodeFile=" << QString::fromStdString(string_0x10);
                m_downloadProgress = 0;
                emitCloudDownloadProgressShow(QString::fromStdString(string_0x14), tr("Cloud tasks downloading..."));
                sleep(2);
                s_downloadArg.client = this;
                s_downloadArg.url = string_0x10;
                s_downloadArg.filePath = QString("/data").toStdString() + "/" + string_0x14;
                m_networkTimer->stop();
                m_networkCheckCount = 0;
                if (m_downloadFile == NULL) {
                    m_downloadFile = new DownLoadFile(10, 10);
                }
                m_downloadFile->setConnectTime(30);
                m_downloadFile->setTimeout(30);
                m_downloadFile->abortDownloadFile(false);
                MainWindow::instMainWindow->setMainMachineStatus((Machine_Status)1);
                pthread_attr_t attr;
                size_t stacksize;
                pthread_attr_init(&attr);
                pthread_attr_setstacksize(&attr, 4194304);
                int ret = pthread_create((pthread_t *)&m_timerWord3c, &attr, threadDownloadFile, &s_downloadArg);
                if (ret == 0) {
                    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 761 << "create pthread success. will check network timer";
                    if (!m_networkTimer->isActive()) {
                        m_networkTimer->start();
                    }
                } else {
                    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << "create pthread error.";
                    if (m_downloadFile != NULL) {
                        delete m_downloadFile;
                        m_downloadFile = NULL;
                    }
                }
                pthread_attr_getstacksize(&attr, &stacksize);
                pthread_attr_destroy(&attr);
                qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << "pthread size: " << stacksize;
                pthread_detach((pthread_t)m_timerWord3c);
            } else {
                qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 731 << "gcodeFile field is none.";
            }
        } else {
            qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 720 << "jobName field is none.";
        }
    } else {
        qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 710 << "jobId field is none.";
    }
}

