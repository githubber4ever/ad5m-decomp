#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>

static const char *__attribute__((used)) s_rodata_anchor_rzo() { return __func__; }

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    int m_f2c;               // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

class Config {
public:
    void setzProbeOffset(float offset);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject {
public:
    void setAsynGcodeAdjustZ(QString cmd);
    void setzAdjustPrinting(QString value);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x178];
    QLabel *label_zOffset;    // +0x178
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                      // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;             // +0x60
    uint8_t pad64[0xbc - 0x64];
    float m_zOffset;                    // +0xbc
    float m_zAdjust;                    // +0xc0

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void resetZOffset();
};

// Match stock 4 mod 8 entry alignment so GCC emits nop.w before the 8-byte double pool.
__attribute__((used, noinline)) static void print_reset_z_offset_pad4() {}
__attribute__((used, noinline)) static void print_reset_z_offset_pad4_b() {}

// ADDRESS: FIRMWAREEXE 0x00139f3c
// SYMBOL: _ZN5Print12resetZOffsetEv
void Print::resetZOffset()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "==================" << m_zOffset;
    if (m_zOffset <= -5.0f) {
        m_zOffset = -5.0f;
    }
    if (m_zOffset >= 5.0f) {
        m_zOffset = 5.0f;
    }
    m_serial->setAsynGcodeAdjustZ(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1");
    qDebug() << __FUNCTION__ << "send offset : " << m_zOffset << " adjust: " << m_zAdjust;
    if (m_zOffset > 0.0f && m_zOffset < 0.009999) {
        m_zOffset = 0.0f;
    }
    if (m_zOffset > -0.00999 && m_zOffset < 0.0f) {
        m_zOffset = 0.0f;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_zOffset = m_zOffset - m_zAdjust;
    setPrintSetInfo(info);
    ui->label_zOffset->setText(QString().number(m_zOffset - m_zAdjust, 'f', 3) + "mm");
    m_serial->setzAdjustPrinting(QString().number(m_zOffset - m_zAdjust, 'f', 3));
    getConfigFile()->configFile()->setzProbeOffset(m_zOffset - m_zAdjust);
    update();
}
