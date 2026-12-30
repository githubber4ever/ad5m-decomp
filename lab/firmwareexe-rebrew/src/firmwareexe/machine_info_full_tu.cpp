#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_mi_full() { return __func__; }

extern QString resPath;
extern void *pthreadCopyLogfiles(void *);
extern void *pthreadUploadLogs(void *);

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ARABIC = 7,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
    void setRightFilamentDetect(bool on);
};

class Config {
public:
    bool getRightFilamentDetect();
    void setRightFilamentDetect(bool on);
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    void setPrinterLocalName(const std::string &name);
    std::string getPrinterSerialNumber();
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class UpdateManager;

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_bUsbExist;
    uint8_t pad_1aa[0x2e4 - 0x1aa];
    UpdateManager *m_updateManager;
    void setPrinterName();
    QString getMainNetworkIp();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class Language : public QDialog {
public:
    static Language *instLanguage;
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
};

namespace ffupserver {
struct PackageInfo {
    uint32_t word0;
    int flag;
    uint32_t words[6];
};
struct PackageUpdateInfo {
    uint32_t status;
    std::string a;
    std::string b;
    std::vector<PackageInfo> packages;
    ~PackageUpdateInfo();
};
}

class UpdateManager {
public:
    bool getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    uint8_t pad_14[0x30 - sizeof(QDialog)];
    UpdateMainDialog(bool a, bool b, QWidget *parent = 0);
};

class Ui_MachineInfo {
public:
    QWidget *widgetTwo;
    QWidget *page2;
    QWidget *soundWidget;
    QPushButton *btnSound;
    QToolButton *btnSoundSwitch;
    QWidget *filamentWidget;
    QPushButton *btnFilament;
    QToolButton *btnFilamentSwitch;
    QWidget *powerWidget;
    QPushButton *btnPower;
    QToolButton *btnPowerSwitch;
    QWidget *languageWidget;
    QPushButton *btnLanguage;
    QPushButton *btnLanguageIcon;
    QPushButton *btnLanguage2;
    QWidget *lcdWidget;
    QPushButton *btnLcd;
    QToolButton *btnLcdSwitch;
    QWidget *AdmResetWidget;
    QPushButton *btnAdmReset;
    QPushButton *btnAdmResetIcon;
    QWidget *page1;
    QWidget *nameWidget;
    union {
        QPushButton *btnName;
        QLabel *labelName;
    };
    QPushButton *btnNameIcon;
    QPushButton *btnName2;
    QWidget *updateWidget;
    QPushButton *btnUpdate;
    QPushButton *btnUpdateIcon;
    QPushButton *btnUpdate2;
    QWidget *accountWidget;
    QPushButton *btnAccount;
    QPushButton *btnAccountIcon;
    QWidget *localWidget;
    QPushButton *btnLocal;
    QPushButton *btnLocalIcon;
    QPushButton *btnLocal2;
    QWidget *extruderTypeWidget;
    QPushButton *btnExtruderType;
    QPushButton *btnExtruderTypeIcon;
    QPushButton *btnExtruderType2;
    QPushButton *back;
    QWidget *title_2;
    QToolButton *left;
    QToolButton *right;
    QToolButton *labelPage;
    QWidget *page3;
    QWidget *resetWidget;
    QPushButton *btnReset;
    QPushButton *btnResetIcon;
    QWidget *saletWidget;
    QPushButton *btnSale;
    QPushButton *btnSaletIcon;
    QWidget *maintainWidget;
    QPushButton *btnMaintain;
    QPushButton *btnMaintainIcon;
    QWidget *licenseWidget;
    QPushButton *btnLicense;
    QPushButton *btnLicenseIcon;
    QWidget *logWidget;
    QPushButton *btnLogs;
    QPushButton *btnLogsIcon;
    QWidget *page4;
    QWidget *weightWidget;
    QPushButton *btnWeight;
    QPushButton *btnWeightIcon;
    QWidget *uploadWidget;
    QPushButton *btnUpload;
    QPushButton *btnUploadIcon;
    void setupUi(QDialog *w);
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    static QTranslator *translator;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_MachineInfo *ui;     // +0x14
    SerialObject *m_serial; // +0x18
    QTimer *m_backTimer;    // +0x1c

    explicit MachineInfo(QWidget *parent = 0);
    virtual ~MachineInfo();
    void initWidget();
    void translationLabel();
    void updatePrinterName();
    void on_btnUpdate_clicked();
    void deleteLogFile(QString path);
    void on_btnFilament_clicked();
    void on_btnSale_clicked();
    void on_btnUpload_clicked();
    QString getMediaLogCount();
    void chooseLanguage(Language_Type type);
    void on_btnLogs_clicked();
    void receiveData(QString data);
    void receiveLocal(QString data);
    bool pingCheckNetwork(std::string cmd);
};

MachineInfo *MachineInfo::instMachineInfo = 0;

// Stock VA order:
// 1. 0x0019bf70 updatePrinterName
void MachineInfo::updatePrinterName() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName());
    QString elided;
    {
        QString tmp;
        elided = tmp;
    }
    elided = ui->labelName->fontMetrics().elidedText(name, Qt::ElideRight, ui->labelName->width());
    ui->labelName->setText(elided);
}

// 2. 0x0019c644 on_btnUpdate_clicked (448 B)
// ADDRESS: FIRMWAREEXE 0x0019c644
// SYMBOL: _ZN11MachineInfo20on_btnUpdate_clickedEv
void MachineInfo::on_btnUpdate_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (UpdateMainDialog::instUpdateMainDialog != 0) {
        return;
    }
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);
    bool hasFlag = false;
    if (info.packages.size() > 0) {
        for (size_t i = 0; info.packages.size() > i; ++i) {
            if (info.packages.at(i).flag == 1) {
                hasFlag = true;
            }
        }
    }
    UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(false, hasFlag, 0);
    UpdateMainDialog::instUpdateMainDialog->show();
}

// 3. 0x0019ca58 deleteLogFile
void MachineInfo::deleteLogFile(QString path) {
    QDir dir(path);
    if (!dir.exists() || dir.count() == 0) {
        return;
    }
    QString cmd = "rm " + path;
    system(cmd.toStdString().c_str());
}

// 4. 0x0019e93c on_btnFilament_clicked
void MachineInfo::on_btnFilament_clicked() {
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(true);
        m_serial->setRightFilamentDetect(true);
    }
}

// 5. 0x0019edcc on_btnSale_clicked
void MachineInfo::on_btnSale_clicked() {
    if (ConfirmDialog::instConfirmDialog != 0) {
        return;
    }
    QString msg = tr("FlashForge after-sales Email:\nsupport@flashforge.com");
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_NONE, QString(msg), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->show();
}

// 6. 0x0019fde0 MachineInfo::MachineInfo(QWidget*) (800 B)
MachineInfo::MachineInfo(QWidget *parent)
    : QDialog(parent),
      ui(new Ui_MachineInfo)
{
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instMachineInfo = this;
    m_serial = SerialObject::getInstance("", 202);
    m_backTimer = new QTimer(0);
    m_backTimer->stop();
    connect(m_backTimer, SIGNAL(timeout()), this, SLOT(slot_debug()));
    initWidget();
    connect(this, SIGNAL(translationLabel()), this, SLOT(doTranslationLabel()));
    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    connect(this, SIGNAL(sig_uploadFailed()), this, SLOT(slot_uploadFailed()));
    connect(this, SIGNAL(sig_uploadSuccessful()), this, SLOT(slot_uploadSuccessful()));
    if (Print::instPrint != 0) {
        connect(this, SIGNAL(translationLabel()), Print::instPrint, SLOT(doTranslationLabel()));
    }
    resize(720, 430);
    ui->left->setEnabled(false);
    ui->labelPage->setText("1/2");
    ui->right->setEnabled(true);
    ui->page1->move(20, 65);
    ui->page2->move(370, 65);
    ui->page1->show();
    ui->page2->show();
    ui->page3->hide();
    ui->page4->hide();
}

// 7. 0x001a0100 on_btnUpload_clicked (1,100 B)
void MachineInfo::on_btnUpload_clicked() {
    if (MainWindow::instMainWindow->getMainNetworkIp().trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tr("Please connect to\nthe network"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, tr("Please connect to\nthe network"), tr("Ok"), NULL);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Uploading logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Uploading logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadUploadLogs, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __func__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// 8. 0x001a054c getMediaLogCount (1,044 B)
QString MachineInfo::getMediaLogCount() {
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineType = "Adventurer5MPro";
    QString cmd = "ls /media/" + machineType + "-" + sn + "-log-*.zip | wc -l";
    FILE *fp = popen(cmd.toStdString().c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return "0";
    }
    char buf[10] = {0};
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);
    qDebug() << "/media log count:" << QString(buf).trimmed();
    return QString(buf).trimmed();
}

// 9. 0x001a0960 chooseLanguage (1,454 B)
void MachineInfo::chooseLanguage(Language_Type type) {
    QString lang;
    switch (type) {
    case LANG_ENGLISH: lang = "english"; break;
    case LANG_CHINESE: lang = "chinese-cn"; break;
    case LANG_GERMAN: lang = "german"; break;
    case LANG_KOREAN: lang = "korean"; break;
    case LANG_JAPANESE: lang = "japanese"; break;
    case LANG_FRENCH: lang = "french"; break;
    case LANG_SPANISH: lang = "spanish"; break;
    case LANG_ITALIANO: lang = "italiano"; break;
    case LANG_PORTUGUESE: lang = "portuguese"; break;
    case LANG_TURKISH: lang = "turkish"; break;
    case LANG_RUSSIAN: lang = "russian"; break;
    case LANG_CHINESE_TRA: lang = "chinese-tra"; break;
    case LANG_POLISH: lang = "polish"; break;
    default: break;
    }
    getConfigFile()->configFile()->setPrinterLanguage(lang.toStdString());
    QString qmFilename = ":/res/language/firmware_" + lang + ".qm";
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "qmFilename=" << qmFilename;
    if (translator->load(qmFilename)) {
        QCoreApplication::installTranslator(translator);
        translationLabel();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            MachineInfo::tr("Language initialization failed.\nPlease try again!"),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
    disconnect(Language::instLanguage,
               SIGNAL(confirmLanguage(Language_Type)),
               this,
               SLOT(chooseLanguage(Language_Type)));
    initWidget();
}

// 10. 0x001a0f10 ~MachineInfo
MachineInfo::~MachineInfo() {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    instMachineInfo = 0;
    delete ui;
}

// 11. 0x001a10b4 receiveLocal
void MachineInfo::receiveLocal(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterLocalName(data.trimmed().toStdString());
    initWidget();
}

// 12. 0x001a133c receiveData
void MachineInfo::receiveData(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterName(data.trimmed().toStdString());
    MainWindow::instMainWindow->setPrinterName();
    initWidget();
}

// 13. 0x001a15a8 on_btnLogs_clicked (1,130 B)
void MachineInfo::on_btnLogs_clicked() {
    if (!MainWindow::instMainWindow->m_bUsbExist) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, tr("Please insert USB Disk !"), tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadCopyLogfiles, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// 14. 0x001a1a14 pingCheckNetwork (1,112 B)
bool MachineInfo::pingCheckNetwork(std::string cmd) {
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }
    char buff[2048];
    memset(buff, 0, sizeof(buff));
    fread(buff, 1, sizeof(buff), fp);
    pclose(fp);
    qDebug() << "buff:" << QString(buff);
    QRegExp rx("(\\d+)(% packet loss)");
    if (rx.indexIn(buff, 0) < 0) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "reg error ";
        return false;
    }
    int loss = rx.cap(1).toInt(0, 10);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "loss value: " << loss;
    return loss <= 80;
}

static void __attribute__((used)) ctx_setPrinterName(QString s) {
    getConfigFile()->configFile()->setPrinterName(s.toStdString());
}
