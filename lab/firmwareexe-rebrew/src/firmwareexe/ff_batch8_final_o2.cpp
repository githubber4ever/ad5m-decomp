#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <string>

// TU layout: residual -O2 first-party functions in firmwareExe
// .symtab VA order (ShowFileList 0x684c4, Settings 0x79b20,
// WIFINAMESPACE 0xd3790, DownLoadFile 0x16be24, OrcaMulticast
// 0x20ff48, CameraFacade 0x23153c, GuiderWifi 0x23c80c). Shared
// stub prelude above; no class body here owns sibling batch TUs.
// Settings::showStepDetail 0x79b20 is VA-interior to the Settings
// block in ff_batch11_kb_temp.cpp (0x75674-0x7bcb4, same -O2 flags);
// kept here only because its toml binding is owned outside this
// lane (see ff_batch11_kb_temp.cpp consolidation audit) -- the
// non-derived Settings stub below is load-bearing for the match
// (deriving from QDialog regresses NEAR_MATCHING).
class QObject {
public:
    virtual ~QObject();
};

class QCoreApplication {
public:
    struct ProcessEventsFlags {
        int i;
        ProcessEventsFlags(int f = 0) : i(f) {}
    };
    static void processEvents(const ProcessEventsFlags &flags = ProcessEventsFlags());
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QRect {
public:
    int x1, y1, x2, y2;
    QRect(int left, int top, int width, int height)
        : x1(left), y1(top), x2(left + width - 1), y2(top + height - 1) {}
};

class QString {
public:
    void *d;
};

template <typename T>
class QList {
public:
    void *d;
    int indexOf(const T &t, int from = 0) const;
};

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
    void setGeometry(const QRect &r);
};

// _ZTI15WaitMovieDialog @0x3d8a4c (12B, .rodata) base word 0x6a17f0 =
// _ZTI7QDialog. QDialog adds no data members and setVisible overrides
// the QWidget slot above, so close()/setVisible codegen is unchanged.
class QDialog : public QWidget {
public:
    void setVisible(bool visible);
};

class QAbstractButton : public QWidget {
public:
    void setChecked(bool checked);
};

// QCheckBox at same offsets verified in ff_batch11_print_wifi.cpp
// ShowFileList layout (m_checkBox +0x74, m_selectedList +0x14,
// m_bSelectMode +0xd8). QCheckBox derives QAbstractButton; setChecked/
// setVisible vslots unchanged, so ARM codegen identical.
class QCheckBox : public QAbstractButton {
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    ~Mutex() throw();
};
}

// ============================================================
// ShowFileList::refreshCheckBox
// ============================================================

// _ZTI12ShowFileList @0x3d5250 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. ff_batch11_print_wifi.cpp canonical layout).
// Kept non-derived here: deriving from this TU's QDialog stub adds a
// vtable level and regresses refreshCheckBox (verified SIZE_MISMATCH);
// offsets below match the QDialog-derived canonical layout.
class ShowFileList {
public:
    uint8_t pad0[0x14];
    QList<QString> m_selectedList;  // +0x14 (ff_batch11_print_wifi.cpp)
    uint8_t pad1[0x5c];
    QCheckBox *m_checkBox[6];       // +0x74 .. +0x8c (ff_batch11_print_wifi.cpp)
    uint8_t pad2[0x4c];
    bool m_bSelectMode;             // +0xd8 (ff_batch11_print_wifi.cpp)

    void refreshCheckBox(int idx, const QString &name);
};

// ADDRESS: FIRMWAREEXE 0x000684c4
// SYMBOL: _ZN12ShowFileList15refreshCheckBoxEiRK7QString
void ShowFileList::refreshCheckBox(int idx, const QString &name)
{
    if ((unsigned int)idx > 5)
        return;
    if (!m_bSelectMode) {
        m_checkBox[idx]->setVisible(false);
        return;
    }
    m_checkBox[idx]->setChecked(m_selectedList.indexOf(name) >= 0);
    m_checkBox[idx]->setVisible(true);
}

// ============================================================
// Settings::showStepDetail
// ============================================================

// _ZTI8Settings @0x3d5f00 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. settings_ui.cpp canonical layout). Ui field names
// are the Ui_Settings::setupUi @0x834c4 objectNames at those offsets
// (settings_ui.cpp): +0xe0 "framePrePrint" (QFrame), +0xfc "line",
// +0x100 "step4" (QToolButton), +0x104 "step4_tip" (QLabel) -- all
// setVisible/move/setGeometry targets here, QWidget-typed as there.
// Kept non-derived here for the same vtable-level reason as
// ShowFileList above (showStepDetail regresses NEAR_MATCHING).
class Settings {
public:
    struct Ui {
        void *pad0[56];
        QWidget *framePrePrint; // +0xe0 "framePrePrint"
        void *pad1[6];
        QWidget *line;          // +0xfc "line"
        QWidget *step4;         // +0x100 "step4"
        QWidget *step4_tip;     // +0x104 "step4_tip"
    };
    uint8_t pad0[0x18];
    Ui *ui;              // +0x18
    uint8_t pad1[0x1c0];
    bool m_levelChecked;      // +0x1dc: same Settings offset toggled by on_btnBoxLevel_clicked (0x7bae0)
    bool m_vitrationChecked;  // +0x1dd: same Settings offset toggled by on_btnBoxVitration_clicked (0x7bbd0)

    void showStepDetail();
};

// ADDRESS: FIRMWAREEXE 0x00079b20
// SYMBOL: _ZN8Settings14showStepDetailEv
void Settings::showStepDetail()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->framePrePrint->move(0, 160);
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->line->setGeometry(QRect(77, 20, 540, 1));
    } else {
        ui->framePrePrint->move(80, 160);
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->line->setGeometry(QRect(77, 20, 360, 1));
    }
}

// ============================================================
// WIFINAMESPACE::isCountryKeyLine
// ============================================================

namespace WIFINAMESPACE {
bool isCountryKeyLine(const std::string &line);
}
// ADDRESS: FIRMWAREEXE 0x000d3790
// SYMBOL: _ZN13WIFINAMESPACE16isCountryKeyLineERKSs
bool WIFINAMESPACE::isCountryKeyLine(const std::string &line)
{
    size_t pos = line.find("country=");
    if (pos == std::string::npos)
        return false;
    for (size_t i = 0; i < pos; ++i) {
        if (line[i] != ' ' && line[i] != '\t')
            return false;
    }
    return true;
}

class Utils {
public:
    static bool isThreadExists(unsigned long tid);
};

// ============================================================
// DownLoadFile::downloadSaveToStr
// ============================================================

extern "C" {
void *curl_easy_init(void);
int curl_easy_setopt(void *curl, int opt, ...);
int curl_easy_perform(void *curl);
void curl_easy_cleanup(void *curl);
void curl_global_cleanup(void);
int curl_global_init(long flags);
}

class DownLoadFile {
public:
    // Canonical per ff_batch7_net.cpp: ctor 0x16c21c stores arg1
    // [r0,#0] / arg2 [r5,#4]; get/setTimeout @0x16bdb4/0x16bdd0 use
    // +0x00, get/setConnectTime @0x16bdec/0x16be08 use +0x04. This
    // TU's downloadSaveToStr @0x16be3e loads [r6,#4] for
    // CURLOPT_TIMEOUT (78): stock checks the
    // same +0x04 word it passes (bug-for-bug: the connect-time value
    // is used as the timeout here, unlike postFormData which passes
    // its r5 argument). Typed `long` (not int) per the
    // getTimeout/setTimeoutEl mangling.
    long m_timeout;       // +0x00
    long m_connectTime;   // +0x04
    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    int downloadSaveToStr(const char *url, char *out);
};

// ADDRESS: FIRMWAREEXE 0x0016be24
// SYMBOL: _ZN12DownLoadFile17downloadSaveToStrEPKcPc
int DownLoadFile::downloadSaveToStr(const char *url, char *out)
{
    int ret = -1;
    void *curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, 10002, url);
        if (m_connectTime > 0) {
            curl_easy_setopt(curl, 78, m_connectTime);
        }
        curl_easy_setopt(curl, 64, 0);
        curl_easy_setopt(curl, 81, 0);
        curl_easy_setopt(curl, 20011, write_func_buf);
        curl_easy_setopt(curl, 10001, out);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// ============================================================
// OrcaMulticast::stop
// ============================================================

class OrcaMulticast {
public:
    uint8_t pad[0x3c];
    pthread_t m_tid; // +0x3c
    int m_fd1;       // +0x40
    int m_fd2;       // +0x44
    int m_fd3;       // +0x48
    int m_fd4;       // +0x4c

    int stop();
};

// ADDRESS: FIRMWAREEXE 0x0020ff48
// SYMBOL: _ZN13OrcaMulticast4stopEv
int OrcaMulticast::stop()
{
    if (Utils::isThreadExists(m_tid)) {
        pthread_cancel(m_tid);
        pthread_join(m_tid, 0);
        m_tid = 0;
    }
    if (m_fd1 > 0) {
        shutdown(m_fd1, SHUT_RDWR);
        close(m_fd1);
        m_fd1 = 0;
    }
    if (m_fd2 > 0) {
        shutdown(m_fd2, SHUT_RDWR);
        close(m_fd2);
        m_fd2 = 0;
    }
    if (m_fd3 > 0) {
        shutdown(m_fd3, SHUT_RDWR);
        close(m_fd3);
        m_fd3 = 0;
    }
    if (m_fd4 > 0) {
        shutdown(m_fd4, SHUT_RDWR);
        close(m_fd4);
        m_fd4 = 0;
    }
    puts("OrcaMulticast::stop");
    return 0;
}

// ============================================================
// CameraFacade::~CameraFacade
// ============================================================

class CameraBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CameraBase() throw(); // D0 at +0x10
};

class CameraFacade : public QObject {
public:
    void *m_dptr;           // +0x04
    ffsdk::Mutex m_m1;      // +0x08
    ffsdk::Mutex m_m2;      // +0x20
    ffsdk::Mutex m_m3;      // +0x38
    ffsdk::Mutex m_m4;      // +0x50
    ffsdk::Mutex m_m5;      // +0x68
    ffsdk::Mutex m_m6;      // +0x80
    uint32_t pad98;         // +0x98
    CameraBase *m_camera;   // +0x9c

    void closeCamera() throw();
    virtual ~CameraFacade();
};

// ADDRESS: FIRMWAREEXE 0x0023153c
// SYMBOL: _ZN12CameraFacadeD1Ev
CameraFacade::~CameraFacade()
{
    if (m_camera) {
        closeCamera();
        delete m_camera;
        m_camera = 0;
    }
}


// ============================================================
// GuiderWifi::hideOneLableDialog
// ============================================================

// firmwareExe .symtab: _ZN15WaitMovieDialog19instWaitMovieDialogE
// @0x6a1dfc, OBJECT GLOBAL sec26 (.bss), size 4. No g_oneLableDialog
// symbol exists (see ff_batch7_ui2.cpp NetworkWifi::closeOneLabelDialog
// @0xdc678 and ff_batch11_dialogs.cpp GuiderWifi::openOneLabelDialog
// @0x00237754, both load 0x6a1dfc). Declared via WaitMovieDialog below
// so the reference emits the same anchor as the sibling TUs.
class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

// _ZTI10GuiderWifi @0x3e6928 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. ff_batch11_dialogs.cpp). Ui field names are the
// Ui_GuiderWifi::setupUi @0x23e188 objectNames at those offsets:
// +0x00 "heatWidget", +0x14 "widgetPage" (stores at +0/+0x14 in
// setupUi; hideOneLableDialog toggles ui+0x14, always shows ui+0x00).
// +0x74 is the remaining-item count written by getShowList @0x239b0a
// (str r7,[r4,#116] where r7 = listSize - page*pageSize, pageSize at
// +0x70 ctor-stored 7 @0x23a310; cf. printer_dialogs.cpp GuiderWifi
// m_pageIndex +0x6c). hideOneLableDialog @0x23c836 compares it to 6:
// widgetPage hidden when the tail page holds <= 6 entries.
// Kept non-derived here for the same vtable-level reason as
// ShowFileList above (hideOneLableDialog regresses NEAR_MATCHING).
class GuiderWifi {
public:
    struct Ui {
        QWidget *heatWidget;  // +0x00 "heatWidget"
        void *pad[4];
        QWidget *widgetPage;  // +0x14 "widgetPage"
    };
    uint8_t pad0[0x14];
    Ui *ui;              // +0x14
    uint8_t pad1[0x5c];
    int m_showListCount; // +0x74 (getShowList remaining count)

    void showList();
    void hideOneLableDialog();
};

// ADDRESS: FIRMWAREEXE 0x0023c80c
// SYMBOL: _ZN10GuiderWifi18hideOneLableDialogEv
void GuiderWifi::hideOneLableDialog()
{
    showList();
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QCoreApplication::processEvents();
    if (m_showListCount <= 6) {
        ui->widgetPage->setVisible(false);
    } else {
        ui->widgetPage->setVisible(true);
    }
    ui->heatWidget->setVisible(true);
}

