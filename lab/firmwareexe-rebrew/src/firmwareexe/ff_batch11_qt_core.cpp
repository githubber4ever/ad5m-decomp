#include <QtCore/QString>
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
// -I qt-4.8.6/include) recorded in rebrew-functions.toml, so they must
// never merge into the plain -O2 app_client.cpp TU (verified:
// doStartCheckMd5 drops to SIZE_MISMATCH 152B/188B there without real
// Qt headers) nor into -O0 ffsdk TUs. Canonical class homes
// (documented, not moved — each needs a `rebrew source rehome` row
// update plus compatible cflags, and rebrew-functions.toml is outside
// this lane's writable scope): MainWindow -> main_window.cpp,
// SerialObject -> serial_object.cpp, AppClient -> app_client.cpp
// (with Qt cflags); WaitMovieDialog is a helper declaration only
// here. Keep as-is until rehome is in scope.
enum Machine_Status {
    Machine_Status_Idle = 0
};

enum Icon_Type {
    Icon_Type_Error = 1 // ff_batch11_print_wifi.cpp: Icon_Type_Error=1, Icon_Type_Success=2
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
    uint8_t pad0[0xf0];
    QString m_rightCoolFan;    // +0xf0
    QString m_chamberFan;      // +0xf4
    uint8_t pad1[0x174 - 0xf8];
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
class WaitMovieDialog : public QDialog {
public:
    uint8_t pad_14[0x28 - 0x14];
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
