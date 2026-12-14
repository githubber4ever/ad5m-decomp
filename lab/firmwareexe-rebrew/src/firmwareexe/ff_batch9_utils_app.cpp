#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>

// TU layout (plain -O2 utils/app cluster, 9 anchored rows, definitions
// VA-ordered strict ascending; class decls hoisted in one layout
// block so bodies can follow .symtab order):
// PrintList::PrintList @0x000aa764, QtLog openLog/closeLog/getFileSize
// @0x000ccc10..0x000ccc80, QrencodeApp::changePrinterName @0x001af01c,
// PRINTFLOG @0x00251dec (EXACT, 2B; setCrashLogPath @0x000cd3b4
// consolidated into CrashBacktrace cluster ff_batch10_serial_free2.cpp),
// resource init/cleanup @0x002722fc..0x0027233c.
// QtLog ctor/shiftFiles @0x000cc98c/@0x000cccd0 live in
// ff_batch10_serial_qtlog.cpp (-O2 -std=gnu++11 -ffunction-sections);
// qInitResources_language lives in ff_batch9_free_funcs.cpp (plain
// -O2). Cross-file QtLog/resource consolidation needs a rebrew
// rebind + flag unification, so keep each anchor exactly once here.
// Consolidation re-verified 2026-12-13: openLog/closeLog/getFileSize here
// are contiguous with ctor/shiftFiles there (one original QtLog TU,
// 0x000cc98c..0x000cccd0) and match byte-identically under that TU's
// -ffunction-sections cflags, but `source rehome` refuses C++ method
// names and `source binding rebind` refuses .cpp targets (see
// ff_batch8_singletons.cpp header), so keep bindings split.

// ============================================================
// Layouts hoisted (QtLog / QrencodeApp / PrintList / resource)
// ============================================================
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

// ============================================================

// Qt 4.8.6 qwidget.h QWidgetData: winid (WId) at +0x00,
// widget_attributes at +0x04 (defs below are that fragment).
struct QWidgetData {
    uint32_t winid;             // +0x00 WId (Qt 4.8.6 qwidget.h:117)
    uint32_t widget_attributes; // +0x04 (uint qwidget.h:118; changePrinterName tests bit 0x8000)
};

// QWidget head fragment evidenced by changePrinterName
// @0x1af01c: [this+0x14]->ui, [ui+4]->widget, [widget+0x10]->data,
// [data+4] & 0x8000. Offsets match Qt 4.8.6: QObject 8B
// (vptr/d_ptr), QPaintDevice vptr +0x08, painters ushort +0x0c,
// QWidget::data +0x10 (qwidget.h:815). Flat spelling keeps the
// TU's stub codegen; flashforge_ui.cpp spells widget QWidgetBase*
// at Ui+0x14 for its own view.
class QWidgetStub {
public:
    void *vptr;          // +0x00 QObject vptr
    void *d_ptr;         // +0x04 QObject::d_ptr
    void *paintDev_vptr; // +0x08 QPaintDevice vptr
    uint16_t painters;   // +0x0c QPaintDevice::painters
    uint16_t pad_0e;     // +0x0e
    QWidgetData *data;   // +0x10 QWidget::data
};

// Ui::QrencodeApp slots per Ui::QrencodeApp::setupUi @0x1af599:
// [ui+0]="back", [ui+4]="qrcodeWidget", [ui+8]="qrcodeTip",
// [ui+0xc]="widget", [ui+0x10]="labelQrencode", [ui+0x14]="refresh".
// changePrinterName @0x1af01c dereferences only [ui+4]->data
// (qrcodeWidget, a QWidget); registerTimeOut @0x1aa800 reads
// [ui+0x14] ("refresh", flashforge_ui.cpp spelling: widget@+0x14
// there is a collapsed view of the same +0x14 slot). Only +0x04
// is touched in this TU; spelling the full evidenced head keeps
// the offset and documents why +0x04 is a QWidgetStub.
struct QrencodeAppUi {
    void *back;             // +0x00 "back" (QToolButton*, setupUi @0x1af65a)
    QWidgetStub *qrcodeWidget; // +0x04 "qrcodeWidget" (changePrinterName @0x1af01e)
    void *qrcodeTip;        // +0x08 "qrcodeTip"
    void *widget;           // +0x0c "widget"
    void *labelQrencode;    // +0x10 "labelQrencode"
    void *refresh;          // +0x14 "refresh" (registerTimeOut @0x1aa800)
};

class QrencodeApp {
public:
    // QrencodeApp : QWidget (_ZTI11QrencodeApp -> _ZTI7QWidget):
    // QWidget head ends +0x14 (data at +0x10), first derived
    // member ui at +0x14 (asm 0x1af01c: ldr [r0,#0x14]).
    void *vptr;          // +0x00 QObject vptr
    void *d_ptr;         // +0x04 QObject::d_ptr
    void *paintDev_vptr; // +0x08 QPaintDevice vptr
    uint16_t painters;   // +0x0c QPaintDevice::painters
    uint16_t pad_0e;     // +0x0e
    QWidgetData *data;   // +0x10 QWidget::data
    QrencodeAppUi *ui;   // +0x14

    void createQrencode();
    void changePrinterName();
};

struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN9PrintList16staticMetaObjectE
    // @0x3d7a38 (16B .rodata) = {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8 (.bss, 16B), stringdata _ZL28qt_meta_stringdata_PrintList
    // @0x3d7a48 (11B), data _ZL22qt_meta_data_PrintList @0x3d7a54 (60B,
    // 0 methods), extra @0x3d7ae0 (8B)}; cf. ff_batch8_app_helpers.cpp /
    // ff_batch9_moc05.cpp stubs. The former empty stub understated
    // sizeof(QMetaObject) (0 vs 16B) for the staticMetaObject decl below.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extraData;          // +0x0c
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04
    QObject(QObject *parent = 0);
};

struct QReadWriteLockPrivate;
class QReadWriteLock {
public:
    QReadWriteLock();
    ~QReadWriteLock();
private:
    QReadWriteLockPrivate *d; // +0x00 (4B; Qt 4.8.6 qreadwritelock.h)
};

// PrintList (_ZTV9PrintList @0x3d7aa8, 56B; vptr slots at +8:
// metaObject/qt_metacast/qt_metacall/D1/D0 + QObject slots):
// QObject() -> vptr store, QReadWriteLock() at +0x08,
// vector-like member at +0x0c whose _M_{start,finish,end} words ctor
// zeroes (+0x0c/+0x10/+0x14; D1 0xaa510 runs QString dtors over
// [+0x0c..+0x10) then frees via +0x0c). D1 fields typed minimally here:
// vector storage is 12B at +0x0c; QString element size not evidenced in
// this TU, keep as opaque 12B array (ctor only zeroes it).
class PrintList : public QObject {
public:
    // Stock SMO _ZN9PrintList16staticMetaObjectE @0x3d7a38 (16B
    // .rodata sec15 OBJECT GLOBAL): {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8, stringdata _ZL28qt_meta_stringdata_PrintList
    // @0x3d7a48 (11B), data _ZL22qt_meta_data_PrintList @0x3d7a54
    // (60B, 0 methods), extra @0x3d7ae0}. Decl only here (ctor TU,
    // cf. moc_meta_object.cpp metaObject()).
    static const QMetaObject staticMetaObject;
    QReadWriteLock m_lock; // +0x08 (4B)
    // std::vector<QString> (12B) @+0x0c: ctor @0xaa764 zeroes
    // +0x0c/+0x10/+0x14 (start/finish/end_of_storage handles);
    // doFileScan consumers load d_ptr then begin/end pointers from
    // this triple (cf. ff_batch8_app_helpers.cpp PrintList spelling).
    struct StrVec {
        void *m_begin; // +0x0c
        void *m_finish; // +0x10
        void *m_capacity; // +0x14
    };
    StrVec m_vec; // +0x0c..+0x17

    PrintList();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~PrintList();
};

// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

// Stock rcc res set is LOCAL .rodata (.symtab sec15 OBJECT LOCAL:
// _ZL16qt_resource_data @0x3e8330 size 0x1ab756, _ZL16qt_resource_name
// @0x593a88 size 10954, _ZL18qt_resource_struct @0x596554 size 6356;
// qInitResources_resource literal pool). No qt_resource_*_res globals
// exist in .symtab (cf. ff_batch7_extra.cpp), and no other TU
// references these names, so keep them TU-local: external linkage
// here invented GLOBAL _Z16qt_resource_data_res etc. and would
// collide with the lang set if linked together.
static const unsigned char qt_resource_data_res[0x1ab756] = { 1 };
static const unsigned char qt_resource_name_res[10954] = { 2 };
static const unsigned char qt_resource_struct_res[6356] = { 3 };

// ============================================================
// VA-ordered definitions (.symtab ascending)
// ============================================================

// PrintList @0x000aa764
// ADDRESS: FIRMWAREEXE 0x000aa764
// SYMBOL: _ZN9PrintListC1Ev
PrintList::PrintList()
    : QObject(0)
{
    m_vec.m_begin = 0;
    m_vec.m_finish = 0;
    m_vec.m_capacity = 0;
}

// QtLog @0x000ccc10..0x000ccc80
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
        fprintf(stderr, "get file size failed: %s\n", strerror(errno));
        return -errno;
    }
    return st.st_size;
}

// QrencodeApp @0x001af01c
// ADDRESS: FIRMWAREEXE 0x001af01c
// SYMBOL: _ZN11QrencodeApp17changePrinterNameEv
void QrencodeApp::changePrinterName()
{
    if (ui->qrcodeWidget->data->widget_attributes & 0x8000) {
        createQrencode();
    }
}

// C helpers @0x00251dec
// ============================================================

extern "C" {

// ADDRESS: FIRMWAREEXE 0x00251dec
void PRINTFLOG()
{
}

} // extern "C"

// Qt resource @0x002722fc..0x0027233c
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
