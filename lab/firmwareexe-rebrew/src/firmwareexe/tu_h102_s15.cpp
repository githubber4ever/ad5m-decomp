#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    int m_f20;               // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    int m_f2c;               // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x1ac];
    QLabel *label_chamberFan;       // +0x1ac
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                  // +0x2c
    uint8_t pad30[0x3e4 - 0x30];
    float m_chamberFan;             // +0x3e4

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void doChamberFanValue(float value);
};

// ADDRESS: FIRMWAREEXE 0x00137d74
// SYMBOL: _ZN5Print17doChamberFanValueEf
void Print::doChamberFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_chamberFan = value;
    ui->label_chamberFan->setText(QString().number((int)(value * 100.0f)) + "%");
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    update();
}
