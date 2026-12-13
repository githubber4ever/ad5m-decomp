#include <QtCore/QString>
#include <QtCore/QMutex>
#include <QtCore/QCoreApplication>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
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
// (0x1b1a24 doStartCheckMd5 has no canonical FUNCTION row/file binding
// there — verification-only, `source rehome` dry-run: no function row —
// unlike the six bound siblings), so they must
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

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    void emitErrorKlipper(QString msg);
    void errorKlipper(QString msg);
};

class SerialObject {
public:
    // Canonical flat layout per serial_object.cpp (offsets verified by
    // `rebrew binary asm show` there and in ff_batch11_serial_app.cpp):
    // QObject base +0x00..0x07, then the typed head below; only the
    // spans this TU touches are split out, the rest stays pad so
    // async-adjust codegen (strb.w [r0,#0x174] @0xb6482 etc.) is unchanged.
    uint8_t pad0[0xd0];
    // PrintContinueConfig at +0xb4 (ff_batch11_serial_app.cpp
    // PrintContinueConfig: pad0 0x1c, m_speedPrinting cfg+0x1c,
    // pad1 to cfg+0x38; SerialObject+0xd0 = cfg+0x1c).
    int m_speedPrinting;              // +0xd0
    uint8_t padPower0b[0x18];         // +0xd4..0xeb
    QString m_powerCfgCoolLeftFan;    // +0xec (m_powerCfg.m_coolLeftFan)
    QString m_rightCoolFan;           // +0xf0 (m_powerCfg.m_coolRightFan)
    QString m_chamberFan;             // +0xf4 (m_powerCfg.m_chamberFan)
    QString m_powerCfgClearFan;       // +0xf8 (m_powerCfg.m_clearFan)
    QString m_zAdjustPrinting;        // +0xfc
    uint8_t padPower1[0x1c];          // +0x100..0x11b
    QString m_powerCfgStr;            // +0x11c (m_powerCfg.m_str)
    QMutex m_powerCfgMutex;           // +0x120 (loadPowerCfgFile @0xb78c2
                                      // adds.w r5,r0,#0x120; serial_object.cpp)
    QString m_powerStr;               // +0x124 (loadPowerCfgFile @0xb7910
                                      // add.w r0,r4,#0x124)
    uint8_t pad128[0x140 - 0x128];    // +0x128..0x13f
    int m_printFileTemperature;       // +0x140 (printFileTemperature
                                      // @0xb78b8 str.w r1,[r0,#0x140])
    uint8_t pad144[0x174 - 0x144];
    bool m_flagSpeed;          // +0x174
    bool m_flagZ;              // +0x175
    bool m_pad176;             // +0x176 (serial_object.cpp canonical name;
                               // no function accesses it; neighbouring
                               // async-adjust flags at 0xb6478..0xb6584)
    bool m_flagRightCoolFan;   // +0x177
    bool m_flagChamberFan;     // +0x178

    void sigDelayCmd(QString cmd);
    void setAsynGcodeAdjustSpeed(QString cmd);
    void setAsynGcodeAdjustZ(QString cmd);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString val);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString val);
};

// Canonical superclass QDialog (_ZTI15WaitMovieDialog base _ZTI7QDialog,
// ff_batch7_ui.cpp/settings_ui.cpp); show() slot unchanged via QWidget.
// ui/pads below are load-bearing for doStartCheckMd5 codegen
// (removing them drops it to NEAR_MATCHING 187/188B — verified):
// keep exactly as-is. setLabelText body lives in ff_batch7_ui.cpp
// (ui is UiLabel8* @+0x14 there).
class WaitMovieDialog : public QDialog {
public:
    void *ui; // +0x14 (Ui::WaitMovieDialog*; ff_batch7_ui.cpp setLabelText
              // dereferences ui->label_08 @0xd2128, skeleton type there)
    uint8_t pad_18[0x28 - 0x18];
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString text);
};

class AppClient {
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

// ADDRESS: FIRMWAREEXE 0x00044918
// SYMBOL: _ZN10MainWindow12errorKlipperE7QString
void MainWindow::errorKlipper(QString msg)
{
    emitErrorKlipper(msg);
}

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
    m_rightCoolFan = val;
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
