#include <iostream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>

static const QString ICON_PATH = ":/res/icon/";
namespace mqtt {
static const std::string VERSION_STR("Paho MQTT C++ (mqttpp) v. 1.2.0");
static const std::string COPYRIGHT("Copyright (c) 2013-2017 Frank Pagliughi");
}

namespace Ui {
class MachineInfo {};
}

class QTranslator;

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    static QTranslator *translator;
    Ui::MachineInfo *ui; // +0x14
    virtual ~MachineInfo();
};
QTranslator *MachineInfo::translator;
QTranslator *machineInfoTranslator() { return MachineInfo::translator; }
MachineInfo *MachineInfo::instMachineInfo = 0;

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001a0f10
// SYMBOL: _ZN11MachineInfoD2Ev
MachineInfo::~MachineInfo() {
    qCritical() << "../source/UI/machineInfo.cpp" << __func__;
    instMachineInfo = 0;
    delete ui;
}
