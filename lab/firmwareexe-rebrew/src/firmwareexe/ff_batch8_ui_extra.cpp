#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include <string>

class QObject {
public:
    virtual ~QObject();
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QString {
public:
    void *d;
};

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void setEnabled(bool enable);
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
}

// MainWindow::guiderPrintResult/showCloudDownloadProgress/setPrinterStatus (0x449e0/0x460a0/0x4bd98)
// consolidated into ff_batch10_ui_core.cpp (same -O2 MainWindow TU).

// ============================================================
// Settings::closeAllWidget
// ============================================================

extern QWidget *g_sw1, *g_sw2, *g_sw3, *g_sw4, *g_sw5, *g_sw6, *g_sw7, *g_sw8;

class Settings {
public:
    void closeAllWidget();
};

// ADDRESS: FIRMWAREEXE 0x0007c1b4
void Settings::closeAllWidget()
{
    if (g_sw1) { g_sw1->close(); g_sw1 = 0; }
    if (g_sw2) { g_sw2->close(); g_sw2 = 0; }
    if (g_sw3) { g_sw3->close(); g_sw3 = 0; }
    if (g_sw4) { g_sw4->close(); g_sw4 = 0; }
    if (g_sw5) { g_sw5->close(); g_sw5 = 0; }
    if (g_sw6) { g_sw6->close(); g_sw6 = 0; }
    if (g_sw7) { g_sw7->close(); g_sw7 = 0; }
    if (g_sw8) { g_sw8->close(); g_sw8 = 0; }
}

// ============================================================
// Print::mainDoPrintSetControl
// ============================================================

class Print {
public:
    uint8_t pad0[0xb8];
    int m_speed;          // +0xb8
    float m_zOffset;      // +0xbc
    float m_zOffsetBase;  // +0xc0
    uint8_t pad1[0x318];
    float m_coolFan;      // +0x3dc
    uint8_t pad_3e0[0x01];
    bool m_coolFanFlag;   // +0x3e1 (print_ui.cpp Print layout)
    uint8_t pad_3e2[0x02];
    float m_chamberFan;   // +0x3e4
    bool m_chamberFanFlag; // +0x3e8 (print_ui.cpp Print layout)

    void resetZOffset();
    void resetSpeed();
    void resetChamberFan();
    void resetCoollingFan();
    void mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan);
};

// ADDRESS: FIRMWAREEXE 0x0013b028
void Print::mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan)
{
    if (zOff >= -5.0f && zOff <= 5.0f) {
        m_zOffset = m_zOffsetBase + zOff;
        resetZOffset();
    }
    if (speed >= 0) {
        m_speed = speed;
        resetSpeed();
    }
    if (chamberFan >= 0) {
        m_chamberFan = (float)chamberFan / 100.0f;
        resetChamberFan();
    }
    if (coolFan >= 0) {
        m_coolFan = (float)coolFan / 100.0f;
        resetCoollingFan();
    }
}


