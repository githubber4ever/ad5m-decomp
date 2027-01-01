#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MachineInfo : public QObject {
public:
    QString getMediaLogCount();
};

static const char *__attribute__((used)) s_rodata_anchor_gmlc() { return __func__; }

// Draft for 0x001a054c (_ZN11MachineInfo16getMediaLogCountEv)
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
