#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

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

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QTranslator *translator;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void initWidget();
    void translationLabel();
    void on_btnUpload_clicked();
    QString getMediaLogCount();
    void chooseLanguage(Language_Type type);
    void on_btnLogs_clicked();
    bool pingCheckNetwork(std::string cmd);
};

static const char *__attribute__((used)) s_rodata_anchor_mi_tu() { return __func__; }

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
    char reserved[0x18 - sizeof(QDialog)];
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static QString tr(const char *message) { return staticMetaObject.tr(message, nullptr); }
    ConfirmDialog(Icon_Type icon, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_bUsbExist;
    QString getMainNetworkIp();
};

class Language : public QDialog {
public:
    static Language *instLanguage;
};

class Config {
public:
    std::string getPrinterSerialNumber();
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
extern void *pthreadCopyLogfiles(void *);
extern void *pthreadUploadLogs(void *);

// Draft for 0x001a0100
void MachineInfo::on_btnUpload_clicked() {
    if (MainWindow::instMainWindow->getMainNetworkIp().trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, tr("Please connect to\nthe network"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please connect to\nthe network"), tr("Ok"), NULL);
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

// Draft for 0x001a054c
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

// Draft for 0x001a0960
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
            ICON_TYPE_1,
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

// Draft for 0x001a15a8
void MachineInfo::on_btnLogs_clicked() {
    if (!MainWindow::instMainWindow->m_bUsbExist) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please insert USB Disk !"), tr("Ok"), NULL);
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

// Draft for 0x001a1a14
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
