#include <stdint.h>

class QWidgetBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // vtable offset +0x34 (slot 13)
};

class ShowFileList : public QWidgetBase {
public:
    void showWidget();
};

// ADDRESS: FIRMWAREEXE 0x00067be4
void ShowFileList::showWidget()
{
    setVisible(true);
}

class Settings {
public:
    uint8_t pad0[0x1f0];
    bool m_flag; // +0x1f0

    void initSettingMaualWidget();
    void initSettingNetworkWidget();
};

// ADDRESS: FIRMWAREEXE 0x000756c8
void Settings::initSettingMaualWidget()
{
    m_flag = false;
}

// ADDRESS: FIRMWAREEXE 0x000756d0
void Settings::initSettingNetworkWidget()
{
    m_flag = false;
}

class Filament {
public:
    uint8_t pad0[0x18];
    bool m_operationFilament; // +0x18

    void setOperationFilament(bool op);
};

// ADDRESS: FIRMWAREEXE 0x0008b490
void Filament::setOperationFilament(bool op)
{
    m_operationFilament = op;
}

struct Ui_MoreInfo {
    uint8_t pad0[0x1b0];
    QWidgetBase *widget; // +0x1b0
};

class MoreInfo {
public:
    uint8_t pad0[0x14];
    Ui_MoreInfo *ui; // +0x14

    void slot_pidComplete();
};

// ADDRESS: FIRMWAREEXE 0x00090afc
void MoreInfo::slot_pidComplete()
{
    ui->widget->setVisible(true);
}

class Serial {
public:
    uint8_t pad0[0xa8];
    int m_shutDown; // +0xa8

    void setShutDown(bool flag);
};

// ADDRESS: FIRMWAREEXE 0x000b2ea4
void Serial::setShutDown(bool flag)
{
    m_shutDown = flag;
}

class Config {
public:
    uint8_t pad0[0x2a8];
    uint8_t m_updateConfig[4]; // +0x2a8

    void *getUpdateConfig();
};

// ADDRESS: FIRMWAREEXE 0x000ecba0
void *Config::getUpdateConfig()
{
    return &m_updateConfig;
}

class GetConfigFile {
public:
    void *m_configFile; // +0x00

    void *configFile();
};

// ADDRESS: FIRMWAREEXE 0x000f8374
void *GetConfigFile::configFile()
{
    return m_configFile;
}

struct Ui_Print {
    uint8_t pad0[0x140];
    QWidgetBase *widget; // +0x140
};

class Print {
public:
    uint8_t pad0[0x2c];
    Ui_Print *ui;       // +0x2c
    uint8_t pad1[0xd0];
    int m_progressValue;// +0x100

    int getProgressValue();
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001305a8
int Print::getProgressValue()
{
    return m_progressValue;
}

// ADDRESS: FIRMWAREEXE 0x00131458
void Print::on_back_clicked()
{
    ui->widget->setVisible(false);
}

class FanRunInfo {
public:
    bool b0;
    bool b1;
    bool b2;
    bool b3;
    bool b4;
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool b10;
    bool b11;

    void initFanInfo();
};

// ADDRESS: FIRMWAREEXE 0x00184b8c
void FanRunInfo::initFanInfo()
{
    b2 = false;
    b3 = false;
    b0 = false;
    b1 = false;
    b5 = false;
    b8 = false;
    b9 = false;
    b6 = false;
    b7 = false;
    b11 = false;
}

struct Ui_QrencodeApp {
    uint8_t pad0[0x14];
    QWidgetBase *widget; // +0x14
};

class QrencodeApp {
public:
    uint8_t pad0[0x14];
    Ui_QrencodeApp *ui; // +0x14

    void registerTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x001aa7fc
void QrencodeApp::registerTimeOut()
{
    ui->widget->setVisible(true);
}

class AppClient {
public:
    uint8_t pad0[0x3ec];
    bool m_localFileUpdateStatus; // +0x3ec
    uint8_t pad1[0x53];
    bool m_appConnection;         // +0x440

    bool getAppConnection();
    void setLocalFileUpdateStatus(bool status);
};

// ADDRESS: FIRMWAREEXE 0x001b1108
bool AppClient::getAppConnection()
{
    return m_appConnection;
}

// ADDRESS: FIRMWAREEXE 0x001b19d4
void AppClient::setLocalFileUpdateStatus(bool status)
{
    m_localFileUpdateStatus = status;
}

class InputCamera {
public:
    uint8_t pad0[0x344];
    int m_cameraCaptureWaitTime; // +0x344

    int setCameraCaptureWaitTime(int time);
    int getCameraCaptureWaitTime();
};

// ADDRESS: FIRMWAREEXE 0x0021dec8
int InputCamera::setCameraCaptureWaitTime(int time)
{
    m_cameraCaptureWaitTime = time;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021ded0
int InputCamera::getCameraCaptureWaitTime()
{
    return m_cameraCaptureWaitTime;
}

class OutputHttp {
public:
    uint8_t pad0[0x1c];
    void *m_userBufferInfo; // +0x1c

    void *getUserBufferInfo();
};

// ADDRESS: FIRMWAREEXE 0x0022be2c
void *OutputHttp::getUserBufferInfo()
{
    return m_userBufferInfo;
}

struct Ui_GuiderQrencode {
    uint8_t pad0[0x10];
    QWidgetBase *widget; // +0x10
};

class GuiderQrencode {
public:
    uint8_t pad0[0x14];
    Ui_GuiderQrencode *ui; // +0x14

    void registerTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x0023f360
void GuiderQrencode::registerTimeOut()
{
    ui->widget->setVisible(true);
}
