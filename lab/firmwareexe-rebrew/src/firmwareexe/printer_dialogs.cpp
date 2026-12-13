// Consolidated 2026-12-13: UnloadFilament (14 slots, 0x11f6a4-0x11f800),
// GuiderLevelPrint (4 slots, 0x191704-0x191c24) and GuiderWifi (8 slots,
// 0x23773c-0x23b348) bodies moved verbatim to ff_batch11_dialogs.cpp,
// interleaved by VA with their sibling slots there (same -O2 Qt TU;
// ff_batch11 GuiderWifi/UnloadFilament/GuiderLevelPrint classes are the
// canonical QDialog/QWidget layouts, printer_dialogs fake-QWidget
// field offsets preserved via added members). Bodies here removed to
// avoid duplicate VA annotations; rehome bindings with rebrew tooling.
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

// All three dialogs below derive from QDialog in firmwareExe
// (_ZTI* base _ZTI7QDialog in ff_batch9_qwidget_thunks.cpp;
// moc_metacall.cpp dispatches via QDialog::qt_metacall). The old
// QWidget base dropped the QDialog vtable slot, shifting every moc
// signal. QDialog adds no data members, so field offsets and
// close()/setVisible() calls here are unchanged.
class QDialog : public QWidget {
public:
    virtual void vdialog0();
};

// ============================================================
// CustomTemp
// ============================================================

class CustomTemp : public QDialog {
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

class PrintCompleteDialog : public QDialog { // _ZTI19PrintCompleteDialog base _ZTI7QDialog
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

class CompletePrintDialog : public QDialog { // _ZTI19CompletePrintDialog base _ZTI7QDialog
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

