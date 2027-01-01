#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_main_entry_rodata_anchor() { return __func__; }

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
};

class QtLog {
public:
    QtLog(const char *path, const char *prefix, int maxSize, int maxCount);
    bool openLog();
};

class PrintContinueConfig {
public:
    PrintContinueConfig();
    ~PrintContinueConfig();
    QString status;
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
};

class ConfirmDialog : public QDialog {
public:
    ConfirmDialog(Icon_Type icon, QString msg, QString ok, QWidget *parent = 0);
};

class Config {
public:
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
CPowerSavingModeFile *PowerSavingModeFile();
QString getEtcMacAddress();
void allow_core();
void registerCrashHandlers();
void setCrashLogPath(const char *path);
void initFont(QApplication &app);
bool initTranslator();
void myMessageOutput(QtMsgType type, const char *msg);
void recoverCfgFile(const QString &dst, const QString &bak, const QString &res);
void resetInitialAngle();
int bootSerialMainEboardMcu();
void addLevelPrintData();

static bool writeDefaultExtruderConfig(QFile &file)
{
    const char *lines[] = {
        "[extruder]\n",
        "step_pin: eboard:PB14\n",
        "dir_pin: !eboard:PB15\n",
        "enable_pin: !eboard:PB12\n",
        "microsteps: 16\n",
        "rotation_distance: 4.7\n",
        "nozzle_diameter: 0.400\n",
        "filament_diameter: 1.750\n",
        "heater_pin: eboard:PA8\n",
        "sensor_type: Generic 3950\n",
        "sensor_pin: eboard:PA0\n",
        "control: pid\n",
        "pid_Kp: 20.109\n",
        "pid_Ki: 1.943\n",
        "pid_Kd: 52.031\n",
        "min_temp: -100\n",
        "max_temp: 350\n",
        "min_extrude_temp: 100\n",
        "pressure_advance:0.035\n",
        "pressure_advance_smooth_time: 0.040\n",
        "max_extrude_only_distance:1500.00\n",
        "max_extrude_cross_section:1000\n",
        "[verify_heater extruder]\n",
        "max_error: 290\n",
        "check_gain_time:200\n",
        "hysteresis: 10\n",
        "heating_gain: 10\n",
        "[tmc2209 extruder]\n",
        "uart_pin: eboard:PB10\n",
        "interpolate:True\n",
        "run_current: 0.8\n",
        "hold_current:0.8\n",
        "sense_resistor:0.10\n",
        "#stealthchop_threshold: 999999\n",
    };
    for (size_t i = 0; i < sizeof(lines) / sizeof(lines[0]); ++i) {
        file.write(lines[i]);
    }
    return true;
}

// Draft for 0x00033350 (main)
int main(int argc, char **argv)
{
    GlobalApplication app(argc, argv);
    QString appName = QString(argv[0]).section("/", -1, -1) + ".log";
    QCoreApplication::addLibraryPath("/opt/qt-gm-4.8.6/plugins");

    QString mac = getEtcMacAddress();
    if (!mac.isEmpty()) {
        QString macCmd = QString("ifconfig eth0 hw ether ") + mac;
        int ret = system(macCmd.toStdString().c_str());
        qDebug() << __FUNCTION__ << "write mac ret : " << ret << " mac: " << mac;
    }

    QDir logDir("/data/logFiles");
    if (!logDir.exists()) {
        system("mkdir -p /data/logFiles");
    }

    if (argc > 1) {
        qDebug() << __FUNCTION__ << "argv[1]=" << argv[1];
    }
    if (argc > 2) {
        qDebug() << __FUNCTION__ << "argv[2]=" << argv[2];
    }
    if (argc > 3) {
        qDebug() << __FUNCTION__ << "argv[3]=" << argv[3];
    }

    allow_core();
    registerCrashHandlers();
    initFont(app);

    QtLog log("/data/logFiles", appName.toStdString().c_str(), 10 * 1024 * 1024, 5);
    if (!log.openLog()) {
        fprintf(stderr, "open log error: %s\n", strerror(errno));
    } else {
        printf("open a log\n");
    }
    setCrashLogPath("/data/logFiles");
    qInstallMsgHandler(myMessageOutput);

    if (argc > 1 && QString(argv[1]) == "-D") {
        qDebug() << __FUNCTION__ << "firmware:" << "5.2.0 20261110";
        qDebug() << __FUNCTION__ << "gitBranch:" << "feature/bugs-fix";
        qDebug() << __FUNCTION__ << "gitCommit:" << "8cb8b34";
        qDebug() << __FUNCTION__ << "buildTime:" << "20261110_162704";
        return 0;
    }

    if (!initTranslator()) {
        ConfirmDialog dlg(ICON_TYPE_0, QObject::tr("initTranslator error.\nPlease try again."), QObject::tr("Ok"));
        dlg.exec();
        getConfigFile()->configFile()->setPrinterLanguage("english");
    }

    QString vsdPath("/opt/klipper/klippy/extras/virtual_sdcard.py");
    QFile vsdFile(vsdPath);
    if (!vsdFile.exists()) {
        QFile::copy(":/res/icon/main/virtual_sdcard.py", vsdPath);
        sync();
    }

    recoverCfgFile("/opt/config/printer.base.cfg",
                   "/data/AppConfig/printer.base.cfg.bak",
                   ":/res/icon/main/printer.base.cfg");
    recoverCfgFile("/opt/config/printer.cfg",
                   "/data/AppConfig/printer.cfg.bak",
                   ":/res/icon/main/printer.cfg");

    QFile versionFile("/root/version");
    if (versionFile.open(QIODevice::ReadOnly)) {
        versionFile.readAll().trimmed();
        versionFile.close();
    }

    QFile cfgFile;
    cfgFile.setFileName("/opt/config/printer.cfg");
    if (!cfgFile.open(QIODevice::ReadOnly)) {
        ConfirmDialog dlg(ICON_TYPE_0, QObject::tr("Config file error."), QObject::tr("Ok"));
        dlg.exec();
    } else {
        qDebug() << __FUNCTION__ << "printer.cfg: " << " printer.cfg size: " << cfgFile.size();
        QStringList cfgLines;
        bool hasInclude = false;
        bool hasExtruder = false;
        bool hasMinTemp = false;
        while (!cfgFile.atEnd()) {
            QString line = QString(cfgFile.readLine());
            if (line.contains("[include printer.base.cfg]")) hasInclude = true;
            if (line.contains("SAVE_CONFIG")) { /* section boundary */ }
            if (line.contains("[extruder]")) hasExtruder = true;
            if (line.contains("min_extrude_temp")) hasMinTemp = true;
            if (line.contains("pressure_advance:")) {
                qDebug() << __FUNCTION__ << " data: " << line;
            }
            cfgLines.append(line);
        }
        cfgFile.close();
        if (!hasInclude || !hasExtruder || !hasMinTemp) {
            QFile out("/opt/config/printer.cfg");
            if (out.open(QIODevice::WriteOnly)) {
                out.write("[include printer.base.cfg]\n");
                writeDefaultExtruderConfig(out);
                out.close();
                sync();
            }
        }
        qDebug() << __FUNCTION__ << " res printer.cfg size: " << QFileInfo("/opt/config/printer.cfg").size();
    }

    PrintContinueConfig powerCfg;
    PowerSavingModeFile()->getPowerSavingMode(powerCfg);
    qDebug() << "../source/main.cpp" << __FUNCTION__ << "powerOff: "
             << (powerCfg.status == "ON" ? "ON" : "OFF");

    QString modelDir("/data/3mf/model");
    ffsdk::FileManager::removeDir(modelDir.toStdString(), true);
    sync();

    QFile cacert("/opt/cacert.pem");
    if (!cacert.exists()) {
        QFile::copy(":/res/icon/main/cacert.pem", "/opt/cacert.pem");
        sync();
    }

    resetInitialAngle();
    int bootRet = bootSerialMainEboardMcu();
    qDebug() << __FUNCTION__ << "bootserial eboard:" << bootRet;
    if (bootRet < 0) {
        qCritical() << __FUNCTION__ << "bootserial error";
        ConfirmDialog dlg(ICON_TYPE_0, QObject::tr("No detected eboard mcu."), QObject::tr("Ok"));
        dlg.exec();
    }

    addLevelPrintData();
    PrintList::getInstance()->startFileScan();

    MainWindow mainWindow;
    mainWindow.setVisible(true);
    QCoreApplication::processEvents();
    return app.exec();
}
