#include <QtCore/QString>
#include <QtCore/QMutex>
#include <QtCore/QCoreApplication>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <stdint.h>

// TU boundary (consolidation review): mixed-class Qt-core fragment, NOT
// a single original TU — MainWindow @0x44918 (0x4e B, flanked by
// mainUploadFileList 0x44910 in main_window.cpp and doErrorKlipper
// 0x44968 in ff_batch11_mainwindow.cpp), SerialObject async-adjust
// @0xb6478..0xb6584 (0x54/0x54/0x62/0x62 B contiguous run, next
// setIsPrinting 0xb65e8 -- in serial_object.cpp), AppClient
// @0x1b1a24 (0xbc B; neighbours startCheckMd5 0x1b1a1c..emitCloud-
// DownloadProgressShow 0x1b1b00 bound in ff_batch11_serial_app.cpp) /
// @0x1b1b8c (0x66 B). Verified nm -S against firmwareExe .symtab.
// All rows share the Qt -O2 cflags (-std=gnu++11 -ffunction-sections
// -I qt-4.8.6/include) recorded in rebrew-functions.toml verification
// (0x1b1a24 doStartCheckMd5 is a first-party FUNCTION row bound here
// via `source register` + `test` promotion (RELOC, 188B), like the
// six siblings; `rebrew test --no-promote` proves all 7 RELOC, but
// its toml `symbol` is still demangled `_AppClient::doStartCheckMd5`
// vs the SYMBOL anchor below (`_ZN9AppClient15doStartCheckMd5Ev`),
// so `rebrew verify` reports EXTRACT_ERROR for that row until the
// stored symbol is repaired in rebrew-functions.toml (verified
// 2026-12-14: correcting that one toml line makes verify pass 7/7;
// toml repair belongs to the lane owning rebrew-functions.toml), so they must
// never merge into the plain -O2 app_client.cpp TU (verified:
// doStartCheckMd5 drops to SIZE_MISMATCH 152B/188B there without real
// Qt headers) nor into -O0 ffsdk TUs. Canonical class homes
// (documented, not moved — each needs a `rebrew source rehome` row
// update plus compatible cflags, and rebrew-functions.toml is outside
// this lane's writable scope): MainWindow -> main_window.cpp,
// SerialObject -> serial_object.cpp, AppClient -> app_client.cpp
// (with Qt cflags); WaitMovieDialog is a helper declaration only
// here. Keep as-is until rehome is in scope.
// Canonical per main_window.cpp/ff_batch11_mainwindow.cpp.
enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

// Canonical per ff_batch11_print_wifi.cpp.
enum Icon_Type {
    Icon_Type_Error = 1,
    Icon_Type_Success = 2
};

// _ZTI10MainWindow @0x3d47fc: __si_class base _ZTI11QMainWindow
// (cf. main_window.cpp / ff_batch11_mainwindow.cpp / moc_main_window.cpp).
class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    void emitErrorKlipper(QString msg);
    void errorKlipper(QString msg);
};

class ClientAPI;
class SerialObject : public QObject {
public:
    // Canonical flat layout per serial_object.cpp: relocated head typed
    // below (QMutex/QString are 4B on ARM32, so every offset is
    // unchanged); spans this TU does not touch stay pad so async-adjust
    // codegen (strb.w [r0,#0x174] @0xb6482 etc.) is unchanged.
    // QObject base +0x00..0x07 (vptr + d_ptr): stock _ZTI12SerialObject
    // @0x3d820c base slot = _ZTI7QObject @0x6a14d8, and
    // moc_meta_object.cpp declares the same derivation; the former
    // pad0[8] plain-class spelling contradicted both. Real QObject
    // subobject is 8B on ARM32, so every member offset is unchanged.
    QMutex m_recoveryMutex;         // +0x08 (serial_object.cpp)
    uint8_t pad0b[0x0d];
    bool m_canPoweroff;             // +0x19 (serial_object.cpp)
    uint8_t pad1a[0x0e];            // +0x1a..0x27
    QMutex m_temperatureMutex;      // +0x28 (setTemperatureStr @0xb5a10)
    QMutex m_mutex;                 // +0x2c (temp getters @0xb5ab0)
    uint8_t pad1b2[0x04];           // +0x30..0x33
    QMutex m_e0Mutex;               // +0x34 (serial_object.cpp)
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    QString m_temperatureStr;       // +0x44 (@0xb5a52 add.w r0,r5,#0x44)
    uint8_t pad1c2[0x04];           // +0x48..0x4b
    int m_recoveryPrintSize;        // +0x4c (serial_object.cpp)
    uint8_t pad1c[0x04];
    float m_currentPrintFilamentLength; // +0x54
    uint8_t pad1d[0x08];
    pthread_t m_realPthread;        // +0x60
    int m_recvId;                   // +0x64
    QMutex m_recvIdMutex;           // +0x68
    ClientAPI *m_clientApi;         // +0x6c (serial_object.cpp canonical type)
    bool m_hostHappendError;        // +0x70
    bool m_stopBuild;               // +0x71
    bool m_buildPaused;             // +0x72
    uint8_t pad2[0x01];
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    uint8_t pad3[0x01];
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    uint8_t pad3b[0x01];            // +0x7b
    bool m_coolLeftFanEnabled;      // +0x7c (@0xb5598)
    bool m_coolRightFanEnabled;     // +0x7d (@0xb5628)
    bool m_chamberFanEnabled;       // +0x7e (@0xb5508)
    bool m_clearFanEnabled;         // +0x7f (@0xb56b8)
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    uint8_t pad3c[0x24];            // +0x90..0xb3
    uint8_t padPower0a[0x1c];       // +0xb4..0xcf (PrintContinueConfig pad0)
    // PrintContinueConfig at +0xb4 (ff_batch11_serial_app.cpp
    // PrintContinueConfig: pad0 0x1c, m_speedPrinting cfg+0x1c,
    // pad1 to cfg+0x38; SerialObject+0xd0 = cfg+0x1c).
    int m_speedPrinting;              // +0xd0
    uint8_t padPower0b[0x18];         // +0xd4..0xeb
    QString m_powerCfgCoolLeftFan;    // +0xec (m_powerCfg.m_coolLeftFan)
    QString m_coolRightFan;           // +0xf0 (m_powerCfg.m_coolRightFan; serial_object.cpp)
    QString m_chamberFan;             // +0xf4 (m_powerCfg.m_chamberFan)
    QString m_powerCfgClearFan;       // +0xf8 (m_powerCfg.m_clearFan)
    QString m_zAdjustPrinting;        // +0xfc
    uint8_t padPower1[0x1c];          // +0x100..0x11b
    QString m_powerCfgStr;            // +0x11c (m_powerCfg.m_str)
    QMutex m_powerCfgMutex;           // +0x120 (loadPowerCfgFile @0xb78c2
                                      // adds.w r5,r0,#0x120; serial_object.cpp)
    QString m_powerStr;               // +0x124 (loadPowerCfgFile @0xb7910
                                      // add.w r0,r4,#0x124)
    uint8_t pad4[0x18];             // +0x128..0x13f (serial_object.cpp
                                    // canonical pad4 spelling/size)
    int m_printFileTemperature;       // +0x140 (printFileTemperature
                                      // @0xb78b8 str.w r1,[r0,#0x140])
    uint8_t pad5a[0x30];            // +0x144..0x173 (serial_object.cpp
                                    // canonical pad5a spelling/size)
    bool m_flagSpeed;          // +0x174
    bool m_flagZ;              // +0x175
    bool m_pad176;             // +0x176 (serial_object.cpp canonical name;
                               // no semantic string/access evidenced;
                               // neighbouring async-adjust flags
                               // at 0xb6478..0xb6584)
    bool m_flagRightCoolFan;   // +0x177
    bool m_flagChamberFan;     // +0x178
    // Tail per serial_object.cpp canonical layout (+0x179..+0x1e0):
    // pad to nozzle temps, homed flag, VirtualSdcardInfo, layer height.
    // This TU touches only the flags above, so completing the tail is
    // layout-only here (verified rebrew).
    uint8_t pad5b2[0x1f];            // +0x179..0x197
    int m_nozzleRightRealTemp;       // +0x198 (serial_object.cpp)
    int m_nozzleRightTargetTemp;     // +0x19c
    int m_bedRealTemp;               // +0x1a0
    int m_bedTargetTemp;             // +0x1a4
    int m_weightValue;               // +0x1a8
    int m_tvocValue;                 // +0x1ac
    bool m_homedStatus;              // +0x1b0
    uint8_t pad5b[0x03];             // +0x1b1..0x1b3
    // Canonical VirtualSdcardInfo per serial_object.cpp /
    // include/classes/SerialObject.h (20B -> +0x1c8): the former
    // raw uint8_t[20] view hid the typed layout; this TU never
    // touches m_vsInfo, so decl-only (same 20B slot, offsets
    // unchanged, verified by rebrew test).
    struct VirtualSdcardInfo {
        bool b0;                 // +0x00
        bool b1;                 // +0x01
        uint8_t pad[2];          // +0x02
        std::string name;        // +0x04 (4B pre-C++11 ABI)
        float f8;                // +0x08
        int i12;                 // +0x0c
        int i16;                 // +0x10
    };
    VirtualSdcardInfo m_vsInfo;    // +0x1b4 (20B -> +0x1c8)
    QMutex m_vsMutex;                // +0x1c8 (serial_object.cpp canonical: QMutex 4B + pad5c)
    uint8_t pad5c[0x14];             // +0x1cc..0x1df (serial_object.cpp)
    float m_layerHeight;             // +0x1e0

    void sigDelayCmd(QString cmd);
    void setAsynGcodeAdjustSpeed(QString cmd);
    void setAsynGcodeAdjustZ(QString cmd);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString val);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString val);
};

// Canonical superclass QDialog (_ZTI15WaitMovieDialog base _ZTI7QDialog,
// ff_batch7_ui.cpp/settings_ui.cpp); show() slot unchanged via QWidget.
// ui/members below are load-bearing for doStartCheckMd5 codegen
// (removing them drops it to NEAR_MATCHING 187/188B — verified):
// keep sizes/offsets as-is. setLabelText body lives in ff_batch7_ui.cpp
// (ui is UiShowMessage8* @+0x14 there, showMessage @ui+0x08).
// Members +0x18..+0x27 carved from the former pad_18 per ctor
// WaitMovieDialog(QString,QWidget*) @0xd2320: str [this+0x14]=ui,
// str [this+0x1c]=QString::shared_null (0x6a1598) -> m_msg QString,
// new QMovie(QString,0,this) stored [this+0x18] @0xd2866 then
// QLabel::setMovie(ui->label@ui+4, [this+0x18]) @0xd28a6 +
// QMovie::start [this+0x18] @0xd28ac, strb 0 [this+0x20..0x25]
// @0xd28d0..0xd28e6 (six bool slots; canonical spelling in
// include/classes/WaitMovieDialog.h + ff_batch11_moreinfo.cpp).
// Bools stay field_0xNN: ctor zero-stores only, Qt meta (0
// signals, 0 slots; qt_meta_data @0x3d89fc method count 0) names
// none of them; no on_close_clicked symbol exists in .symtab.
struct UiWaitMovieDialog;
class QMovie;
class WaitMovieDialog : public QDialog {
public:
    UiWaitMovieDialog *ui; // +0x14 (::UiWaitMovieDialog*; ff_batch7_ui.cpp:151
              // UiShowMessage8{widget,label,showMessage}, setLabelText @0xd2128)
    QMovie *m_movie;            // +0x18 (ctor @0xd2866 str [r4,#0x18];
                                // QLabel::setMovie/QMovie::start PLT)
    QString m_msg;              // +0x1c (ctor @0xd2354 str shared_null)
    bool field_0x20;            // +0x20 (ctor strb.w 0 @0xd28d0)
    bool field_0x21;            // +0x21 (ctor strb.w 0 @0xd28d6)
    bool field_0x22;            // +0x22 (ctor strb.w 0 @0xd28de)
    bool field_0x23;            // +0x23 (ctor strb.w 0 @0xd28da)
    bool field_0x24;            // +0x24 (ctor strb.w 0 @0xd28e2)
    bool field_0x25;            // +0x25 (ctor strb.w 0 @0xd28e6)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString text);
};

class AppClient : public QObject {
    // Stock _ZTI9AppClient @0x3e4c60 base slot = _ZTI7QObject
    // @0x6a14d8 (cf. moc_meta_object.cpp same derivation); plain-class
    // spelling contradicted both. This TU defines no AppClient data
    // members and no virtual, so codegen is unchanged (verified).
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    void sig_cloudDownloadErrorDialogShow(Icon_Type icon, QString msg);
    void emitCloudDownloadErrorDialogShow(QString title, QString msg);
    void doStartCheckMd5();
};

// --- MainWindow (0x00044918) ---
// ADDRESS: FIRMWAREEXE 0x00044918
// SYMBOL: _ZN10MainWindow12errorKlipperE7QString
void MainWindow::errorKlipper(QString msg)
{
    emitErrorKlipper(msg);
}

// --- SerialObject (0x000b6478..0x000b6584) ---
// ADDRESS: FIRMWAREEXE 0x000b6478
// SYMBOL: _ZN12SerialObject23setAsynGcodeAdjustSpeedE7QString
void SerialObject::setAsynGcodeAdjustSpeed(QString cmd)
{
    m_flagSpeed = 0;
    sigDelayCmd(cmd);
}

// ADDRESS: FIRMWAREEXE 0x000b64cc
// SYMBOL: _ZN12SerialObject19setAsynGcodeAdjustZE7QString
void SerialObject::setAsynGcodeAdjustZ(QString cmd)
{
    m_flagZ = 0;
    sigDelayCmd(cmd);
}

// ADDRESS: FIRMWAREEXE 0x000b6520
// SYMBOL: _ZN12SerialObject30setAsynGcodeAdjustRightCoolFanE7QStringS0_
void SerialObject::setAsynGcodeAdjustRightCoolFan(QString cmd, QString val)
{
    m_flagRightCoolFan = 0;
    m_coolRightFan = val;
    sigDelayCmd(cmd);
}

// ADDRESS: FIRMWAREEXE 0x000b6584
// SYMBOL: _ZN12SerialObject28setAsynGcodeAdjustChamberFanE7QStringS0_
void SerialObject::setAsynGcodeAdjustChamberFan(QString cmd, QString val)
{
    m_flagChamberFan = 0;
    m_chamberFan = val;
    sigDelayCmd(cmd);
}

// --- AppClient (0x001b1a24..0x001b1b8c) ---
// ADDRESS: FIRMWAREEXE 0x001b1a24
// SYMBOL: _ZN9AppClient15doStartCheckMd5Ev
void AppClient::doStartCheckMd5()
{
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("The file already exists.\nChecking it is the same as local file."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("The file already exists.\nChecking it is the same as local file."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x001b1b8c
// SYMBOL: _ZN9AppClient32emitCloudDownloadErrorDialogShowE7QStringS0_
void AppClient::emitCloudDownloadErrorDialogShow(QString, QString msg)
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadErrorDialogShow(Icon_Type_Error, msg);
}
