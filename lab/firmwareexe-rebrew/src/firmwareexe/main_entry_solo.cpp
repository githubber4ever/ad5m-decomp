#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

int logFlag;

static const char *__attribute__((used)) s_main_entry_rodata_anchor() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
} // namespace mqtt

enum Icon_Type { ICON_TYPE_0 = 0, ICON_TYPE_1 = 1 };

namespace ffsdk {
class FileManager {
public:
    static int removeDir(const std::string &path, bool recursive);
};
} // namespace ffsdk

class GlobalApplication : public QApplication {
public:
    GlobalApplication(int &argc, char **argv);
    ~GlobalApplication();
    char m_pad[28]; // +0x08 QTimer*, +0x0c ffsdk::Mutex (0x18) -> 0x24 total
};

class QtLog {
public:
    static int logType;
    QtLog(const char *path, const char *prefix, int maxSize, int maxCount);
    int openLog();
    char m_state[24];
};

class PrintContinueConfig {
public:
    PrintContinueConfig();
    ~PrintContinueConfig();
    QString status;          // +0x00
    QString filePath;        // +0x04
    QString s1;              // +0x08
    QString s2;              // +0x0c
    int i0;                  // +0x10
    float zOffset;           // +0x14
    float i2;                // +0x18
    int speedPrinting;       // +0x1c
    int i3;                  // +0x20
    int nozzleRightTemp;     // +0x24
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
    bool getPowerSavingMode(PrintContinueConfig &cfg);
};

class PrintList {
public:
    static PrintList *getInstance();
    void startFileScan();
};

class MainWindow : public QWidget {
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();
    char m_state[728];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString text, QString btnText, QWidget *parent = 0);
    static QString tr(const char *m) { return staticMetaObject.tr(m, 0); }
};

class Config {
public:
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern "C" void registerCrashHandlers();
extern "C" void setCrashLogPath(const char *path);

GetConfigFile *getConfigFile();
CPowerSavingModeFile *PowerSavingModeFile();
QString getEtcMacAddress();
void allow_core();
void initFont(QApplication &app);
bool initTranslator();
void myMessageOutput(QtMsgType type, const char *msg);
void recoverCfgFile(const QString &dst, const QString &bak, const QString &res);
void resetInitialAngle();
int bootSerialMainEboardMcu();
void addLevelPrintData();

int main(int argc, char **argv)
{
    GlobalApplication app(argc, argv);
    QString appPath(argv[0]);
    QStringList appParts = appPath.split("/");
    QString appName = appParts.last().trimmed() + ".log";
    QCoreApplication::addLibraryPath("/opt/qt-gm-4.8.6/plugins");

    QString mac = getEtcMacAddress();
    if (!mac.isEmpty()) {
        QString macCmd = QString::fromAscii("ifconfig eth0 hw ether ");
        macCmd.append(mac);
        int ret = system(macCmd.toStdString().c_str());
        qDebug() << __func__ << "write mac ret : " << ret << " mac: " << mac;
        sync();
    }

    allow_core();
    registerCrashHandlers();
    try {
        initFont(app);
    } catch (QString err) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, err, ConfirmDialog::tr("Ok"));
        ConfirmDialog::instConfirmDialog->exec();
    }

    if (!QDir("/data/logFiles").exists()) {
        system("mkdir -p /data/logFiles");
    }

    qDebug() << "argv[1]=" << argv[1];
    qDebug() << "argv[2]=" << argv[2];
    qDebug() << "argv[3]=" << argv[3];

    QString arg1(argv[1]);
    QString arg2(argv[2]);
    if (arg1 == "-1") {
        QtLog::logType = 0;
    } else if (arg1 == "-2") {
        QtLog::logType = 1;
    } else if (arg1 == "-3") {
        QtLog::logType = 2;
    } else if (arg1 == "-4") {
        QtLog::logType = 3;
    } else {
        QtLog::logType = 2;
    }

    QtLog *log = new QtLog(QString("/data/logFiles").toStdString().c_str(),
                           appName.toStdString().c_str(),
                           2048000, 30);
    qDebug() << "open a log";
    int logRet = log->openLog();
    if (logRet < 0) {
        qDebug() << QString("/data/logFiles");
        fprintf(stderr, "open log error: %s\n", strerror(logRet));
    }

    {
        QString crashPath = QString("/data/logFiles") + "/" + appName;
        setCrashLogPath(crashPath.toStdString().c_str());
    }
    if (arg2 != "-D") {
        qInstallMsgHandler(myMessageOutput);
    }

    qCritical() << __func__ << 414
                << "firmware:" << "5.2.0 20261110"
                << "gitBranch:" << "feature/bugs-fix"
                << "gitCommit:" << "8cb8b34"
                << "buildTime:" << "20261110_162704";

    try {
        initTranslator();
    } catch (QString err) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_TYPE_1,
            QObject::tr("initTranslator error.\nPlease try again."),
            ConfirmDialog::tr("Ok"));
        int ret = ConfirmDialog::instConfirmDialog->exec();
        QCoreApplication::processEvents();
        if (ret == QDialog::Accepted) {
            getConfigFile()->configFile()->setPrinterLanguage("english");
            sync();
        }
    }

    QFile vsdDst("/opt/klipper/klippy/extras/virtual_sdcard.py");
    QFile vsdSrc(":/res/icon/main/virtual_sdcard.py");
    vsdDst.remove();
    for (int i = 0; i < 10; ++i) {
        if (vsdSrc.copy("/opt/klipper/klippy/extras/virtual_sdcard.py")) {
            break;
        }
    }
    sync();

    recoverCfgFile("/opt/config/printer.base.cfg",
                   "/data/AppConfig/printer.base.cfg.bak",
                   ":/res/icon/main/printer.base.cfg");
    recoverCfgFile("/opt/config/printer.cfg",
                   "/data/AppConfig/printer.cfg.bak",
                   ":/res/icon/main/printer.cfg");

    QString appVersion = QString("5.2.0 20261110").section(QChar(' '), 0, 0).trimmed();
    QFile versionFile("/root/version");
    bool isVersionUpdate = false;
    if (versionFile.exists()) {
        if (versionFile.open(QIODevice::ReadOnly)) {
            QByteArray verData = versionFile.readAll().trimmed();
            QString oldVersion(verData);
            isVersionUpdate = (oldVersion < appVersion);
            versionFile.close();
            sync();
        }
    } else {
        isVersionUpdate = true;
    }
    if (versionFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        versionFile.write(appVersion.toStdString().c_str());
    }
    versionFile.close();
    sync();

    if (isVersionUpdate) {
        QFile baseDst("/opt/config/printer.base.cfg");
        QFile baseSrc(":/res/icon/main/printer.base.cfg");
        baseDst.remove();
        sync();
        bool copied = false;
        for (int i = 0; i < 10; ++i) {
            copied = baseSrc.copy("/opt/config/printer.base.cfg");
            if (copied) {
                break;
            }
        }
        sync();
        sync();
        if (!copied) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_TYPE_1,
                QObject::tr("Config file error."),
                ConfirmDialog::tr("Ok"));
            ConfirmDialog::instConfirmDialog->exec();
        }
    }

    QFile cfgFile("/opt/config/printer.cfg");
    QFile resCfgFile(":/res/icon/main/printer.cfg");
    QString line("");
    int saveConfigCount = 0;
    bool hasExtruder = false;
    bool hasMinTemp = false;
    if (cfgFile.open(QIODevice::ReadOnly)) {
        while (!cfgFile.atEnd()) {
            line = cfgFile.readLine().trimmed();
            qDebug() << "printer.cfg: " << line;
            if (line.contains("SAVE_CONFIG")) {
                saveConfigCount++;
            } else {
                if (line.contains("[extruder]")) {
                    hasExtruder = true;
                }
                if (line.contains("min_extrude_temp")) {
                    hasMinTemp = true;
                }
            }
        }
        cfgFile.close();
        sync();
    }
    cfgFile.close();
    sync();

    if (!hasExtruder) {
        QList<QString> lines;
        QString line;
        lines.clear();
        if (cfgFile.open(QIODevice::ReadOnly)) {
            while (!cfgFile.atEnd()) {
                line = cfgFile.readLine();
                if (line.indexOf("[include printer.base.cfg]") != -1) {
                    lines.append(line);
                    lines.append("\n");
                    lines.append("[extruder]\n");
                    lines.append("step_pin: eboard:PB14\n");
                    lines.append("dir_pin: !eboard:PB15\n");
                    lines.append("enable_pin: !eboard:PB12\n");
                    lines.append("microsteps: 16\n");
                    lines.append("rotation_distance: 4.7\n");
                    lines.append("nozzle_diameter: 0.400\n");
                    lines.append("filament_diameter: 1.750\n");
                    lines.append("heater_pin: eboard:PA8\n");
                    lines.append("sensor_type: Generic 3950\n");
                    lines.append("sensor_pin: eboard:PA0\n");
                    lines.append("control: pid\n");
                    lines.append("pid_Kp: 20.109\n");
                    lines.append("pid_Ki: 1.943\n");
                    lines.append("pid_Kd: 52.031\n");
                    lines.append("min_temp: -100\n");
                    lines.append("max_temp: 350\n");
                    lines.append("min_extrude_temp: 100\n");
                    lines.append("pressure_advance:0.035\n");
                    lines.append("pressure_advance_smooth_time: 0.040\n");
                    lines.append("max_extrude_only_distance:1500.00\n");
                    lines.append("max_extrude_cross_section:1000\n");
                    lines.append("\n");
                    lines.append("[verify_heater extruder]\n");
                    lines.append("max_error: 290\n");
                    lines.append("check_gain_time:200\n");
                    lines.append("hysteresis: 10\n");
                    lines.append("heating_gain: 10\n");
                    lines.append("\n");
                    lines.append("[tmc2209 extruder]\n");
                    lines.append("uart_pin: eboard:PB10\n");
                    lines.append("interpolate:True\n");
                    lines.append("run_current: 0.8\n");
                    lines.append("hold_current:0.8\n");
                    lines.append("sense_resistor:0.10\n");
                    lines.append("#stealthchop_threshold: 999999\n");
                    lines.append("\n");
                } else {
                    lines.append(line);
                }
            }
        }
        cfgFile.close();
        sync();
        sleep(1);
        if (cfgFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            for (int i = 0; i < lines.size(); ++i) {
                cfgFile.write(lines.at(i).toStdString().c_str());
                qDebug() << __func__ << " data: " << lines.at(i);
            }
        }
        sync();
        cfgFile.close();
        sync();
    } else if (!hasMinTemp) {
        QList<QString> lines;
        QString line;
        lines.clear();
        if (cfgFile.open(QIODevice::ReadOnly)) {
            while (!cfgFile.atEnd()) {
                line = cfgFile.readLine();
                if (line.indexOf("pressure_advance:") != -1) {
                    lines.append("min_extrude_temp: 100\n");
                }
                lines.append(line);
            }
        }
        cfgFile.close();
        sync();
        sleep(1);
        if (cfgFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            for (int i = 0; i < lines.size(); ++i) {
                cfgFile.write(lines.at(i).toStdString().c_str());
                qDebug() << __func__ << " data: " << lines.at(i);
            }
        }
        sync();
        cfgFile.close();
        sync();
    }
    cfgFile.close();
    sync();

    int cfgSize = cfgFile.size();
    int resCfgSize = resCfgFile.size();
    qDebug() << __func__ << " printer.cfg size: " << cfgSize << " res printer.cfg size: " << resCfgSize;
    if (saveConfigCount > 1 || cfgSize < resCfgSize) {
        cfgFile.remove();
        sync();
        bool copied = false;
        for (int i = 0; i < 10; ++i) {
            copied = resCfgFile.copy("/opt/config/printer.cfg");
            sync();
            if (copied) {
                break;
            }
        }
        sync();
        if (!copied) {
            QString msg = QObject::tr("The leveling data is incorrect.\nPlease go to the settings interface\nto complete the leveling and vibration\ntesting again");
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_TYPE_1,
                msg,
                ConfirmDialog::tr("Ok"));
            ConfirmDialog::instConfirmDialog->exec();
        }
    }

    resetInitialAngle();
    PrintContinueConfig powerCfg;
    PowerSavingModeFile()->getPowerSavingMode(powerCfg);
    qDebug() << "../source/main.cpp" << __func__ << "powerOff: " << powerCfg.status;
    if (powerCfg.status == "ON" && powerCfg.s6 == "ON") {
        addLevelPrintData();
    } else {
        QFileInfo fi(powerCfg.filePath);
        if (powerCfg.status != "ON" || fi.suffix() != "3mf") {
            ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
        }
    }

    int bootRet = bootSerialMainEboardMcu();
    if (bootRet < 0) {
        qDebug() << __func__ << "bootserial eboard:" << bootRet;
        printf("bootserial error");
        QString msg = QObject::tr("No detected eboard mcu.");
        msg = QObject::tr("No detected eboard mcu.");
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_TYPE_1,
            msg,
            ConfirmDialog::tr("Ok"));
        ConfirmDialog::instConfirmDialog->exec();
    }
    sleep(1);

    QString cacertDstPath("/opt/cacert.pem");
    QString cacertSrcPath(":/res/icon/main/cacert.pem");
    QFile cacertDst;
    QFile cacertSrc;
    cacertDst.setFileName(cacertDstPath);
    cacertSrc.setFileName(cacertSrcPath);
    if (!cacertDst.exists()) {
        for (int i = 0; i < 10; ++i) {
            bool ok = cacertSrc.copy(cacertDstPath);
            sync();
            if (ok) {
                break;
            }
        }
        sync();
    }

    PrintList::getInstance()->startFileScan();

    MainWindow mainWindow;
    mainWindow.setVisible(true);
    return app.exec();
}
