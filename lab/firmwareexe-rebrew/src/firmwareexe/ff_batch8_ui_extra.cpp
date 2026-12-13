#include <stdint.h>
#include <stddef.h>

// Minimal QWidget/QObject stubs: only the members used by the two
// functions below (Settings::closeAllWidget, Print::mainDoPrintSetControl).
class QObject {
public:
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void setEnabled(bool enable);
};

// MainWindow::guiderPrintResult/showCloudDownloadProgress/setPrinterStatus
// (0x449e0/0x460a0/0x4bd98) are defined in ff_batch10_ui_core.cpp (same -O2
// MainWindow TU); their rebrew-functions.toml bindings still name this file
// and await rehome -- no definitions remain here.

// ============================================================
// Settings::closeAllWidget
// ============================================================

extern QWidget *g_sw1, *g_sw2, *g_sw3, *g_sw4, *g_sw5, *g_sw6, *g_sw7, *g_sw8;

// QWidget-derived in the binary (settings_ui.cpp, ff_batch10_ui_core.cpp),
// but declared non-polymorphic here: the stub QWidget above carries a
// vptr, and deriving would shift every member by 4B. closeAllWidget()
// touches no member, so the bare declaration emits identical code.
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

// QWidget-derived in the binary (print_ui.cpp Print : QDialog), but
// declared non-polymorphic here: the stub QWidget above carries a
// vptr, and deriving would shift every member by 4B (verified:
// target stores at +0xb8/+0xbc/+0xc0/+0x3dc/+0x3e4). Member offsets
// below mirror print_ui.cpp where evidenced there; functions in this
// TU only access the named members, rest stays opaque padding.
class Print {
public:
    uint8_t pad0[0xa5];
    bool m_dataReply;     // +0xa5 (print_ui.cpp)
    bool m_flagA6;        // +0xa6 (print_ui.cpp)
    bool m_flagA7;        // +0xa7 (print_ui.cpp)
    bool m_flagA8;        // +0xa8 (print_ui.cpp)
    uint8_t pad1[0x0f];
    int m_speed;          // +0xb8 (print_ui.cpp)
    float m_zOffset;      // +0xbc (print_ui.cpp)
    float m_zOffsetBase;  // +0xc0 (mainDoPrintSetControl only)
    uint8_t pad2[0x31c];
    float m_coolFan;      // +0x3dc (print_ui.cpp)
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


