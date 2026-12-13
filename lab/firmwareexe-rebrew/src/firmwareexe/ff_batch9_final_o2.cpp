#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <functional>

// ============================================================
// Common stubs
// ============================================================

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
}

class QObject {
public:
    enum ConnectionType { AutoConnection = 0 };
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        ConnectionType type = AutoConnection);
};

class QTimer : public QObject {
public:
    uint8_t pad[0x10];
    QTimer(QObject *parent = 0);
    void setInterval(int msec);
    void start();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QApplication : public QObject {
public:
    QApplication(int &argc, char **argv, int version = 0x040806);
    virtual ~QApplication();
};

// TU layout: single -O2 (-std=gnu++11) batch TU; bodies in VA order
// grouped by owning class (MoreInfo cluster, Config, UpdateManager,
// GlobalApplication, CameraFacade). Original per-class TUs:
// moreInfo.cpp (MoreInfo cluster), Config/GlobalApplication/
// CameraFacade/UpdateManager each own remaining bodies in their
// batch clusters; moc bodies live in the moc TUs.

// ============================================================
// Config::initWebConsoleInfo (decl hoisted: MoreInfo bodies call
// Config getters via getConfigFile()->configFile())
// ============================================================

class Config {
public:
    uint8_t raw[0x2f0];
    void initWebConsoleInfo();
    bool getUpdateTestEnv();
    bool getEnvLock();
    bool getCameraVideoStatus();
    void setCameraVideoStatus(bool v);
};

// ADDRESS: FIRMWAREEXE 0x000ec878
// SYMBOL: _ZN6Config18initWebConsoleInfoEv
void Config::initWebConsoleInfo()
{
    reinterpret_cast<std::string *>(raw + 0x1e0)->assign("12345678901234", 14);
    reinterpret_cast<std::string *>(raw + 0x1e4)->assign("1234567890123", 13);
    reinterpret_cast<std::string *>(raw + 0x1e8)->assign("1234567890123456", 16);
    *reinterpret_cast<uint32_t *>(raw + 0x1ec) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x1f0) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x1f4) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x1f8) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x1fc) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x200) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x204) = 0;
    reinterpret_cast<std::string *>(raw + 0x20c)->assign("", 0);
    reinterpret_cast<std::string *>(raw + 0x210)->assign("", 0);
    reinterpret_cast<std::string *>(raw + 0x214)->assign("", 0);
    *reinterpret_cast<uint32_t *>(raw + 0x218) = 200;
    reinterpret_cast<std::string *>(raw + 0x21c)->assign("1234567", 7);
    *reinterpret_cast<uint32_t *>(raw + 0x208) = 0;
    *reinterpret_cast<uint32_t *>(raw + 0x220) = 0;
    reinterpret_cast<std::string *>(raw + 0x224)->assign("1234", 4);
}

// ============================================================
// MoreInfo (moreInfo.cpp cluster)
// ============================================================

class QString {
public:
    void *d;
    static void *fromAscii_helper(const char *str, int size);
    QString(const char *s) : d(fromAscii_helper(s, -1)) {}
    ~QString();
    static QString fromAscii(const char *str, int size = -1);
    QString &append(const QString &s);
};

class QWidget : public QObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void setVisible(bool visible); // +0x34
};

class QPushButton : public QWidget {
public:
    void setText(const QString &text);
    void setStyleSheet(const QString &styleSheet);
};

class QLineEdit {
public:
    QString text() const;
};

enum APIType { API_0 = 0, API_1 = 1, API_5 = 5 };

class SerialObject {
public:
    void setSaveConfig(bool v);
    int apiClientOpen();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
};

struct MoreInfoUi {
    uint8_t pad0[0x40];
    QPushButton *btnEnv;     // +0x40
    QPushButton *btnEnvLock; // +0x44
    uint8_t pad48[0x138];
    QLineEdit *z_val;        // +0x180 (ff_batch11_moreinfo.cpp Ui::MoreInfo::z_val)
    uint8_t pad184[0x2c];
    QWidget *btnPidSave;     // +0x1b0
};

class GetConfigFile {
public:
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

class MoreInfo : public QObject {
public:
    uint8_t pad0[0x0c];
    MoreInfoUi *ui;         // +0x14
    SerialObject *m_serial; // +0x18
    uint8_t pad1c[0x08];
    bool m_zStop;           // +0x24 (flashforge_ui.cpp MoreInfo::m_zStop)

    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void on_pidSave_clicked();
    void on_zStart_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008ca3c
// SYMBOL: _ZN8MoreInfo19updateEnvButtonTextEv
void MoreInfo::updateEnvButtonText()
{
    if (getConfigFile()->configFile()->getUpdateTestEnv()) {
        ui->btnEnv->setText("Test");
        ui->btnEnv->setStyleSheet("style1");
    } else {
        ui->btnEnv->setText("Prod");
        ui->btnEnv->setStyleSheet("style2");
    }
}

// ADDRESS: FIRMWAREEXE 0x0008cb00
// SYMBOL: _ZN8MoreInfo23updateEnvLockButtonTextEv
void MoreInfo::updateEnvLockButtonText()
{
    if (getConfigFile()->configFile()->getEnvLock()) {
        ui->btnEnvLock->setText("Lock");
        ui->btnEnvLock->setStyleSheet("style1");
    } else {
        ui->btnEnvLock->setText("Unlock");
        ui->btnEnvLock->setStyleSheet("style2");
    }
}

static inline QString operator+(const char *s1, const QString &s2)
{
    QString t = QString::fromAscii(s1, -1);
    t.append(s2);
    return t;
}

// ADDRESS: FIRMWAREEXE 0x0008f798
// SYMBOL: _ZN8MoreInfo17on_zStart_clickedEv
void MoreInfo::on_zStart_clicked()
{
    m_zStop = false;
    m_serial->sendGcodeCmd("G1 Z" + ui->z_val->text(), true, API_0, false, false);
    m_serial->sendGcodeCmd("M114 " + ui->z_val->text(), true, API_0, false, false);
    QTimer::singleShot(1000, this, "1slot_zDone()");
}

// ADDRESS: FIRMWAREEXE 0x00090b0c
// SYMBOL: _ZN8MoreInfo18on_pidSave_clickedEv
void MoreInfo::on_pidSave_clicked()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, API_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, API_1, false, false);
    m_serial->setSaveConfig(false);
    ui->btnPidSave->setVisible(false);
    sync();
}

// ============================================================
// UpdateManager::checkUpdateFromUpdateSever
// ============================================================

namespace ffupserver {
struct CheckParam {
    uint8_t pad[0x3c];
};
struct PackageUpdateInfo {
    uint8_t pad[0x30];
};
class UpdateServer {
public:
    int checkUpdate(const CheckParam &param, const std::function<void(const PackageUpdateInfo &)> &cb);
};
}

class UpdateManager {
public:
    uint8_t pad0[0x30];
    ffupserver::CheckParam m_checkParam; // +0x30
    int m_state;                         // +0x6c
    pthread_mutex_t m_mtx;               // +0x70
    uint8_t pad88[0x54];
    ffupserver::UpdateServer m_server;   // +0xdc

    void onCheckUpdateCallback(const ffupserver::PackageUpdateInfo &info);
    int checkUpdateFromUpdateSever();
};

// ADDRESS: FIRMWAREEXE 0x00152de0
// SYMBOL: _ZN13UpdateManager26checkUpdateFromUpdateSeverEv
int UpdateManager::checkUpdateFromUpdateSever()
{
    pthread_mutex_lock(&m_mtx);
    m_state = 0;
    pthread_mutex_unlock(&m_mtx);
    int ret = m_server.checkUpdate(
        m_checkParam,
        std::bind(&UpdateManager::onCheckUpdateCallback, this, std::placeholders::_1));
    if (ret != 0) {
        printf("checkUpdate error: %d\n", ret);
    }
    return ret;
}

// ============================================================
// GlobalApplication::GlobalApplication
// ============================================================

class GlobalApplication : public QApplication {
public:
    QTimer *m_timer;        // +0x08
    ffsdk::Mutex m_mutex;   // +0x0c

    GlobalApplication(int &argc, char **argv);
    virtual ~GlobalApplication();
};

// ADDRESS: FIRMWAREEXE 0x001a9c20
// SYMBOL: _ZN17GlobalApplicationC1ERiPPc
GlobalApplication::GlobalApplication(int &argc, char **argv)
    : QApplication(argc, argv, 0x01040806), m_mutex()
{
    m_timer = new QTimer(0);
    m_timer->setInterval(900000);
    QObject::connect(m_timer, "2timeout()", this, "1slot_timeout()", QObject::AutoConnection);
    m_timer->start();
}

// ============================================================
// CameraFacade::CameraFacade
// ============================================================

class CameraControl {
public:
    uint8_t pad[0xc8];
    CameraControl();
};

class CameraFacade : public QObject {
public:
    ffsdk::Mutex m_mtx0;    // +0x08
    ffsdk::Mutex m_mtx1;    // +0x20
    ffsdk::Mutex m_mtx2;    // +0x38
    ffsdk::Mutex m_mtx3;    // +0x50
    ffsdk::Mutex m_mtx4;    // +0x68
    ffsdk::Mutex m_mtx5;    // +0x80
    bool m_running;         // +0x98
    uint8_t pad99[0x02];
    bool m_flag9b;          // +0x9b
    CameraControl *m_ctrl;  // +0x9c

    CameraFacade();
    virtual ~CameraFacade();
    bool getCameraRunning();
};

// ADDRESS: FIRMWAREEXE 0x00230e60
// SYMBOL: _ZN12CameraFacadeC1Ev
CameraFacade::CameraFacade()
    : QObject(0), m_mtx0(), m_mtx1(), m_mtx2(), m_mtx3(), m_mtx4(), m_mtx5()
{
    m_flag9b = false;
    m_ctrl = new CameraControl();
    m_mtx4.lock();
    m_running = false;
    m_mtx4.unlock();
}
