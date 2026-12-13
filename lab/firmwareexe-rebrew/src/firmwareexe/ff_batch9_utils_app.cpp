#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>

// ============================================================
// QtLog
// ============================================================

class QtLog {
public:
    std::string m_dir; // +0x00 (ctor TU ff_batch10_serial_qtlog.cpp: QtLog(dir,name,...), m_path = dir + "/" + name)
    std::string m_name; // +0x04
    int m_maxSize;    // +0x08 (ctor TU ff_batch10_serial_qtlog.cpp)
    int m_maxFiles;   // +0x0c (ctor TU ff_batch10_serial_qtlog.cpp)
    int m_fd;         // +0x10
    std::string m_path; // +0x14 (ctor TU ff_batch10_serial_qtlog.cpp: m_path = m_dir + "/" + m_name)

    int openLog();
    int closeLog();
    int getFileSize();
};

// ADDRESS: FIRMWAREEXE 0x000ccc10
// SYMBOL: _ZN5QtLog7openLogEv
int QtLog::openLog()
{
    if (m_fd >= 0)
        return 0;
    m_fd = open(m_path.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (m_fd < 0) {
        fprintf(stderr, "open log failed: %s\n", strerror(errno));
        return -errno;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ccc60
// SYMBOL: _ZN5QtLog8closeLogEv
int QtLog::closeLog()
{
    if (m_fd >= 0) {
        close(m_fd);
        m_fd = -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ccc80
// SYMBOL: _ZN5QtLog11getFileSizeEv
int QtLog::getFileSize()
{
    if (m_fd < 0)
        return 0;
    struct stat st;
    if (fstat(m_fd, &st) < 0) {
        fprintf(stderr, "fstat log failed: %s\n", strerror(errno));
        return -errno;
    }
    return st.st_size;
}

// ============================================================
// C helpers
// ============================================================

extern "C" {

// ADDRESS: FIRMWAREEXE 0x00251dec
void PRINTFLOG()
{
}

// _ZL9s_logPath @0x6a1bbc, size 512, .bss LOCAL (setCrashLogPath literal pool 0x6a1bbb+1, bound 511).
static char s_logPath[512];

// ADDRESS: FIRMWAREEXE 0x000cd3b4
void setCrashLogPath(const char *path)
{
    if (!path)
        return;
    int i = 0;
    while (path[i] != '\0') {
        s_logPath[i] = path[i];
        ++i;
        if (i == 511)
            break;
    }
    s_logPath[i] = '\0';
}

} // extern "C"

// ============================================================
// QrencodeApp, Print, PrintList
// ============================================================

struct QWidgetData {
    uint32_t winid;
    uint32_t widget_attributes;
};

class QWidgetStub {
public:
    uint8_t pad[0x10];
    QWidgetData *data; // +0x10
};

// Canonical Ui member named widget in flashforge_ui.cpp (Ui_QrencodeApp); only +0x04 slot touched by changePrinterName(), layout unchanged.
struct QrencodeAppUi {
    void *pad0;
    QWidgetStub *widget; // +0x04
};

class QrencodeApp {
public:
    uint8_t pad[0x14];
    QrencodeAppUi *ui; // +0x14

    void createQrencode();
    void changePrinterName();
};

// ADDRESS: FIRMWAREEXE 0x001af01c
// SYMBOL: _ZN11QrencodeApp17changePrinterNameEv
void QrencodeApp::changePrinterName()
{
    if (ui->widget->data->widget_attributes & 0x8000) {
        createQrencode();
    }
}

class Print {
public:
    uint8_t pad[0x3dc];
    float m_coolFan;      // +0x3dc (canonical name in print_ui.cpp Print)
    uint8_t pad3e0;       // +0x3e0
    bool m_coolFanFlag;   // +0x3e1 (canonical name in print_ui.cpp)

    void resetCoollingFan();
    void on_coolRightFanDec_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0013b0bc
// SYMBOL: _ZN5Print26on_coolRightFanDec_clickedEv
void Print::on_coolRightFanDec_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = static_cast<float>(m_coolFan - 0.099);
    resetCoollingFan();
}

class QObject {
public:
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
};

class QTimer {
public:
    void *d;
    QTimer();
    ~QTimer();
};

class PrintList : public QObject {
public:
    QTimer m_timer; // +0x08
    int m_a;        // +0x0c
    int m_b;        // +0x10
    int m_c;        // +0x14

    PrintList();
    virtual ~PrintList();
};

// ADDRESS: FIRMWAREEXE 0x000aa764
// SYMBOL: _ZN9PrintListC1Ev
PrintList::PrintList()
    : QObject(0), m_a(0), m_b(0), m_c(0)
{
}

// ============================================================
// Qt resource init/cleanup + destructor class
// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

// Stock rcc res set is LOCAL .rodata: data @0x3e8330 size 0x1ab756,
// name @0x593a88 size 10954, struct @0x596554 size 6356 (qInitResources_resource
// literal pool). Keep external names used by ff_batch7_* TUs but correct sizes.
const unsigned char qt_resource_data_res[1751638] = { 1 };
const unsigned char qt_resource_name_res[10954] = { 2 };
const unsigned char qt_resource_struct_res[6356] = { 3 };

// ADDRESS: FIRMWAREEXE 0x002722fc
// SYMBOL: _Z23qInitResources_resourcev
int qInitResources_resource()
{
    qRegisterResourceData(0x01, qt_resource_struct_res, qt_resource_name_res, qt_resource_data_res);
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x0027231c
// SYMBOL: _Z26qCleanupResources_resourcev
int qCleanupResources_resource()
{
    qUnregisterResourceData(0x01, qt_resource_struct_res, qt_resource_name_res, qt_resource_data_res);
    return 1;
}

struct qCleanupResources_resource__dest_class__ {
    ~qCleanupResources_resource__dest_class__();
};

// ADDRESS: FIRMWAREEXE 0x0027233c
// SYMBOL: _ZN40qCleanupResources_resource__dest_class__D1Ev
qCleanupResources_resource__dest_class__::~qCleanupResources_resource__dest_class__()
{
    qUnregisterResourceData(0x01, qt_resource_struct_res, qt_resource_name_res, qt_resource_data_res);
}
