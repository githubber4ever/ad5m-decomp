// Draft for 0x0013aa88 (_ZN5Print16resetCoollingFanEv)

#include <memory>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>

static const char *__attribute__((used)) s_rodata_anchor_rcf()
{
    return __func__;
}

namespace ffsdk {
class Mutex {
public:
    ~Mutex();
    void lock();
    void unlock();
private:
    uint8_t pad[0x18];
};

class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;
} // namespace ffsdk

struct FanInfo {
    uint8_t pad00;
    bool isRightCoolFanOpen;
    bool isChamberFanOpen;
    bool isFanOpen;
    bool isLedOpen;
    bool isTvocFanOpen;
};

class FanRunInfo {
public:
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo &getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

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
    float m_f2c;             // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

class SerialObject {
public:
    void setCoolRightFanControl(float val);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString speed);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x19c];
    QLabel *label_rightCoolFan; // +0x19c
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - sizeof(QDialog)];
    Ui::Print *ui;                  // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0x3dc - 0x64];
    float m_rightCoolFan;           // +0x3dc

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void resetCoollingFan();
};

void Print::resetCoollingFan()
{
    if (m_rightCoolFan < 0.1) {
        m_rightCoolFan = 0.0f;
    } else if (m_rightCoolFan >= 1.0f) {
        m_rightCoolFan = 1.0f;
    }
    qDebug() << __func__ << "rightCoolFan:" << m_rightCoolFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_f28 = static_cast<int>(m_rightCoolFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setCoolRightFanControl(m_rightCoolFan);
    ui->label_rightCoolFan->setText(QString().number(static_cast<int>(m_rightCoolFan * 100.0f)) + "%");
    const QString command = "M106 S" + QString().number(m_rightCoolFan * 255.0f) + " T0";
    m_serial->setAsynGcodeAdjustRightCoolFan(command, QString().number(m_rightCoolFan));
    if (m_rightCoolFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = false;
    }
    update();
}
