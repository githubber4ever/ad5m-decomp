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
    // Stock slot 4 (see ff_batch7_ui2.cpp QWidget layout).
    virtual void hide();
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
// CustomTemp
// ============================================================

class CustomTemp : public QWidget {
public:
    uint8_t pad0[0x20];

    CustomTemp(QWidget *parent = 0);
    void on_cancel_clicked();
    // firmwareExe .symtab: _ZN10CustomTemp14instCustomTempE @0x6a2190,
    // OBJECT GLOBAL sec26 (.bss), size 4. No g_customTemp symbol exists
    // (see ff_batch7_extra.cpp SelectFilament::on_defineType_clicked).
    static CustomTemp *instCustomTemp;
};

// ADDRESS: FIRMWAREEXE 0x0017d7d8
// SYMBOL: _ZN10CustomTemp17on_cancel_clickedEv
void CustomTemp::on_cancel_clicked()
{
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
    uint8_t pad0[0x1c];
    SelectFilament(QWidget *parent = 0);
    // firmwareExe .symtab: _ZN14SelectFilament18instSelectFilamentE
    // @0x6a2068, OBJECT GLOBAL sec26 (.bss), size 4. No g_selectFilament
    // symbol exists (see ff_batch7_extra.cpp / ff_batch8_ui_dialogs.cpp,
    // LoadFilament::on_showFilamentType_clicked loads 0x6a2068).
    static SelectFilament *instSelectFilament;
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
// SYMBOL: _ZN14UnloadFilament16on_close_clickedEv
void UnloadFilament::on_close_clicked()
{
    closeWidget();
}

// ADDRESS: FIRMWAREEXE 0x0011f6a8
// SYMBOL: _ZN14UnloadFilament27on_showFilamentType_clickedEv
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
// SYMBOL: _ZN14UnloadFilament11confirmTypeE13Filament_Typei
void UnloadFilament::confirmType(Filament_Type type, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                        this, "1confirmType(Filament_Type,int)");
    showFilamentType(type);
    m_targetTemp = temp;
}

// ADDRESS: FIRMWAREEXE 0x0011f738
// SYMBOL: _ZN14UnloadFilament17on_btnPLA_clickedEv
void UnloadFilament::on_btnPLA_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA);
}

// ADDRESS: FIRMWAREEXE 0x0011f744
// SYMBOL: _ZN14UnloadFilament20on_btnPLA_CF_clickedEv
void UnloadFilament::on_btnPLA_CF_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f750
// SYMBOL: _ZN14UnloadFilament17on_btnABS_clickedEv
void UnloadFilament::on_btnABS_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_ABS);
}

// ADDRESS: FIRMWAREEXE 0x0011f75c
// SYMBOL: _ZN14UnloadFilament18on_btnPETG_clickedEv
void UnloadFilament::on_btnPETG_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_PETG);
}

// ADDRESS: FIRMWAREEXE 0x0011f768
// SYMBOL: _ZN14UnloadFilament21on_btnPETG_CF_clickedEv
void UnloadFilament::on_btnPETG_CF_clicked()
{
    m_targetTemp = 250;
    showFilamentType(Filament_PETG_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f774
// SYMBOL: _ZN14UnloadFilament16on_btnPA_clickedEv
void UnloadFilament::on_btnPA_clicked()
{
    m_targetTemp = 260;
    showFilamentType(Filament_PA);
}

// ADDRESS: FIRMWAREEXE 0x0011f780
// SYMBOL: _ZN14UnloadFilament18on_btnPAHT_clickedEv
void UnloadFilament::on_btnPAHT_clicked()
{
    m_targetTemp = 280;
    showFilamentType(Filament_PAHT);
}

// ADDRESS: FIRMWAREEXE 0x0011f78c
// SYMBOL: _ZN14UnloadFilament19on_btnPA_CF_clickedEv
void UnloadFilament::on_btnPA_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f798
// SYMBOL: _ZN14UnloadFilament20on_btnPET_CF_clickedEv
void UnloadFilament::on_btnPET_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PET_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f7a4
// SYMBOL: _ZN14UnloadFilament21on_defineType_clickedEv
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
// SYMBOL: _ZN14UnloadFilament12getTempValueEi
void UnloadFilament::getTempValue(int temp)
{
    m_targetTemp = temp;
    showFilamentType(Filament_Custom);
    QObject::disconnect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                        this, "1getTempValue(int)");
}

// ============================================================
// HotPlug
// ============================================================

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

extern void *hotplug_thread_proc(void *arg);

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
// SYMBOL: _ZN7HotPlug4stopEv
bool HotPlug::stop()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000cd4d8
// SYMBOL: _ZN7HotPlug21emitCameraNotifyEventE12dev_action_t
void HotPlug::emitCameraNotifyEvent(dev_action_t action)
{
    cameraNotifyEvent(action);
}

// ADDRESS: FIRMWAREEXE 0x000ce668
// SYMBOL: _ZN7HotPlug5startEv
bool HotPlug::start()
{
    if (m_thread != 0) {
        return true;
    }
    if (pthread_create(&m_thread, 0, hotplug_thread_proc, this) != 0) {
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
// SYMBOL: _ZN19PrintCompleteDialog18on_confirm_clickedEv
void PrintCompleteDialog::on_confirm_clicked()
{
    setVisible(false);
    sig_confirm();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d1488
// SYMBOL: _ZN19PrintCompleteDialog15on_next_clickedEv
void PrintCompleteDialog::on_next_clicked()
{
    setVisible(false);
    sig_next();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d14a4
// SYMBOL: _ZN19PrintCompleteDialog16on_close_clickedEv
void PrintCompleteDialog::on_close_clicked()
{
    setVisible(false);
    sig_close();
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
// SYMBOL: _ZN19CompletePrintDialog13setStateClearEv
void CompletePrintDialog::setStateClear()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354b8
// SYMBOL: _ZN19CompletePrintDialog16on_close_clickedEv
void CompletePrintDialog::on_close_clicked()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354cc
// SYMBOL: _ZN19CompletePrintDialog15on_next_clickedEv
void CompletePrintDialog::on_next_clicked()
{
    sig_next();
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
    uint8_t pad0[0x14];
    GuiderStart(QWidget *parent = 0);
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT
    // _ZN11GuiderStart15instGuiderStartE @0x6a2214. No g_guiderStart
    // symbol exists (see ff_batch7_app.cpp).
    static GuiderStart *instGuiderStart;
};

class GuiderFilament : public QWidget {
public:
    uint8_t pad0[0x3c];
    GuiderFilament(QWidget *parent = 0);
    // firmwareExe .symtab: _ZN14GuiderFilament18instGuiderFilamentE
    // @0x6a2228 size 4 .bss. No g_guiderFilament symbol exists
    // (see ff_batch8_ui_dialogs.cpp).
    static GuiderFilament *instGuiderFilament;
};

class GuiderLevelPrint : public QWidget {
public:
    uint8_t pad0[0x10];
    Ui_GuiderLevelPrint *ui; // +0x14
    uint8_t pad1[0x150];

    // firmwareExe .symtab: _ZN16GuiderLevelPrint20instGuiderLevelPrintE
    // @0x6a223c, 4B .bss. No g_guiderLevelPrint symbol exists
    // (see ff_batch7_app.cpp).
    static GuiderLevelPrint *instGuiderLevelPrint;
    GuiderLevelPrint(QWidget *parent = 0);
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_back_clicked();
    void on_drop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00191704
// SYMBOL: _ZN16GuiderLevelPrint20on_zAutoStop_clickedEv
void GuiderLevelPrint::on_zAutoStop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// ADDRESS: FIRMWAREEXE 0x0019174c
// SYMBOL: _ZN16GuiderLevelPrint21on_zAutoAgain_clickedEv
void GuiderLevelPrint::on_zAutoAgain_clicked()
{
    ui->w20->setVisible(true);
    ui->w8->setVisible(false);
    ui->w0->setVisible(false);
    QTimer::singleShot(10, this, "1doAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x00191be0
// SYMBOL: _ZN16GuiderLevelPrint15on_back_clickedEv
void GuiderLevelPrint::on_back_clicked()
{
    if (!GuiderStart::instGuiderStart) {
        GuiderStart::instGuiderStart = new GuiderStart(0);
    }
    GuiderStart::instGuiderStart->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00191c24
// SYMBOL: _ZN16GuiderLevelPrint15on_drop_clickedEv
void GuiderLevelPrint::on_drop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// GuiderWifi::closeOneLabelDialog closes this TU-class's own label
// dialog via WaitMovieDialog::instWaitMovieDialog (see
// ff_batch11_dialogs.cpp openOneLabelDialog @0x00237754 and
// ff_batch7_ui2.cpp NetworkWifi::closeOneLabelDialog @0xdc678: load
// _ZN15WaitMovieDialog19instWaitMovieDialogE @0x6a1dfc, size 4, .bss).
// No g_oneLableDialog symbol exists; OneLableDialog's own singleton
// _ZN14OneLableDialog20instOneLableDialogE is a distinct static used
// by MainWindow (ff_batch11_mainwindow.cpp).

struct Ui_GuiderWifi {
    uint8_t pad0[0x34];
    QWidget *w34; // +0x34
};

class WaitMovieDialog : public QWidget {
public:
    // _ZN15WaitMovieDialog19instWaitMovieDialogE @0x6a1dfc, size 4,
    // .bss (see ff_batch7_ui2.cpp NetworkWifi::closeOneLabelDialog,
    // ff_batch11_dialogs.cpp GuiderWifi::openOneLabelDialog).
    static WaitMovieDialog *instWaitMovieDialog;
};

class GuiderWifi : public QWidget {
public:
    uint8_t pad0[0x10];
    Ui_GuiderWifi *ui;                          // +0x14
    uint8_t pad1[0x10];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> 0x30)
    uint8_t pad2[0x08];
    QString m_connectedSsid;                    // +0x38
    WIFINAMESPACE::WifiInfo m_wifiInfo;         // +0x3c (4B -> 0x40)
    uint8_t pad3[0x24];
    WIFINAMESPACE::Wifi *m_wifi;                // +0x64
    bool m_isScanning;                          // +0x68
    uint8_t pad4[3];
    int m_pageIndex;                            // +0x6c
    uint8_t pad5[8];
    bool m_isConnected;                         // +0x78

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
// SYMBOL: _ZN10GuiderWifi19closeOneLabelDialogEv
void GuiderWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        QWidget *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        w->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x00237820
// SYMBOL: _ZN10GuiderWifi22endInitWiFiListAndShowEv
void GuiderWifi::endInitWiFiListAndShow()
{
    sig_hideOneLableDialog();
    m_isScanning = false;
}

// ADDRESS: FIRMWAREEXE 0x00237830
// SYMBOL: _ZN10GuiderWifi13closeKeyboardEv
void GuiderWifi::closeKeyboard()
{
    ui->w34->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x0023783c
// SYMBOL: _ZN10GuiderWifi12enableSwitchEv
void GuiderWifi::enableSwitch()
{
    ui->w34->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x00237b80
// SYMBOL: _ZN10GuiderWifi24changeUIForWIFIConnectedE7QString
void GuiderWifi::changeUIForWIFIConnected(QString ssid)
{
    m_connectedSsid = ssid;
    m_isConnected = true;
    QTimer::singleShot(1000, this, "1on_drop_clicked()");
}

// ADDRESS: FIRMWAREEXE 0x00237ba8
// SYMBOL: _ZN10GuiderWifi15on_drop_clickedEv
void GuiderWifi::on_drop_clicked()
{
    if (!GuiderLevelPrint::instGuiderLevelPrint) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0023817c
// SYMBOL: _ZN10GuiderWifi16connectedEapWifiEv
void GuiderWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_wifiInfo);
}

// ADDRESS: FIRMWAREEXE 0x0023b348
// SYMBOL: _ZN10GuiderWifi17startInitWiFiListEv
void GuiderWifi::startInitWiFiList()
{
    m_wifi->scan(m_apList);
    getWIFIList();
    getShowList(m_pageIndex);
}
