#include <stdint.h>
#include <stddef.h>

// Minimal QWidget/QObject stubs: only the members used by the
// function below (Settings::closeAllWidget).
// TU boundary: this file now owns only Settings::closeAllWidget
// (0x7c1b4, original settings.cpp, -O2; .symtab Settings block
// 0x75xxx-0x78xxx, settings_ui.cpp). Print::mainDoPrintSetControl
// (0x13b028) consolidated into ff_batch11_print_wifi.cpp (same -O2
// Print TU 0x12f024-0x14xxxx, Qt layout there); its
// rebrew-functions.toml binding still names this file -- rehome via
// rebrew tooling once the toml is in scope; no definition here.
// `rebrew test` on this file therefore reports EXTRACT_ERROR for
// the four stale rows below until that rehome lands; they are not
// missing definitions in this TU.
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
// MainWindow TU); their rebrew-functions.toml bindings still name this
// file -- rehome via rebrew tooling once the toml is in scope; no
// definitions remain here. Those four stale bindings are the only
// rows still filed under this TU besides closeAllWidget.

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
// Binary TI evidence: Settings/NetworkWifi/NetworkHot/NetworkMode/
// NetworkStatic/PolarConfig/ShowCameraPicture derive QDialog
// (_ZTI* base _ZTI7QDialog in ff_batch9_qwidget_thunks.cpp,
// ff_batch7_ui.cpp, ff_batch9_moc21.cpp); FlashConfig derives QWidget
// (_ZTI11FlashConfig base _ZTI7QWidget, ff_batch9_moc03.cpp/
// ff_batch9_qwidget_thunks.cpp); NetworkEth derives QDialog
// (ff_batch9_moc14.cpp, ff_batch8_settings_ui.cpp). close() is
// QWidget::close() either way, so definitions below emit same code;
// bases recorded for canonical layout fidelity.
class QDialog : public QWidget {};
class NetworkEth : public QDialog { public: static NetworkEth *instNetworkEth; };
class NetworkWifi : public QDialog { public: static NetworkWifi *instNetworkWifi; };
class NetworkHot : public QDialog { public: static NetworkHot *instNetworkHot; };
class NetworkMode : public QDialog { public: static NetworkMode *instNetworkMode; };
class NetworkStatic : public QDialog { public: static NetworkStatic *instNetworkStatic; };
class FlashConfig : public QWidget { public: static FlashConfig *instFlashConfig; };
class PolarConfig : public QDialog { public: static PolarConfig *instPolarConfig; };
class ShowCameraPicture : public QDialog { public: static ShowCameraPicture *instShowCameraPicture; };

// Settings derives QDialog in the binary (_ZTI8Settings base
// _ZTI7QDialog; settings_ui.cpp) but is declared non-polymorphic here:
// the stub QWidget above carries a vptr, and deriving would shift every
// member by 4B. closeAllWidget() touches no member, so the bare
// declaration emits identical code.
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
