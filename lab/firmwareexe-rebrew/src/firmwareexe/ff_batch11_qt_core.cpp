#include <QtCore/QString>
#include <QtCore/QMutex>
#include <QtCore/QCoreApplication>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtCore/QTimer>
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
    // _ZN10MainWindow16staticMetaObjectE @0x3d2c20 16B OBJECT GLOBAL
    // .rodata sec15 {super _ZN11QMainWindow16staticMetaObjectE,
    // stringdata _ZL29qt_meta_stringdata_MainWindow 4060B,
    // data _ZL23qt_meta_data_MainWindow 3040B, extra}; canonical
    // ff_batch8_singletons.cpp spelling (was undeclared here).
    static const QMetaObject staticMetaObject;
    // _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall}
    // (SMO word3); lone void* would type it 4B.
    static const void *const staticMetaObjectExtraData[2];
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    void emitErrorKlipper(QString msg);
    void errorKlipper(QString msg);
    void setPrinterStatus(bool a, bool b);
    void setOperationFilament(bool flag);
};

class SerialObject;

class Print : public QDialog {
public:
    // _ZN5Print16staticMetaObjectE @0x3dcca8 16B OBJECT GLOBAL
    // .rodata sec15 {super _ZN7QDialog16staticMetaObjectE,
    // stringdata _ZL24qt_meta_stringdata_Print 2281B,
    // data _ZL18qt_meta_data_Print 1920B, extra}; canonical
    // print_ui.cpp spelling (was undeclared here).
    static const QMetaObject staticMetaObject;
    // _ZN5Print25staticMetaObjectExtraDataE @0x3dde40 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall}
    // (SMO word3); lone void* would type it 4B.
    static const void *const staticMetaObjectExtraData[2];
    static Print *instPrint;
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static SelectDialog *instSelectDialog;
    // Icon_Type per ff_batch11_dialogs.cpp canonical enum (stock
    // ctor @0xcf34c first-arg store); ui +0x14 gives sizeof 0x18
    // (new #24 in closeWidget @0x1a65d0), matching stock.
    void *ui; // +0x14
    static const void *const staticMetaObjectExtraData[2]; // _ZN12SelectDialog25staticMetaObjectExtraDataE @0x3d8590 8B HIDDEN .rodata (SMO word3)
    SelectDialog(Icon_Type type, QString msg, QString okText, QString cancelText, QWidget *parent = 0);
};

// Canonical layout per ff_batch11_dialogs.cpp ChangeFilament
// (ctor @0x1a6cb4, doLoadProgress @0x1a5ee4, showFilamentType
// @0x1a5800) + header SMO @0x3e2c00 (super QWidget), sizeof 0x44:
// ui +0x14, m_timer +0x18, m_serial +0x1c (closeWidget loads
// [this+28]), m_targetTemp +0x20, m_retryCount +0x24, m_elapsedSec
// +0x28, m_isIdle +0x2c, pad +0x2d..0x33, m_filType +0x34,
// m_state +0x38, m_extrudeAmount +0x3c, m_feedRate +0x40.
// closeWidget below touches only m_isIdle/m_state/m_timer/
// m_serial; typing the remaining slots (former pad_20/pad_2d and
// void* ui) is offset-identical, so codegen is unchanged.
enum Filament_Type {
    Filament_Type_0 = 0,
    Filament_Type_1 = 1,
    Filament_Type_2 = 2,
    Filament_Type_3 = 3,
    Filament_Type_4 = 4,
    Filament_Type_5 = 5,
    Filament_Type_6 = 6,
    Filament_Type_7 = 7,
    Filament_Type_8 = 8,
    Filament_Type_9 = 9,
    Filament_Type_10 = 10,
    Filament_Type_11 = 11,
    Filament_Type_12 = 12
};
namespace Ui { class ChangeFilament; }
class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static const void *const staticMetaObjectExtraData[2]; // _ZN14ChangeFilament25staticMetaObjectExtraDataE @0x3e2ecc 8B HIDDEN .rodata (SMO word3 @0x3e2c00+12)
    Ui::ChangeFilament *ui; // +0x14
    QTimer *m_timer; // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp; // +0x20
    int m_retryCount; // +0x24
    int m_elapsedSec; // +0x28
    bool m_isIdle; // +0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    Filament_Type m_filType; // +0x34
    int m_state; // +0x38
    int m_extrudeAmount; // +0x3c
    int m_feedRate; // +0x40
    void initWidget();
    void closeWidget();
};

// Canonical class-owned header (include/classes/SerialObject.h):
// identical member offsets/names (m_flagSpeed +0x174 etc.) and the
// four setAsynGcodeAdjust* declarations below; replaces the former
// local duplicate layout (same 0x1e4 size, verified by rebrew test).
#include "../../include/classes/SerialObject.h"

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
// Canonical header (include/classes/WaitMovieDialog.h): identical
// offsets/types (ui +0x14 UiWaitMovieDialog*, m_movie +0x18 QMovie*,
// m_msg +0x1c QString, field_0x20..0x25 bools, pad_26, sizeof 0x28;
// ctor @0xd2320 evidence in header). Replaces the former local
// duplicate declaration; verified: new WaitMovieDialog allocates
// 0x28 and doStartCheckMd5 stays RELOC 188/188B (rebrew test).
#include "../../include/classes/WaitMovieDialog.h"

class AppClient : public QObject {
    // Stock _ZTI9AppClient @0x3e4c60 base slot = _ZTI7QObject
    // @0x6a14d8 (cf. moc_meta_object.cpp same derivation); plain-class
    // spelling contradicted both. This TU defines no AppClient data
    // members and no virtual, so codegen is unchanged (verified).
public:
    static const QMetaObject staticMetaObject;
    // _ZN9AppClient25staticMetaObjectExtraDataE @0x3e4ca8 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x26e751} (SMO word3 @0x3e3770+12; canonical spelling per moc_app_client.cpp:223, lone void* typed it 4B).
    static const void *const staticMetaObjectExtraData[2];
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

// --- ChangeFilament::closeWidget (stock @0x001a6570, 380B;
// candidate 372B, kept unanchored -- no toml row at this VA and
// `rebrew source rehome` refuses it (no function row), so do not
// add an ADDRESS anchor here: call order matches stock
// (accepted: setOperationFilament before the Print-null
// setPrinterStatus cross-jump @0x1a66c0; else: Print-null
// setPrinterStatus @0x1a66b6 before setOperationFilament) --
// the 8B shortfall is the EH cleanup island layout only;
// near-miss owner tracks the fix) ---
void ChangeFilament::closeWidget()
{
    if (!m_isIdle && m_state != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Type_Error,
            tr("Are you sure to\n cancel load?"),
            SelectDialog::tr("Yes"),
            SelectDialog::tr("No"),
            0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted) {
            return;
        }
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        initWidget();
    } else {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    }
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
