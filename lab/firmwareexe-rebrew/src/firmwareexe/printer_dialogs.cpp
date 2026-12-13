// TU layout (consolidated, VA-sorted): -O2 dialog cluster, blocks by
// original TU (firmwareExe .symtab STT_FILE) in VA order:
// hotPlug.cpp HotPlug (0x000cd4bc), unloadFilament.cpp UnloadFilament
// (0x0011f6a4) + customTemp.cpp CustomTemp::on_cancel_clicked 0x0017d7d8,
// printCompleteDialog.cpp PrintCompleteDialog (0x000d146c),
// completePrintDialog.cpp CompletePrintDialog (0x002354a4),
// guiderLevelPrint.cpp GuiderLevelPrint (0x00191704),
// guiderWifi.cpp GuiderWifi (0x0023773c). Shared Qt stubs above are
// per-TU copies bound to this file; canonical singleton/layout notes stay
// at each class. Bodies unchanged; do not merge with -O0 TUs.

#include <stdint.h>
#include <pthread.h>
#include <stdio.h>
#include <list>

extern void qDebug(const char *, ...);

namespace Qt {
enum ConnectionType {
    AutoConnection = 0
};
} // namespace Qt

class QObject {
public:
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        Qt::ConnectionType type = Qt::AutoConnection);
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)

    bool close();
    void setEnabled(bool enable);
};

class QString {
public:
    void *d;
    ~QString();
    QString &operator=(const QString &other);
};

class QEventLoop {
public:
    enum ProcessEventsFlag { AllEvents = 0x00 };
};

template <typename Enum>
class QFlags {
public:
    int i;
    QFlags(Enum f) : i(f) {}
    QFlags(const QFlags &f) : i(f.i) {}
};

class QCoreApplication {
public:
    static void processEvents(QFlags<QEventLoop::ProcessEventsFlag> flags = QEventLoop::AllEvents);
};

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

// ============================================================
// HotPlug
// ============================================================

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

// Stock thread entry is hotPlugMonitor (@0xcea64, _Z14hotPlugMonitorPv):
// HotPlug::start passes 0xcea64 as pthread start routine (0xce672).
extern void *hotPlugMonitor(void *arg);

class HotPlug {
public:
    uint8_t pad0[8];
    pthread_t m_thread; // +0x08

    void cameraNotifyEvent(dev_action_t action);
    void StartSearchUdisk();
    bool stop();
    void emitCameraNotifyEvent(dev_action_t action);
    bool start();
};

// ADDRESS: FIRMWAREEXE 0x000cd4bc
bool HotPlug::stop()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000cd4d8
void HotPlug::emitCameraNotifyEvent(dev_action_t action)
{
    cameraNotifyEvent(action);
}

// ADDRESS: FIRMWAREEXE 0x000ce668
bool HotPlug::start()
{
    if (m_thread != 0) {
        return true;
    }
    if (pthread_create(&m_thread, 0, hotPlugMonitor, this) != 0) {
        perror("HotPlug pthread_create failed");
        return false;
    }
    StartSearchUdisk();
    qDebug("HotPlug start success");
    return true;
}

// ============================================================
// PrintCompleteDialog & CompletePrintDialog
// ============================================================

class PrintCompleteDialog : public QWidget {
public:
    void sig_confirm();
    void sig_next();
    void sig_close();

    void on_confirm_clicked();
    void on_next_clicked();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000d146c
void PrintCompleteDialog::on_confirm_clicked()
{
    setVisible(false);
    sig_confirm();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d1488
void PrintCompleteDialog::on_next_clicked()
{
    setVisible(false);
    sig_next();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d14a4
void PrintCompleteDialog::on_close_clicked()
{
    setVisible(false);
    sig_close();
    close();
}

// ============================================================
// UnloadFilament
// ============================================================

enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};

class SelectFilament : public QWidget {
public:
    // firmwareExe .symtab: _ZN14SelectFilament18instSelectFilamentE
    // @0x6a2068, OBJECT GLOBAL sec26 (.bss), size 4. No SelectFilament::instSelectFilament
    // symbol exists; UnloadFilament::on_showFilamentType_clicked loads
    // 0x6a2068 (0x11f6aa).
    static SelectFilament *instSelectFilament;
    uint8_t pad0[0x1c];
    SelectFilament(QWidget *parent = 0);
};

// Complete declaration before UnloadFilament (definition of
// on_cancel_clicked stays in the customTemp.cpp block below, VA order):
// UnloadFilament's slots reference the CustomTemp singleton.
class CustomTemp : public QWidget {
public:
    // complete-type forward copy of the singleton declaration below;
    // instCustomTemp storage/definition unchanged.
    static CustomTemp *instCustomTemp;
    uint8_t pad0_fwd[0x20];
    CustomTemp(QWidget *parent = 0);
    void on_cancel_clicked();
};

class UnloadFilament : public QWidget {
public:
    uint8_t pad0[0x1c];
    int m_targetTemp; // +0x20

    void closeWidget();
    void showFilamentType(Filament_Type type);

    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnPA_clicked();
    void on_btnPAHT_clicked();
    void on_btnPA_CF_clicked();
    void on_btnPET_CF_clicked();
    void on_defineType_clicked();
    void getTempValue(int temp);
};

// ADDRESS: FIRMWAREEXE 0x0011f6a4
void UnloadFilament::on_close_clicked()
{
    closeWidget();
}

// ADDRESS: FIRMWAREEXE 0x0011f6a8
void UnloadFilament::on_showFilamentType_clicked()
{
    if (!SelectFilament::instSelectFilament) {
        SelectFilament::instSelectFilament = new SelectFilament(0);
        SelectFilament::instSelectFilament->setVisible(true);
        QObject::connect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                         this, "1confirmType(Filament_Type,int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011f704
void UnloadFilament::confirmType(Filament_Type type, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                        this, "1confirmType(Filament_Type,int)");
    showFilamentType(type);
    m_targetTemp = temp;
}

// ADDRESS: FIRMWAREEXE 0x0011f738
void UnloadFilament::on_btnPLA_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA);
}

// ADDRESS: FIRMWAREEXE 0x0011f744
void UnloadFilament::on_btnPLA_CF_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f750
void UnloadFilament::on_btnABS_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_ABS);
}

// ADDRESS: FIRMWAREEXE 0x0011f75c
void UnloadFilament::on_btnPETG_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_PETG);
}

// ADDRESS: FIRMWAREEXE 0x0011f768
void UnloadFilament::on_btnPETG_CF_clicked()
{
    m_targetTemp = 250;
    showFilamentType(Filament_PETG_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f774
void UnloadFilament::on_btnPA_clicked()
{
    m_targetTemp = 260;
    showFilamentType(Filament_PA);
}

// ADDRESS: FIRMWAREEXE 0x0011f780
void UnloadFilament::on_btnPAHT_clicked()
{
    m_targetTemp = 280;
    showFilamentType(Filament_PAHT);
}

// ADDRESS: FIRMWAREEXE 0x0011f78c
void UnloadFilament::on_btnPA_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f798
void UnloadFilament::on_btnPET_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PET_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f7a4
void UnloadFilament::on_defineType_clicked()
{
    if (!CustomTemp::instCustomTemp) {
        CustomTemp::instCustomTemp = new CustomTemp(0);
        CustomTemp::instCustomTemp->setVisible(true);
        QObject::connect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                         this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011f800
void UnloadFilament::getTempValue(int temp)
{
    m_targetTemp = temp;
    showFilamentType(Filament_Custom);
    QObject::disconnect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                        this, "1getTempValue(int)");
}

// ============================================================
// CustomTemp
// ============================================================

// Class declared above (before UnloadFilament); address-anchored body here.
// firmwareExe .symtab: _ZN10CustomTemp14instCustomTempE @0x6a2190,
// OBJECT GLOBAL sec26 (.bss), size 4. No CustomTemp::instCustomTemp symbol exists;
// UnloadFilament::on_defineType_clicked loads 0x6a2190 (0x11f7a6).

// ADDRESS: FIRMWAREEXE 0x0017d7d8
void CustomTemp::on_cancel_clicked()
{
    close();
}

// ============================================================
// GuiderWifi & GuiderLevelPrint
// ============================================================

namespace WIFINAMESPACE {
struct wifi_ap_t {
    uint8_t data[4];
};
struct WifiInfo {
    uint8_t data[4];
};
class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
    void scan(std::list<wifi_ap_t> &list);
};
} // namespace WIFINAMESPACE

struct Ui_GuiderLevelPrint {
    QWidget *w0;  // +0x00
    uint8_t pad0[4];
    QWidget *w8;  // +0x08
    uint8_t pad1[0x14];
    QWidget *w20; // +0x20
};

class GuiderStart : public QWidget {
public:
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT _ZN11GuiderStart15instGuiderStartE @0x6a2214.
    // No GuiderStart::instGuiderStart symbol exists; GuiderLevelPrint::on_back_clicked loads 0x6a2214 (0x191be2).
    static GuiderStart *instGuiderStart;
    uint8_t pad0[0x14];
    GuiderStart(QWidget *parent = 0);
};

class GuiderFilament : public QWidget {
public:
    // _ZN14GuiderFilament18instGuiderFilamentE @0x6a2228, 4B .bss.
    // No GuiderFilament::instGuiderFilament symbol exists; GuiderLevelPrint::on_zAutoStop_clicked loads 0x6a2228 (0x191706).
    static GuiderFilament *instGuiderFilament;
    uint8_t pad0[0x3c];
    GuiderFilament(QWidget *parent = 0);
};

class GuiderLevelPrint : public QWidget {
public:
    // firmwareExe .symtab: _ZN16GuiderLevelPrint20instGuiderLevelPrintE
    // @0x6a223c, OBJECT GLOBAL sec26 (.bss), size 4. No GuiderLevelPrint::instGuiderLevelPrint
    // symbol exists; GuiderWifi::on_drop_clicked loads 0x6a223c (0x237baa).
    static GuiderLevelPrint *instGuiderLevelPrint;
    uint8_t pad0[0x10];
    Ui_GuiderLevelPrint *ui; // +0x14
    uint8_t pad1[0x150];

    GuiderLevelPrint(QWidget *parent = 0);
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_back_clicked();
    void on_drop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00191704
void GuiderLevelPrint::on_zAutoStop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// ADDRESS: FIRMWAREEXE 0x0019174c
void GuiderLevelPrint::on_zAutoAgain_clicked()
{
    ui->w20->setVisible(true);
    ui->w8->setVisible(false);
    ui->w0->setVisible(false);
    QTimer::singleShot(10, this, "1doAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x00191be0
void GuiderLevelPrint::on_back_clicked()
{
    if (!GuiderStart::instGuiderStart) {
        GuiderStart::instGuiderStart = new GuiderStart(0);
    }
    GuiderStart::instGuiderStart->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00191c24
void GuiderLevelPrint::on_drop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

class CompletePrintDialog : public QWidget {
public:
    void sig_next();
    void sig_close();

    void setStateClear();
    void on_close_clicked();
    void on_next_clicked();
};

// ADDRESS: FIRMWAREEXE 0x002354a4
void CompletePrintDialog::setStateClear()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354b8
void CompletePrintDialog::on_close_clicked()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354cc
void CompletePrintDialog::on_next_clicked()
{
    sig_next();
    close();
}

// firmwareExe .symtab: _ZN15WaitMovieDialog19instWaitMovieDialogE
// @0x6a1dfc, OBJECT GLOBAL sec26 (.bss), size 4. No WaitMovieDialog::instWaitMovieDialog
// symbol exists; GuiderWifi::closeOneLabelDialog @0x23773c loads 0x6a1dfc
// (movw 0x1dfc / movt 0x6a). Declared via WaitMovieDialog so the
// reference emits the same anchor as sibling TUs (ff_batch8_final_o2.cpp).
class WaitMovieDialog : public QWidget {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

struct Ui_GuiderWifi {
    uint8_t pad0[0x34];
    QWidget *w34; // +0x34
};

class GuiderWifi : public QWidget {
public:
    uint8_t pad0[0x10];
    Ui_GuiderWifi *ui;                          // +0x14
    uint8_t pad1[0x10];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> 0x30)
    uint8_t pad2[0x08];
    QString m_connectedSsid;                    // +0x38 (changeUIForWIFIConnected @0x237b80: strb [r4,#0x78]=1 after assign)
    WIFINAMESPACE::WifiInfo m_wifiInfo;         // +0x3c (4B -> 0x40)
    uint8_t pad3[0x24];
    WIFINAMESPACE::Wifi *m_wifi;                // +0x64 (doInitWifi @0x237600)
    bool m_isScanning;                          // +0x68 (endInitWiFiListAndShow @0x237820: strb [r4,#0x68]=0)
    uint8_t pad4[3];
    int m_pageIndex;                            // +0x6c
    uint8_t pad5[8];
    bool m_isConnecting;                        // +0x78 (ff_batch11_dialogs.cpp canonical GuiderWifi)

    void sig_hideOneLableDialog();
    void changeUIForWIFIConnecting();
    void getWIFIList();
    void getShowList(int page);

    void closeOneLabelDialog();
    void endInitWiFiListAndShow();
    void closeKeyboard();
    void enableSwitch();
    void changeUIForWIFIConnected(QString ssid);
    void on_drop_clicked();
    void connectedEapWifi();
    void startInitWiFiList();
};

// ADDRESS: FIRMWAREEXE 0x0023773c
void GuiderWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00237820
void GuiderWifi::endInitWiFiListAndShow()
{
    sig_hideOneLableDialog();
    m_isScanning = false;
}

// ADDRESS: FIRMWAREEXE 0x00237830
void GuiderWifi::closeKeyboard()
{
    ui->w34->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x0023783c
void GuiderWifi::enableSwitch()
{
    ui->w34->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x00237b80
void GuiderWifi::changeUIForWIFIConnected(QString ssid)
{
    m_connectedSsid = ssid;
    m_isConnecting = true;
    QTimer::singleShot(1000, this, "1on_drop_clicked()");
}

// ADDRESS: FIRMWAREEXE 0x00237ba8
void GuiderWifi::on_drop_clicked()
{
    if (!GuiderLevelPrint::instGuiderLevelPrint) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0023817c
void GuiderWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_wifiInfo);
}

// ADDRESS: FIRMWAREEXE 0x0023b348
void GuiderWifi::startInitWiFiList()
{
    m_wifi->scan(m_apList);
    getWIFIList();
    getShowList(m_pageIndex);
}
