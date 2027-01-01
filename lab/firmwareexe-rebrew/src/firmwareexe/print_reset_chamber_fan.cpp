#include <memory>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_rcf() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};
} // namespace ffsdk

struct FanInfo {
    uint8_t pad00[2];
    bool isChamberFanOpen; // +0x02
    bool isFanOpen;        // +0x03
    bool isLedOpen;        // +0x04
    bool isTvocFanOpen;    // +0x05
};

class FanRunInfo {
public:
    static ffsdk::Mutex m_mutex;
    static std::unique_ptr<FanRunInfo> m_instance;
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    static FanRunInfo *getInstance() {
        if (!m_instance) {
            ffsdk::MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new FanRunInfo());
            }
        }
        return m_instance.get();
    }
    FanInfo &getFanInfo();
};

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

class SerialObject {
public:
    void setChamberFanControl(float value);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString value);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x1ac];
    QLabel *label_chamberFan; // +0x1ac
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                      // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;             // +0x60
    uint8_t pad64[0x3e4 - 0x64];
    float m_chamberFan;                 // +0x3e4

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void resetChamberFan();
};

// Draft for 0x0013a510 (_ZN5Print15resetChamberFanEv)
void Print::resetChamberFan()
{
    if (m_chamberFan < 0.1) {
        m_chamberFan = 0.0f;
    } else if (m_chamberFan > 1.0f) {
        m_chamberFan = 1.0f;
    }
    qDebug() << __FUNCTION__ << "chamberFan:" << m_chamberFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setChamberFanControl(m_chamberFan);
    ui->label_chamberFan->setText(QString().number((int)(m_chamberFan * 100.0f)) + "%");
    m_serial->setAsynGcodeAdjustChamberFan(
        QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + QString().number(m_chamberFan),
        QString().number(m_chamberFan));
    if (m_chamberFan > 0.0f) {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}
