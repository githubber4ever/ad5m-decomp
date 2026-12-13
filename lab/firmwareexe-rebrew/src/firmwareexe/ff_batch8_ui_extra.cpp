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

// Target Settings::closeAllWidget (0x7c1b4) loads eight 4B GLOBAL
// .bss singletons (sec 26), in order: NetworkEth::instNetworkEth
// (0x6a2024), NetworkWifi::instNetworkWifi (0x6a1e2c),
// NetworkHot::instNetworkHot (0x6a2038), NetworkMode::instNetworkMode
// (0x6a239c), NetworkStatic::instNetworkStatic (0x6a204c),
// FlashConfig::instFlashConfig (0x6a20b0), PolarConfig::instPolarConfig
// (0x6a2128), ShowCameraPicture::instShowCameraPicture (0x6a2160,
// _ZN17ShowCameraPicture21instShowCameraPictureE -- 21-char member
// name in the mangling). Adjacent .bss singleton not touched here:
// DrawWidget::instDrawWidget (0x6a250c,
// _ZN10DrawWidget14instDrawWidgetE, 4B GLOBAL sec 26).
// No g_sw* symbols exist in .symtab; the prior externs were phantom.
class NetworkEth : public QWidget { public: static NetworkEth *instNetworkEth; };
class NetworkWifi : public QWidget { public: static NetworkWifi *instNetworkWifi; };
class NetworkHot : public QWidget { public: static NetworkHot *instNetworkHot; };
class NetworkMode : public QWidget { public: static NetworkMode *instNetworkMode; };
class NetworkStatic : public QWidget { public: static NetworkStatic *instNetworkStatic; };
class FlashConfig : public QWidget { public: static FlashConfig *instFlashConfig; };
class PolarConfig : public QWidget { public: static PolarConfig *instPolarConfig; };
class ShowCameraPicture : public QWidget { public: static ShowCameraPicture *instShowCameraPicture; };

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
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (FlashConfig::instFlashConfig) { FlashConfig::instFlashConfig->close(); FlashConfig::instFlashConfig = 0; }
    if (PolarConfig::instPolarConfig) { PolarConfig::instPolarConfig->close(); PolarConfig::instPolarConfig = 0; }
    if (ShowCameraPicture::instShowCameraPicture) { ShowCameraPicture::instShowCameraPicture->close(); ShowCameraPicture::instShowCameraPicture = 0; }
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
    uint8_t pad2[0x318];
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


