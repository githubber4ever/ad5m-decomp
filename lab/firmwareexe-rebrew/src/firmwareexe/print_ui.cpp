// Consolidation re-verified 2026-12-15 (rebrew per-file
// --no-promote: 39 anchored rows RELOC, filamentTotalCount
// @0x00138228 RELOC 296/296B under plain -O2 here, prior
// SIZE_MISMATCH 310B note superseded; 0x0013b0bc RELOC 60/60B
// via explicit --va/--symbol/--size test, skipped by file-level
// test for the stale toml row noted below): TU already owns the
// full plain- -O2 print.cpp anchored set plus banner-grouped
// moc_print block under one flag set; no other print.cpp rows
// can join without splitting -O3/-std/-ffunction-sections
// variants (planner: 1x -O3, 12x -std=gnu++11 -ffunction-sections
// elsewhere — never merge across opt levels).
// bodies in strict VA order, no VA moved, no duplicate VA (each VA has
// exactly one anchored definition tree-wide). Flags: plain -O2
// project default for every file-bound row here; the two
// sourceless rows 0x00130fb0/0x001310ec carry -O2 -std=gnu++11
// -ffunction-sections -I<qt> in toml yet also RELOC-match under
// plain -O2 (re-verified 2026-12-15); the ff_batch10_ui_core
// siblings initPrintStep/trim carry -O2 -std=gnu++11
// -ffunction-sections and are NOT merged into this TU.
// TU layout (consolidated Print TU, plain -O2 project default):
// print.cpp block 0x0012f108..0x001479d8 (doPrintStateClear ..
// completeDialogNext, anchored rows in VA order) + moc_print.cpp
// block 0x0026b8c4..0x0026c138 (metaObject/activate stubs +
// qt_metacall, anchored, banner-grouped below). initPrintStep
// @0x0012f334 and trim
// @0x00131960 are declared only (no bodies here): their anchored
// definitions stay in ff_batch10_ui_core.cpp, whose toml rows bind
// them (-O2 -std=gnu++11 -ffunction-sections). `rebrew source
// rehome` and `source binding rebind` both refuse .cpp methods
// (re-verified on 6.154.0), and rebrew-functions.toml is outside
// this pass's scope, so neither move nor anchor-in-print_ui is
// available; keeping duplicate unanchored bodies here (the prior
// state) only risked drift from the bound copies.
#include <stdint.h>
#include <cctype>
#include <string>

// Real Qt 4.8.6 QString/QMutex when built with the Qt include path
// (ff_batch11_print_wifi.cpp pattern: QMutex single d pointer at
// Print +0x50, QString by value in signals below); minimal stubs
// preserve matches under the plain -O2 rows in rebrew-functions.toml,
// which carry no Qt -I flags. Stub fallback keeps identical layout.
#if defined(__has_include) && __has_include(<QtCore/QMutex>) && __has_include(<QtCore/QString>)
#include <QtCore/QMutex>
#include <QtCore/QString>
#else
#define PRINT_QT_STUBS 1
class QString;
#endif

class QPushButton;
class QToolButton;
class QFrame;
class QProgressBar;

struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    // Full Qt 4.8.6 qobjectdefs.h Call enum (cf.
    // ff_batch9_moc04.cpp/mqtt_update_mgr.cpp stubs); only
    // InvokeMetaMethod (0) is dispatched below, codegen unchanged.
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
    QString tr(const char *s, const char *c) const;
};

class QObjectData {
public:
    // Stock Qt 4.8.6 QObjectData (qobject.h): vptr +0x00, q_ptr
    // +0x04, parent +0x08, children/flags/postedEvents +0x0c..+0x17,
    // metaObject +0x18 (Print::metaObject @0x26b8c4 reads d_ptr+0x18).
    // keyboard_ui.cpp canonical spelling; size/offsets unchanged.
    void *vptr;
    QObject *q_ptr;   // +0x04
    QObject *parent;  // +0x08
    // Qt 4.8.6 qobject.h QObjectData: children (QObjectList, 4B
    // QList d-ptr) +0x0c, flag bitfield word +0x10
    // (isWidget/pendTimer/blockSig/.../hasGuards/unused:22),
    // postedEvents int +0x14, metaObject +0x18. Word-sized splits
    // keep every offset identical to the former opaque pad.
    void *children;   // +0x0c QObjectList (QList<QObject*> d-ptr)
    uint32_t flags;   // +0x10 flag bitfield word (isWidget etc.)
    int postedEvents; // +0x14
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QMouseEvent;
class QWheelEvent;
class QKeyEvent;
class QFocusEvent;
class QPaintEvent;
class QMoveEvent;
class QResizeEvent;
class QCloseEvent;
class QContextMenuEvent;
class QTabletEvent;
class QActionEvent;
class QDragEnterEvent;
class QDragMoveEvent;
class QDragLeaveEvent;
class QDropEvent;
class QShowEvent;
class QHideEvent;
class QWSEvent;
class QInputMethodEvent;
class QStyle;
class QPalette;
class QFont;
class QSize;
#ifdef PRINT_QT_STUBS
namespace Qt { enum InputMethodQuery { }; enum ConnectionType { AutoConnection = 0 }; }
#endif
// SetTempType (ff_batch8_settings_ui.cpp Home handlers): values 2/3
// stored at Print +0x118 by on_extruderL/on_platform below.
// Evidenced member: Print+0x118 is a full int word (str.w 2/3 in
// on_extruderL/on_platform), not just the low byte of an enum
// assignment -- hence the int-typed m_tempType at +0x118 below
// (enum with implicit int underlying type, 4B, matching the
// on_extruderL_clicked/on_platform_clicked stores).
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};
class QPaintEngine;
class QPaintDevice {
public:
    enum PaintDeviceMetric { };
    virtual ~QPaintDevice();
    virtual int devType() const;
    virtual QPaintEngine *paintEngine() const;
    virtual int metric(PaintDeviceMetric metric) const;
protected:
    // Qt 4.8.6 qpaintdevice.h:109 `ushort painters` (after vptr;
    // QPaintDevice is 8B incl. tail pad). Was vptr-only 4B here,
    // so QWidget's m_widgetData0 @+0x0c actually spelled this
    // subobject's painters+pad; canonical ff_batch7_ui.cpp /
    // ff_batch9_qwidget_thunks.cpp spell painters + QWidgetData*
    // @+0x10. Total QWidget/QDialog size (0x14) and every derived
    // member offset are unchanged (see QWidget below).
    uint16_t painters; // +0x04 (protected in qpaintdevice.h)
};
class QObject {
public:
    // Stock slot order (_ZTV5Print @0x3ddd38 (264B), _ZTV10NetworkEth):
    // metaObject/qt_metacast/qt_metacall/~QObject D1/D0, then the
    // QObject event slots. In stock Qt 4.8.6 those slots after
    // disconnectNotify are QWidget/QDialog overrides (see QWidget
    // below); the prior spelling declared event..setVisible plus
    // invented w1..w50 on QWidget, so slots 8..58 named
    // _ZN7QWidget11eventFilterE.../_ZN7QWidget3w1Ev...
    // instead of the stock _ZNDialog/QObject/QWidget symbols
    // (verified against _ZTV5Print PLT entries). Names are mangled
    // into the vtable relocs only; no Print member offset moves.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    // Qt 4.8.6 qobject.h: event/eventFilter are QObject slots 5/6
    // (stock _ZTV5Print @0x3ddd38 words 7/8: _ZN7QWidget5event /
    // _ZN7QDialog11eventFilter PLT entries, then timerEvent slot 7).
    // Declaring them on QWidget put them at slots 10/11 here and
    // shifted timerEvent..disconnectNotify to 5..9 (stock 7..11);
    // devType/setVisible onward (slots 12/13, vtable +0x30/+0x34 as
    // in homePrintStartSendGcode @0x130aa0) are unaffected.
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    QObjectData *d_ptr; // +0x04
    // Stock Qt 4.8.6 qobject.h connect (5-arg, AutoConnection
    // default 0): _ZN7QObject7connectEPKS_PKcS1_S3_N2Qt14ConnectionTypeE
    // (on_extruderL @0x130fb0 / on_platform @0x1310ec PLT).
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        Qt::ConnectionType type = Qt::AutoConnection);
};

class QWidget : public QObject, public QPaintDevice {
public:
    // Stock _ZTV5Print primary slots 12..53 are the QWidget-declared
    // virtuals below (QDialog overrides keep slots 13/14/15/23/31/32/
    // 33/40 and add done/accept/reject at 54/55/56; 264B total =
    // 66 words: 2 header + 57 primary slots 0..56 + 2 header +
    // 5 secondary slots). Secondary QPaintDevice vtable (object
    // offset +8, vtable words 59..65) holds _ZThn8_ thunks for
    // ~Print D1/D0, devType, paintEngine, metric.
    // and _ZTI7QWidget @0x6a1188 (32B .bss sec26 OBJECT, R_ARM_COPY
    // from libQtGui, __vmi_class_type_info: QObject @+0,
    // QPaintDevice @+8). QWidget size stays 0x14 (this+0x00 vptr,
    // +0x04 d_ptr, +0x08 QPaintDevice vptr+painters, +0x10 data),
    // so Print member offsets are unchanged.
    // event/eventFilter declared on QObject above (slots 5/6).
    virtual int devType() const;
    virtual void setVisible(bool visible);
    virtual const QSize *sizeHint() const;
    virtual const QSize *minimumSizeHint() const;
    virtual int heightForWidth(int) const;
    virtual QPaintEngine *paintEngine() const;
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mouseDoubleClickEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void wheelEvent(QWheelEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    virtual void keyReleaseEvent(QKeyEvent *);
    virtual void focusInEvent(QFocusEvent *);
    virtual void focusOutEvent(QFocusEvent *);
    virtual void enterEvent(QEvent *);
    virtual void leaveEvent(QEvent *);
    virtual void paintEvent(QPaintEvent *);
    virtual void moveEvent(QMoveEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);
    virtual void contextMenuEvent(QContextMenuEvent *);
    virtual void tabletEvent(QTabletEvent *);
    virtual void actionEvent(QActionEvent *);
    virtual void dragEnterEvent(QDragEnterEvent *);
    virtual void dragMoveEvent(QDragMoveEvent *);
    virtual void dragLeaveEvent(QDragLeaveEvent *);
    virtual void dropEvent(QDropEvent *);
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);
    virtual void qwsEvent(QWSEvent *);
    virtual void changeEvent(QEvent *);
    virtual int metric(PaintDeviceMetric metric) const;
    virtual void inputMethodEvent(QInputMethodEvent *);
    virtual Qt::InputMethodQuery inputMethodQuery(Qt::InputMethodQuery) const;
    virtual bool focusNextPrevChild(bool);
    virtual void styleChange(QStyle &);
    virtual void enabledChange(bool);
    virtual void paletteChange(const QPalette &);
    virtual void fontChange(const QFont &);
    virtual void windowActivationChange(bool);
    virtual void languageChange();
    // Qt 4.8.6 qwidget.h:815 QWidgetData *data @+0x10 (after bases:
    // QObject 8B + QPaintDevice 8B incl. painters @+0x08..+0x0f).
    // Former two uint32 words @+0x0c/+0x10 spelled the 4B-vptr-only
    // QPaintDevice stub's missing painters+pad as m_widgetData0;
    // canonical ff_batch7_ui.cpp spells the single data pointer.
    // sizeof(QWidget)==0x14 unchanged; no body here accesses data.
    void *data; // +0x10 QWidgetData* (qwidget.h private `data`)
    bool close();
    void update();
    // initPrintStep (0x12f334, consolidated from ff_batch10_ui_core.cpp)
    // uses the real Qt show()/hide() inline spelling; ff_batch10 spells
    // them on QWidget as setVisible wrappers (vtable +0x34, slot 13).
    inline void show() { setVisible(true); }
    inline void hide() { setVisible(false); }
    void setStyleSheet(const QString &styleSheet);
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Stock _ZTV5Print slot indices (word index minus 2 header words):
    virtual bool eventFilter(QObject *, QEvent *); // _ZN7QDialog11eventFilterE... slot 6
    virtual void setVisible(bool visible); // _ZN7QDialog10setVisibleEb @0x31c1c slot 13
    virtual const QSize *sizeHint() const; // _ZNK7QDialog8sizeHintEv slot 14
    virtual const QSize *minimumSizeHint() const; // _ZNK7QDialog15minimumSizeHintEv slot 15
    virtual void keyPressEvent(QKeyEvent *); // _ZN7QDialog13keyPressEventE... slot 23 (_ZTV5Print word 25)
    virtual void resizeEvent(QResizeEvent *); // _ZN7QDialog11resizeEventE... slot 31
    virtual void closeEvent(QCloseEvent *); // _ZN7QDialog10closeEventE... slot 32
    virtual void contextMenuEvent(QContextMenuEvent *); // _ZN7QDialog16contextMenuEventE... slot 33
    virtual void showEvent(QShowEvent *); // _ZN7QDialog9showEventE... slot 40
    virtual void done(int); // _ZN7QDialog4doneEi slot 54
    virtual void accept(); // _ZN7QDialog6acceptEv slot 55
    virtual void reject(); // _ZN7QDialog6rejectEv slot 56
};

#ifdef PRINT_QT_STUBS
// Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::ref/deref (no dmb), the
// stock wide ldrex/add.w/strex/teq loop (cf. ff_batch9_moc22.cpp /
// settings_ui.cpp stubs): __atomic_*_fetch emits narrow adds/subs/
// cmp here (276B vs stock 296B for filamentTotalCount), so the
// wide loop stays despite the zero-asm preference.
struct QBasicAtomicInt {
    int _q_value;
    inline bool ref();
    inline bool deref();
    operator int() const { return _q_value; }
};
inline bool QBasicAtomicInt::ref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "add %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
inline bool QBasicAtomicInt::deref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "sub %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
void qFree(void *ptr);
class QByteArray;
class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc;
        int size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
    };
    Data *d;
    static Data shared_null;
    QString() : d(&shared_null) { d->ref.ref(); }
    static Data *fromAscii_helper(const char *str, int size = -1);
    inline QString(const char *ch) : d(fromAscii_helper(ch)) {}
    QString(const QString &other) : d(other.d) { d->ref.ref(); }
    ~QString() { if (!d->ref.deref()) free(d); }
    static void free(Data *p);
    static QString fromAscii(const char *str, int size = -1);
    QByteArray toLocal8Bit() const;
};
class QByteArray {
public:
    struct Data;
    Data *d;
    const char *data() const;
};
template <typename Enum> class QFlags {
public:
    int i;
    QFlags(Enum f) : i((int)f) {}
    QFlags(const QFlags &f) : i(f.i) {}
};
#endif

class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0, ReadOnly = 1, WriteOnly = 2, ReadWrite = 4 };
};

class QTextStream {
    void *vptr_;
    void *d_ptr;
public:
    QTextStream(QString *string, QFlags<QIODevice::OpenModeFlag> openMode);
    ~QTextStream();
    QTextStream &operator<<(const QString &s);
    QTextStream &operator<<(const char *c);
    QTextStream &operator<<(char c);
    QTextStream &operator<<(float f);
    QTextStream &operator<<(int i);
};

#ifndef PRINT_QT_STUBS
// Real QtMsgType already defined by <QtCore/QMutex>/<QtCore/QString>
// chain (qglobal.h); only the stub path defines it.
#else
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg };
#endif
void qt_message_output(QtMsgType msgType, const char *msg);

// Inline spellings mirror Qt 4.8.6 qdebug.h (ff_batch11_print_wifi.cpp
// stub pattern): Stream 24B new(0x18), ts ctor with WriteOnly flag (2),
// ref/message_output cleanup in ~QDebug. Declared unconditionally so
// filamentTotalCount compiles under both the plain -O2 rows (stub
// QString/QFlags above) and the Qt-header rows (real QString/QFlags,
// stub QObject below); real QDebug/QTextStream headers pull in real
// QObject/QIODevice and would clash with this TU's stub QObject.
class QDebug {
public:
    struct Stream {
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
        Stream(QtMsgType t) : ts(&buffer, QFlags<QIODevice::OpenModeFlag>(QIODevice::WriteOnly)), ref(1), type(t), space(true), message_output(true) {}
    } *stream;
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(float t) { stream->ts << t; return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }

class QMovie {
public:
    void setFileName(const QString &fileName);
};

class QLabel : public QWidget {
public:
    QString text() const;
    void setText(const QString &text);
};

class QToolButton : public QWidget {
};

class QTimer {
public:
    void stop();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

#ifdef PRINT_QT_STUBS
// Canonical stub per ff_batch10_net_cloud.cpp (real QMutex is a
// single QMutexData* d word, 4B ARM32, ctor/dtor out-of-line in
// Qt): decl-only ctor/dtor keep Print::m_mutex (+0x50, pinned
// below) faithful without emitting bodies in this TU.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    QMutexData *d;
};
#endif

struct QListData {
    struct Data {
        int ref;
        int alloc;
        int begin;
        int end;
    };
    Data *d;
    inline int size() const { return d->end - d->begin; }
};

// Canonical element per ff_batch9_struct_dtors.cpp EXCLUDE_OBJECT
// (dtor @0x150340) / ff_batch11_print_wifi.cpp m_exclude; this TU
// only needs the list header (d pointer, 4B) and size(). Interior
// carved per updateExcludeList @0x13bbd4 / doAppExcludeObjects
// @0x13c3cc / restoreRecoveryExcludeObjects @0x13b74c element copies
// (24B alloc): string Data* ctors at +0x00/+0x14, two-string copy via
// ldmia/stmia {r0,r1} at +0x08/+0x0c, strb flags at +0x04/+0x10
// (ldrb [elem,#4] @0x13bcee, [elem,#16] @0x13bcf2). Offset/size
// unchanged (0x18); flag names stay offset-named (no evidenced name).
struct EXCLUDE_OBJECT {
    std::string s_0; // +0x00
    bool b_04;       // +0x04 (strb @0x13ca58/@0x13ba2a)
    std::string s_2; // +0x08 (ldmia/stmia copy @0x13ca48/@0x13ba1a)
    std::string s_3; // +0x0c
    bool b_10;       // +0x10 (strb @0x13ca62/@0x13ba34)
    uint8_t reserved_11[0x03]; // +0x11..+0x13 (no access evidenced; stays pad)
    std::string s_1; // +0x14
};
typedef char EXCLUDE_OBJECT_b_04_at_0x04[__builtin_offsetof(EXCLUDE_OBJECT, b_04) == 0x04 ? 1 : -1];
typedef char EXCLUDE_OBJECT_s_2_at_0x08[__builtin_offsetof(EXCLUDE_OBJECT, s_2) == 0x08 ? 1 : -1];
typedef char EXCLUDE_OBJECT_s_3_at_0x0c[__builtin_offsetof(EXCLUDE_OBJECT, s_3) == 0x0c ? 1 : -1];
typedef char EXCLUDE_OBJECT_b_10_at_0x10[__builtin_offsetof(EXCLUDE_OBJECT, b_10) == 0x10 ? 1 : -1];
typedef char EXCLUDE_OBJECT_s_1_at_0x14[__builtin_offsetof(EXCLUDE_OBJECT, s_1) == 0x14 ? 1 : -1];
typedef char EXCLUDE_OBJECT_size_must_be_0x18[sizeof(EXCLUDE_OBJECT) == 0x18 ? 1 : -1];
template <typename T> struct QList : QListData {
    T *begin() const { return reinterpret_cast<T *>(d->begin); }
    T *end() const { return reinterpret_cast<T *>(d->end); }
};

class CancelDialog : public QDialog { // _ZTI12CancelDialog base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN12CancelDialog16instCancelDialogE @0x6a2560, .bss, 4B GLOBAL.
    static CancelDialog *instCancelDialog;
    void setStateClear();
};

class CompletePrintDialog : public QDialog { // _ZTI19CompletePrintDialog base _ZTI7QDialog class (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN19CompletePrintDialog23instCompletePrintDialogE @0x6a24c8, .bss, 4B.
    static CompletePrintDialog *instCompletePrintDialog;
    void setStateClear();
};

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN22RecoveryProgressDialog26instRecoveryProgressDialogE @0x6a2558, .bss, 4B.
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    void setValue(int val);
};

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog base _ZTI7QDialog class (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN12ResumeDialog16instResumeDialogE @0x6a2514, .bss, 4B.
    static ResumeDialog *instResumeDialog;
};

// _ZTI13SetTempDialog @0x3db280 base _ZTI7QDialog; ctor
// _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget @0x1178f9 (.symtab, Thumb bit set; 36B alloc):
// on_extruderL/on_platform store new dialog and show via vtable
// slot 13 (setVisible, [vptr+0x34]) -- spelling as in
// ff_batch8_settings_ui.cpp Home handlers.
class SetTempDialog : public QDialog {
public:
    // _ZN13SetTempDialog17instSetTempDialogE @0x6a2054, .bss, 4B.
    static SetTempDialog *instSetTempDialog;
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
    // Stock alloc 36B (0x24) for SetTempDialog in on_extruderL/on_platform.
    uint8_t reserved_14[36 - sizeof(QDialog)]; // +0x14.. (ctor alloc 36B)
};

// _ZTI15AutoCloseDialog @0x3e16b4 base _ZTI7QDialog; ctor
// _ZN15AutoCloseDialogC1E7QStringiP7QWidget @0x198c55 (.symtab, Thumb bit set; 28B alloc):
// on_extruderL/on_platform else-branch (not m_bPrepared) assigns
// _ZN15AutoCloseDialog19instAutoCloseDialogE @0x6a226c and shows it.
class AutoCloseDialog : public QDialog {
public:
    // _ZN15AutoCloseDialog19instAutoCloseDialogE @0x6a226c, .bss, 4B.
    static AutoCloseDialog *instAutoCloseDialog;
    AutoCloseDialog(QString text, int timeout, QWidget *parent = 0);
    // Stock alloc 28B (0x1c) for AutoCloseDialog in else-branch.
    uint8_t reserved_14[28 - sizeof(QDialog)]; // +0x14.. (ctor alloc 28B)
};

class QThread;
class FlashClient {
public:
    void doCmdPause();
    void doCmdResume();
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendResumeStatus();
};

class MainWindow {
public:
    // _ZN10MainWindow14instMainWindowE @0x6a1878, .bss, 4B GLOBAL.
    // Non-polymorphic stub in this TU (canonical MainWindow derives
    // QMainWindow in ff_batch10_ui_core.cpp/ff_batch11_mainwindow.cpp);
    // only +0x2d8/+0x2dc/+0x2e0 accessed here (delayPauseStatus
    // @0x130a44, delayResumeStatus @0x130c64), so stub offsets match.
    // Offset pins co-located with the stub (fail compile on drift);
    // formerly grouped with the Print pins after class Print.
    static MainWindow *instMainWindow;
    uint8_t reserved_00[0x2d8]; // +0x00..+0x2d7 (only +0x2d8.. accessed here)
    PolarClient *m_polarClient; // +0x2d8
    // +0x2dc split per canonical MainWindow (ff_batch7_extra.cpp
    // startPolarCloud: m_polarThread = new QThread(0) @+0x2dc,
    // moveToThread/start on it; ff_batch10_ui_core.cpp /
    // ff_batch8_ui_extra.cpp same slot). Pointer-sized: offsets
    // of m_flashClient/codegen unchanged vs former pad1[4].
    QThread *m_polarThread;   // +0x2dc
    FlashClient *m_flashClient; // +0x2e0
    // float getters (ff_batch8_settings_ui.cpp MainWindow): asm
    // __aeabi_f2iz (PLT 0x32120) on result before SetTempDialog ctor.
    float getNozzleRightRealTemp();
    float getBedTargetTemp();
};

typedef char MainWindow_m_polarClient_at_0x2d8[__builtin_offsetof(MainWindow, m_polarClient) == 0x2d8 ? 1 : -1];
typedef char MainWindow_m_polarThread_at_0x2dc[__builtin_offsetof(MainWindow, m_polarThread) == 0x2dc ? 1 : -1];
typedef char MainWindow_m_flashClient_at_0x2e0[__builtin_offsetof(MainWindow, m_flashClient) == 0x2e0 ? 1 : -1];

class SerialObject {
public:
    int getRecoveryPrintSize();
};

enum ExtruderType {
    EXTRUDER_LEFT = 0
};

// Consolidation note: Print::initPrintStep (0x12f334) and Print::trim
// (0x131960) belong to this VA block but stay defined+anchored in
// ff_batch10_ui_core.cpp (toml-bound there; rehome/rebind refuse .cpp
// methods and the toml is out of scope). Declared on Print below, not
// duplicated here. Print::tr inline retained for the decl context.
class Config {
public:
    bool getAutoCalibratonEveryPrint();
    void setFilamentCumulative(float v);
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT; ff_batch9_config_str.cpp): ctor stores
    // Config* at +0, configFile() loads [this+0]. Empty class was 1B.
    Config *m_cfg; // +0x00
    Config *configFile();
};
// Note: the 4B .bss object above is the function-local static inside
// getConfigFile() (_ZZ13getConfigFilevE13getConfigFile @0x6a1fa8,
// guard @0x6a1fa4), not a TU global; this decl names only the
// _Z13getConfigFilev accessor (88B FUNC @0xf8300).
extern GetConfigFile *getConfigFile();

// No g_*Dialog or g_mainWindow symbols exist in firmwareExe .symtab; the
// originals load the class-static inst* singletons above via MOVW/MOVT
// (e.g. doPrintStateClear loads 0x6a2560/0x6a24c8, delayPauseStatus
// loads 0x6a1878, homePrintStartSendGcode loads 0x6a2514).

// Canonical Ui_Print per Ui_Print::setupUi @0x00148ec0 (PLT-resolved
// ctor + setObjectName at each [r4+off] store; 110 pointer slots
// +0x00..+0x1b4). Formerly 17 slots + opaque pads hid the rest;
// types here are widget-pointer sized, so offsets/codegen unchanged.
// Slots now in order: widgetCalData/dataWidget/min/max/dataInfo/
// dataCancel/dataReply/widget, point1..point25 labels, value/step/
// warn labels, before/end/set, widgetAllPrint/widgetPrint/fileName,
// pause/stop/thumbnail/resume/progressBar(QProgressBar)/status/
// showProgress/buildTimelabel, exclude/framePrePrint(QFrame)/
// prePrint/step1..4/line/step*_tip/line2/line3, ADM widgets,
// widgetTwo/framePrint(QFrame)/detail/onePage, speed/Z/fill/
// layer labels+buttons, fan controls, back, label.
struct Ui_Print {
    QWidget *widgetCalData; // +0x00 (setupUi objectName "widgetCalData", QWidget ctor)
    QWidget *dataWidget; // +0x04 (setupUi objectName "dataWidget", QWidget ctor)
    QLabel *min; // +0x08 (setupUi objectName "min", QLabel ctor)
    QLabel *max; // +0x0c (setupUi objectName "max", QLabel ctor)
    QLabel *dataInfo; // +0x10 (setupUi objectName "dataInfo", QLabel ctor)
    QToolButton *dataCancel; // +0x14 (setupUi objectName "dataCancel", QToolButton ctor)
    QToolButton *dataReply; // +0x18 (setupUi objectName "dataReply", QToolButton ctor)
    QWidget *widget; // +0x1c (setupUi objectName "widget", QWidget ctor)
    QLabel *point4; // +0x20 (setupUi objectName "point4", QLabel ctor)
    QLabel *point5; // +0x24 (setupUi objectName "point5", QLabel ctor)
    QLabel *point1; // +0x28 (setupUi objectName "point1", QLabel ctor)
    QLabel *point3; // +0x2c (setupUi objectName "point3", QLabel ctor)
    QLabel *point2; // +0x30 (setupUi objectName "point2", QLabel ctor)
    QLabel *point9; // +0x34 (setupUi objectName "point9", QLabel ctor)
    QLabel *point6; // +0x38 (setupUi objectName "point6", QLabel ctor)
    QLabel *point10; // +0x3c (setupUi objectName "point10", QLabel ctor)
    QLabel *point8; // +0x40 (setupUi objectName "point8", QLabel ctor)
    QLabel *point7; // +0x44 (setupUi objectName "point7", QLabel ctor)
    QLabel *point11; // +0x48 (setupUi objectName "point11", QLabel ctor)
    QLabel *point12; // +0x4c (setupUi objectName "point12", QLabel ctor)
    QLabel *point13; // +0x50 (setupUi objectName "point13", QLabel ctor)
    QLabel *point14; // +0x54 (setupUi objectName "point14", QLabel ctor)
    QLabel *point15; // +0x58 (setupUi objectName "point15", QLabel ctor)
    QLabel *point18; // +0x5c (setupUi objectName "point18", QLabel ctor)
    QLabel *point17; // +0x60 (setupUi objectName "point17", QLabel ctor)
    QLabel *point19; // +0x64 (setupUi objectName "point19", QLabel ctor)
    QLabel *point16; // +0x68 (setupUi objectName "point16", QLabel ctor)
    QLabel *point20; // +0x6c (setupUi objectName "point20", QLabel ctor)
    QLabel *point23; // +0x70 (setupUi objectName "point23", QLabel ctor)
    QLabel *point25; // +0x74 (setupUi objectName "point25", QLabel ctor)
    QLabel *point24; // +0x78 (setupUi objectName "point24", QLabel ctor)
    QLabel *point21; // +0x7c (setupUi objectName "point21", QLabel ctor)
    QLabel *point22; // +0x80 (setupUi objectName "point22", QLabel ctor)
    QLabel *labelValueShow; // +0x84 (setupUi objectName "labelValueShow", QLabel ctor)
    QLabel *labelRealStep; // +0x88 (setupUi objectName "labelRealStep", QLabel ctor)
    QLabel *labelStepTotal; // +0x8c (setupUi objectName "labelStepTotal", QLabel ctor)
    QLabel *labelValue; // +0x90 (setupUi objectName "labelValue", QLabel ctor)
    QLabel *autoWarn; // +0x94 (setupUi objectName "autoWarn", QLabel ctor)
    QLabel *before; // +0x98 (setupUi objectName "before", QLabel ctor)
    QLabel *end; // +0x9c (setupUi objectName "end", QLabel ctor)
    QLabel *set; // +0xa0 (setupUi objectName "set", QLabel ctor)
    QWidget *widgetAllPrint; // +0xa4 (setupUi objectName "widgetAllPrint", QWidget ctor)
    QWidget *widgetPrint; // +0xa8 (setupUi objectName "widgetPrint", QWidget ctor)
    QLabel *fileName; // +0xac (setupUi objectName "fileName", QLabel ctor)
    QToolButton *pause; // +0xb0 (setupUi objectName "pause", QToolButton ctor)
    QToolButton *stop; // +0xb4 (setupUi objectName "stop", QToolButton ctor)
    QLabel *thumbnail; // +0xb8 (setupUi objectName "thumbnail", QLabel ctor)
    QToolButton *resume; // +0xbc (setupUi objectName "resume", QToolButton ctor)
    QProgressBar *progressBar; // +0xc0 (setupUi objectName "progressBar", QProgressBar ctor)
    QLabel *status; // +0xc4 (setupUi objectName "status", QLabel ctor)
    QLabel *showProgress; // +0xc8 (setupUi objectName "showProgress", QLabel ctor)
    QLabel *buildTimelabel; // +0xcc (setupUi objectName "buildTimelabel", QLabel ctor)
    QToolButton *exclude; // +0xd0 (setupUi objectName "exclude", QToolButton ctor)
    QFrame *framePrePrint; // +0xd4 (setupUi objectName "framePrePrint", QFrame ctor)
    QLabel *prePrint; // +0xd8 (setupUi objectName "prePrint", QLabel ctor)
    QToolButton *step1; // +0xdc (setupUi objectName "step1", QToolButton ctor)
    QToolButton *step2; // +0xe0 (setupUi objectName "step2", QToolButton ctor)
    QToolButton *step3; // +0xe4 (setupUi objectName "step3", QToolButton ctor)
    QToolButton *step4; // +0xe8 (setupUi objectName "step4", QToolButton ctor)
    QLabel *line; // +0xec (setupUi objectName "line", QLabel ctor)
    QLabel *step1_tip; // +0xf0 (setupUi objectName "step1_tip", QLabel ctor)
    QLabel *step2_tip; // +0xf4 (setupUi objectName "step2_tip", QLabel ctor)
    QLabel *step3_tip; // +0xf8 (setupUi objectName "step3_tip", QLabel ctor)
    QLabel *step4_tip; // +0xfc (setupUi objectName "step4_tip", QLabel ctor)
    QLabel *line2; // +0x100 (setupUi objectName "line2", QLabel ctor)
    QLabel *line3; // +0x104 (setupUi objectName "line3", QLabel ctor)
    QWidget *widgetADMPRO; // +0x108 (setupUi objectName "widgetADMPRO", QWidget ctor)
    QToolButton *platform; // +0x10c (setupUi objectName "platform", QToolButton ctor)
    QToolButton *extruderL; // +0x110 (setupUi objectName "extruderL", QToolButton ctor)
    QToolButton *led; // +0x114 (setupUi objectName "led", QToolButton ctor)
    QToolButton *info; // +0x118 (setupUi objectName "info", QToolButton ctor)
    QLabel *fan; // +0x11c (setupUi objectName "fan", QLabel ctor)
    QLabel *extruderT; // +0x120 (setupUi objectName "extruderT", QLabel ctor)
    QLabel *bedT; // +0x124 (setupUi objectName "bedT", QLabel ctor)
    QWidget *widgetADM; // +0x128 (setupUi objectName "widgetADM", QWidget ctor)
    QToolButton *platformAdm; // +0x12c (setupUi objectName "platformAdm", QToolButton ctor)
    QToolButton *extruderAdm; // +0x130 (setupUi objectName "extruderAdm", QToolButton ctor)
    QToolButton *infoAdm; // +0x134 (setupUi objectName "infoAdm", QToolButton ctor)
    QLabel *bedTAdm; // +0x138 (setupUi objectName "bedTAdm", QLabel ctor)
    QLabel *extruderTAdm; // +0x13c (setupUi objectName "extruderTAdm", QLabel ctor)
    QWidget *widgetTwo; // +0x140 (setupUi objectName "widgetTwo", QWidget ctor)
    QFrame *framePrint; // +0x144 (setupUi objectName "framePrint", QFrame ctor)
    QToolButton *detail; // +0x148 (setupUi objectName "detail", QToolButton ctor)
    QWidget *onePage; // +0x14c (setupUi objectName "onePage", QWidget ctor)
    QLabel *labelSpeed; // +0x150 (setupUi objectName "labelSpeed", QLabel ctor)
    QLabel *labelFill; // +0x154 (setupUi objectName "labelFill", QLabel ctor)
    QToolButton *speedInc; // +0x158 (setupUi objectName "speedInc", QToolButton ctor)
    QLabel *showZ; // +0x15c (setupUi objectName "showZ", QLabel ctor)
    QLabel *showFilamentType; // +0x160 (setupUi objectName "showFilamentType", QLabel ctor)
    QLabel *labelLayerTotal; // +0x164 (setupUi objectName "labelLayerTotal", QLabel ctor)
    QLabel *showLayerTotal; // +0x168 (setupUi objectName "showLayerTotal", QLabel ctor)
    QToolButton *speedDec; // +0x16c (setupUi objectName "speedDec", QToolButton ctor)
    QToolButton *zDec; // +0x170 (setupUi objectName "zDec", QToolButton ctor)
    QLabel *showFill; // +0x174 (setupUi objectName "showFill", QLabel ctor)
    QLabel *labelZ; // +0x178 (setupUi objectName "labelZ", QLabel ctor)
    QToolButton *zInc; // +0x17c (setupUi objectName "zInc", QToolButton ctor)
    QLabel *labelRealSpeed; // +0x180 (setupUi objectName "labelRealSpeed", QLabel ctor)
    QLabel *showSpeed; // +0x184 (setupUi objectName "showSpeed", QLabel ctor)
    QLabel *labelFilamentType; // +0x188 (setupUi objectName "labelFilamentType", QLabel ctor)
    QLabel *showRealSpeed; // +0x18c (setupUi objectName "showRealSpeed", QLabel ctor)
    QToolButton *coolRightFanInc; // +0x190 (setupUi objectName "coolRightFanInc", QToolButton ctor)
    QToolButton *coolRightFanDec; // +0x194 (setupUi objectName "coolRightFanDec", QToolButton ctor)
    QLabel *coolRightFan; // +0x198 (setupUi objectName "coolRightFan", QLabel ctor)
    QLabel *labelCoolRightFan; // +0x19c (setupUi objectName "labelCoolRightFan", QLabel ctor)
    QLabel *chamberFan; // +0x1a0 (setupUi objectName "chamberFan", QLabel ctor)
    QToolButton *chamberDec; // +0x1a4 (setupUi objectName "chamberDec", QToolButton ctor)
    QToolButton *chamberInc; // +0x1a8 (setupUi objectName "chamberInc", QToolButton ctor)
    QLabel *labelChamberFan; // +0x1ac (setupUi objectName "labelChamberFan", QLabel ctor)
    QToolButton *back; // +0x1b0 (setupUi objectName "back", QToolButton ctor)
    QLabel *label; // +0x1b4 (setupUi objectName "label", QLabel ctor)
};
// Offset pins for the spelled Ui_Print layout (standard-layout class).
typedef char Ui_Print_widgetCalData_at_0x00[__builtin_offsetof(Ui_Print, widgetCalData) == 0x00 ? 1 : -1];
typedef char Ui_Print_before_at_0x98[__builtin_offsetof(Ui_Print, before) == 0x98 ? 1 : -1];
typedef char Ui_Print_progressBar_at_0xc0[__builtin_offsetof(Ui_Print, progressBar) == 0xc0 ? 1 : -1];
typedef char Ui_Print_exclude_at_0xd0[__builtin_offsetof(Ui_Print, exclude) == 0xd0 ? 1 : -1];
typedef char Ui_Print_widgetTwo_at_0x140[__builtin_offsetof(Ui_Print, widgetTwo) == 0x140 ? 1 : -1];
typedef char Ui_Print_labelLayerTotal_at_0x164[__builtin_offsetof(Ui_Print, labelLayerTotal) == 0x164 ? 1 : -1];
typedef char Ui_Print_back_at_0x1b0[__builtin_offsetof(Ui_Print, back) == 0x1b0 ? 1 : -1];
typedef char Ui_Print_size_must_be_0x1b8[sizeof(Ui_Print) == 0x1b8 ? 1 : -1];

// ff_batch11_print_wifi.cpp PrintSetInfo (included Qt headers there);
// embedded at Print +0x3ec, size 0x38 -> ends +0x424 (m_exclude).
// u0..u10 are the 11 int words +0x04..+0x2c in the canonical spelling
// (ff_batch11_print_wifi.cpp / ff_batch8_settings_ui.cpp); int[11] is
// offset- and alignment-identical to the prior byte pad.
struct PrintSetInfo {
    std::string s_0;    // +0x00
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..+0x2c
    std::string s_1;    // +0x30
    std::string s_2;    // +0x34
};

class Print : public QDialog {
public:
    // Canonical vs ff_batch11_print_wifi.cpp Print (pad_<off> names,
    // same offsets/sizes; no added member is accessed in this TU
    // beyond those already spelled, so codegen is unchanged).
    // QWidget base is 0x14 (vptr+d_ptr+pad); timer at +0x14.
    QTimer *m_recoveryTimer;  // +0x14
    uint8_t pad_18[0x2c - 0x18];
    Ui_Print *ui;             // +0x2c
    uint8_t pad_30[0x50 - 0x30];
    QMutex m_mutex;           // +0x50 (ff_batch11_print_wifi.cpp)
    uint8_t pad_54[0x60 - 0x54];
    SerialObject *m_serial;   // +0x60
    uint8_t pad_64[0x65 - 0x64];
    bool m_bPrepared;         // +0x65 (ff_batch11_print_wifi.cpp)
    uint8_t pad_66[0x98 - 0x66];
    bool m_autoCalibEveryPrint; // +0x98 (initPrintStep strb/ldrb
                                // [this+0x98] @0x12f350/0x12f39c;
                                // ff_batch10_ui_core.cpp Print)
    bool m_detailShown;       // +0x99
    uint8_t pad_9a[0xa5 - 0x9a];
    bool m_dataReply;         // +0xa5
    // +0xa6/+0xa7/+0xa8: doAutoCalibrationComplete's OR-branch flags
    // (ldrb a6/a8/a7 @0x13432c); doAutoCalibration writes a7 @0x12fb8e
    // and a6 @0x12fc38, ctor zeroes all three. a8's writer is unattested
    // beyond ctor/reader, so it keeps the _a8 suffix; no TU attests a
    // more specific name for a6/a7 either (ff_batch10_ui_core.cpp Print
    // now uses these same names/offsets).
    bool m_autoCalibClose_a6; // +0xa6
    bool m_autoCalibClose_a7; // +0xa7
    bool m_autoCalibClose_a8; // +0xa8
    uint8_t pad_a9[0xb0 - 0xa9];
    // checkTvocFan @0x12f140 (ff_batch10_ui_core.cpp Print): +0xb0 movie
    // plays tvoc_green.gif when tvoc>0x1d (+0xb5 clear) and
    // tvoc_orange.gif when tvoc<=0x1d (+0xb4 clear).
    QMovie *m_tvocMovie;       // +0xb0
    bool m_tvocOrangeShown;    // +0xb4 (set on orange path @0x12f2d2)
    bool m_tvocGreenShown;     // +0xb5 (set on green path @0x12f1f8)
    uint8_t pad_b6[0xb8 - 0xb6];
    int m_speed;              // +0xb8
    float m_zOffset;          // +0xbc
    float m_zOffsetBase;      // +0xc0 (mainDoPrintSetControl in
                              // ff_batch11_print_wifi.cpp)
    uint8_t pad_c4[0x100 - 0xc4];
    int m_progressValue;      // +0x100 (flashforge_ui.cpp Print::getProgressValue)
    uint8_t pad_104[0x110 - 0x104];
    int m_printStatus;        // +0x110
    uint8_t pad_114[4];       // +0x114..+0x117
    SetTempType m_tempType;   // +0x118 (on_extruderL str.w 2 / on_platform str.w 3;
                              // canonical include/classes/Print.h type; enum is
                              // full-word 4B here as in ff_batch10_ui_core.cpp)
    uint8_t pad_11c[0x3dc - 0x11c];
    float m_coolFan;          // +0x3dc
    uint8_t pad_3e0[0x01];
    bool m_coolFanFlag;       // +0x3e1
    uint8_t pad_3e2[0x02];
    float m_chamberFan;       // +0x3e4
    bool m_chamberFanFlag;    // +0x3e8
    uint8_t pad_3e9[0x3ec - 0x3e9];
    PrintSetInfo m_printSetInfo; // +0x3ec (ff_batch11_print_wifi.cpp)
    QList<EXCLUDE_OBJECT> m_exclude;  // +0x424 (sizeof QListData == 4B header)

    // Stock SMO _ZN5Print16staticMetaObjectE (16B, superdata
    // _ZN7QDialog16staticMetaObjectE); signal local indices 0..10
    // below (beforeM114..sig_endUncompress, activate calls at
    // 0x26b8d8..0x26b9f8) match qt_meta_data_Print order, and
    // qt_metacall @0x26c138 subtracts 93 total methods -- the
    // declarations after metaObject() are in that qt_meta_data order.
    static const QMetaObject staticMetaObject;
    // _ZN5Print25staticMetaObjectExtraDataE @0x3dde40, 8B OBJECT
    // GLOBAL HIDDEN sec15 (.rodata, 8B OBJECT) = {0, qt_static_metacall
    // @0x26ba1d}; SMO word index 3 points here. Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    // _ZN5Print9instPrintE @0x6a20fc, .bss sec26, 4B GLOBAL OBJECT.
    static Print *instPrint;
    // Canonical Qt moc spelling (ff_batch11_print_wifi.cpp Print /
    // ff_batch10_ui_core.cpp): delegates to staticMetaObject.tr, not
    // bare QString(s); initPrintStep tr() calls must inline identically.
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void initPrintStep();
    std::string trim(const std::string &str);
    void doPrintStateClear(std::string state);
    void checkLevelEachPrint();
    void preparationFinished();
    void on_dataReply_clicked();
    QString getLayerValue();
    void delayPauseStatus();
    void homePrintStartSendGcode();
    void cancelDialogClose();
    void delayResumeStatus();
    void showDetailWidget(bool show);
    void on_detail_clicked();
    void resetSpeed();
    void filamentTotalCount(float file);
    void on_speedDec_clicked();
    void on_speedInc_clicked();
    void doCloseRecoveryProgressDialog();
    void getRecoveryProgress();
    void on_extruderL_clicked();
    void on_extruderAdm_clicked();
    void on_platform_clicked();
    void on_platformAdm_clicked();
    void resetZcheck(bool a, bool b, bool c);
    void doAutoCalibrationComplete();
    void resetZOffset();
    // Stock VA 0x13a4b0 is 8-aligned; pinning entry alignment prevents
    // the trailing .align 3 double pool from emitting a 4B pad in this
    // TU layout (trim above ends at mod-8=4 here).
    void on_zDec_clicked() __attribute__((aligned(8)));
    void on_zInc_clicked();
    void resetChamberFan();
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void resetCoollingFan();
    void on_coolRightFanDec_clicked();
    void on_coolRightFanInc_clicked();
    void continuePrint();
    void completeDialogNext();

    const QMetaObject *metaObject() const;
    // Stock _ZTV5Print slot 1: _ZN5Print11qt_metacastEPKc @0x26c10d (.symtab, Thumb bit set)
    // (body anchored in moc_metacast.cpp; slot 0 metaObject and
    // slot 2 qt_metacall bodies are anchored below). Declared here
    // (override, like metaObject/qt_metacall) so this TU's Print
    // vtable view names slot 1 Print::qt_metacast, not the
    // inherited QDialog::qt_metacast.
    void *qt_metacast(const char *_clname);
    void beforeM114(QString _t1);
    void endM114(QString _t1);
    void setM114(QString _t1);
    __attribute__((noinline)) void closeDataWidget();
    void noFilament(ExtruderType _t1);
    void sig_autoCalibrationComplete();
    void printPauseToMain();
    void printBuildToMain();
    void setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    __attribute__((noinline)) void sig_preparationFinished();
    void sig_endUncompress(int _t1);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// Print/MainWindow offset pins (verified vs ff_batch11_print_wifi.cpp /
// ff_batch10_ui_core.cpp Print; Print body accesses: ui->labelLayerTotal
// @0x1305b0, m_printStatus @0x130a68, m_exclude.size() @0x130a68).
typedef char Print_m_recoveryTimer_at_0x14[__builtin_offsetof(Print, m_recoveryTimer) == 0x14 ? 1 : -1];
typedef char Print_ui_at_0x2c[__builtin_offsetof(Print, ui) == 0x2c ? 1 : -1];
typedef char Print_m_mutex_at_0x50[__builtin_offsetof(Print, m_mutex) == 0x50 ? 1 : -1];
typedef char Print_m_serial_at_0x60[__builtin_offsetof(Print, m_serial) == 0x60 ? 1 : -1];
typedef char Print_m_bPrepared_at_0x65[__builtin_offsetof(Print, m_bPrepared) == 0x65 ? 1 : -1];
typedef char Print_m_speed_at_0xb8[__builtin_offsetof(Print, m_speed) == 0xb8 ? 1 : -1];
typedef char Print_m_progressValue_at_0x100[__builtin_offsetof(Print, m_progressValue) == 0x100 ? 1 : -1];
typedef char Print_m_printStatus_at_0x110[__builtin_offsetof(Print, m_printStatus) == 0x110 ? 1 : -1];
typedef char Print_m_tempType_at_0x118[__builtin_offsetof(Print, m_tempType) == 0x118 ? 1 : -1];
typedef char Print_m_coolFan_at_0x3dc[__builtin_offsetof(Print, m_coolFan) == 0x3dc ? 1 : -1];
typedef char Print_m_chamberFan_at_0x3e4[__builtin_offsetof(Print, m_chamberFan) == 0x3e4 ? 1 : -1];
typedef char Print_m_printSetInfo_at_0x3ec[__builtin_offsetof(Print, m_printSetInfo) == 0x3ec ? 1 : -1];
typedef char Print_m_exclude_at_0x424[__builtin_offsetof(Print, m_exclude) == 0x424 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0012f108
// SYMBOL: _ZN5Print17doPrintStateClearESs
void Print::doPrintStateClear(std::string state)
{
    if (state.compare("setClearPlatform") == 0) {
        if (CancelDialog::instCancelDialog) {
            CancelDialog::instCancelDialog->setStateClear();
        }
        if (CompletePrintDialog::instCompletePrintDialog) {
            CompletePrintDialog::instCompletePrintDialog->setStateClear();
        }
    }
}

// Print::initPrintStep @0x0012f334: defined+anchored in
// ff_batch10_ui_core.cpp (toml-bound there); no duplicate body here.


// ADDRESS: FIRMWAREEXE 0x0012f5b8
// SYMBOL: _ZN5Print19checkLevelEachPrintEv
void Print::checkLevelEachPrint()
{
    QTimer::singleShot(10, this, "1getTemperature()");
    QTimer::singleShot(50, this, "1initWidget()");
}

// ADDRESS: FIRMWAREEXE 0x0012fdac
// SYMBOL: _ZN5Print19preparationFinishedEv
void Print::preparationFinished()
{
    sig_preparationFinished();
}

// ADDRESS: FIRMWAREEXE 0x00130150
// SYMBOL: _ZN5Print20on_dataReply_clickedEv
void Print::on_dataReply_clicked()
{
    m_dataReply = true;
    QTimer::singleShot(10, this, "1preHeatingPrint()");
}

// ADDRESS: FIRMWAREEXE 0x001305b0
// SYMBOL: _ZN5Print13getLayerValueEv
QString Print::getLayerValue()
{
    return ui->labelLayerTotal->text();
}

// ADDRESS: FIRMWAREEXE 0x00130a44
// SYMBOL: _ZN5Print16delayPauseStatusEv
void Print::delayPauseStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdPause();
    MainWindow::instMainWindow->m_polarClient->sendPauseStatus();
}

// ADDRESS: FIRMWAREEXE 0x00130a68
// SYMBOL: _ZN5Print23homePrintStartSendGcodeEv
void Print::homePrintStartSendGcode()
{
    m_printStatus = 2;
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    if (m_exclude.size() > 1) {
        ui->exclude->setVisible(true);
    } else {
        ui->exclude->setVisible(false);
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x00130b58
// SYMBOL: _ZN5Print17cancelDialogCloseEv
void Print::cancelDialogClose()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00130c64
// SYMBOL: _ZN5Print17delayResumeStatusEv
void Print::delayResumeStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdResume();
    MainWindow::instMainWindow->m_polarClient->sendResumeStatus();
}

// ADDRESS: FIRMWAREEXE 0x00130c88
// SYMBOL: _ZN5Print17on_detail_clickedEv
void Print::on_detail_clicked()
{
    if (m_detailShown) {
        m_detailShown = false;
        showDetailWidget(false);
    } else {
        m_detailShown = true;
        showDetailWidget(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x00130f90
// SYMBOL: _ZN5Print19on_speedDec_clickedEv
void Print::on_speedDec_clicked()
{
    m_speed -= 10;
    resetSpeed();
}

// ADDRESS: FIRMWAREEXE 0x00130fa0
// SYMBOL: _ZN5Print19on_speedInc_clickedEv
void Print::on_speedInc_clicked()
{
    m_speed += 10;
    resetSpeed();
}

// ADDRESS: FIRMWAREEXE 0x00130fb0
// SYMBOL: _ZN5Print20on_extruderL_clickedEv
void Print::on_extruderL_clicked()
{
    if (m_bPrepared) {
        m_tempType = TEMP_EXTRUDER_L;
        if (!SetTempDialog::instSetTempDialog) {
            int temp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
            SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
            SetTempDialog::instSetTempDialog->setVisible(true);
            QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
        }
    } else {
        QString text = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(text, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x001310ec
// SYMBOL: _ZN5Print19on_platform_clickedEv
void Print::on_platform_clicked()
{
    if (m_bPrepared) {
        m_tempType = TEMP_PLATFORM;
        if (!SetTempDialog::instSetTempDialog) {
            int temp = (int)MainWindow::instMainWindow->getBedTargetTemp();
            SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
            SetTempDialog::instSetTempDialog->setVisible(true);
            QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
        }
    } else {
        QString text = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(text, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0013140c
// SYMBOL: _ZN5Print29doCloseRecoveryProgressDialogEv
void Print::doCloseRecoveryProgressDialog()
{
    if (m_recoveryTimer) {
        m_recoveryTimer->stop();
    }
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->close();
        RecoveryProgressDialog::instRecoveryProgressDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0013142c
// SYMBOL: _ZN5Print19getRecoveryProgressEv
void Print::getRecoveryProgress()
{
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->setValue(m_serial->getRecoveryPrintSize());
    }
}

// ADDRESS: FIRMWAREEXE 0x00131450
// SYMBOL: _ZN5Print22on_extruderAdm_clickedEv
void Print::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00131454
// SYMBOL: _ZN5Print22on_platformAdm_clickedEv
void Print::on_platformAdm_clicked()
{
    on_platform_clicked();
}

// Print::trim @0x00131960: defined+anchored in ff_batch10_ui_core.cpp
// (toml-bound there); no duplicate body here.

// ADDRESS: FIRMWAREEXE 0x0013432c
// SYMBOL: _ZN5Print25doAutoCalibrationCompleteEv
void Print::doAutoCalibrationComplete()
{
    if (m_autoCalibClose_a6 || m_autoCalibClose_a8 || m_autoCalibClose_a7) {
        closeDataWidget();
        QTimer::singleShot(10, this, "1hideDataWidget()");
    } else {
        resetZcheck(true, true, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x00138228
// SYMBOL: _ZN5Print18filamentTotalCountEf
void Print::filamentTotalCount(float file)
{
    qDebug() << __FUNCTION__ << "filament total: " << file;
    getConfigFile()->configFile()->setFilamentCumulative(file);
}

// ADDRESS: FIRMWAREEXE 0x0013a4b0
// SYMBOL: _ZN5Print15on_zDec_clickedEv
void Print::on_zDec_clicked()
{
    m_zOffset = m_zOffset - 0.01;
    resetZOffset();
}

// ADDRESS: FIRMWAREEXE 0x0013a4e0
// SYMBOL: _ZN5Print15on_zInc_clickedEv
void Print::on_zInc_clicked()
{
    m_zOffset = m_zOffset + 0.01;
    resetZOffset();
}

// ADDRESS: FIRMWAREEXE 0x0013aa18
// SYMBOL: _ZN5Print21on_chamberDec_clickedEv
void Print::on_chamberDec_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan - 0.099;
    resetChamberFan();
}

// ADDRESS: FIRMWAREEXE 0x0013aa50
// SYMBOL: _ZN5Print21on_chamberInc_clickedEv
void Print::on_chamberInc_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan + 0.1;
    resetChamberFan();
}

// 60B stock body = 46B code + 2B nop + 4B nop.w + 8B pool; GCC
// 8-aligns the literal pool, so the extra 4B pad appears only when
// the function enters at 4 mod 8 (stock 0x13b0bc). Every preceding
// function in this TU ends 0 mod 8 (dec at .o 0x628, adr #28/56B vs
// stock #32/60B), and a top-level asm directive emits at .text
// start in GCC 4.9, so a 4B unanchored pad function shifts dec to
// 4 mod 8; dec grows to 60B and on_coolRightFanInc_clicked returns
// to 0 mod 8. Fragile to preceding sizes; recheck via rebrew test.
__attribute__((used, noinline)) static void print_cool_dec_pad4() {}

// Toml row FIRMWAREEXE.0x0013b0bc still carries the stale
// unqualified identity from ff_batch9_utils_app.cpp (name
// on_coolRightFanDec_clicked, symbol _on_coolRightFanDec_clicked),
// so `rebrew test print_ui.cpp` skips this anchor (39/40 tested).
// Anchor below matches firmwareExe .symtab (60B) and the body is
// RELOC-NORMALIZED MATCH 60/60 via explicit --va/--symbol/--size 60
// test (without --size it truncates to the stale 56B annotation);
// fixing the row needs
// `source binding rebind`, which refuses .cpp here (see header).
// ADDRESS: FIRMWAREEXE 0x0013b0bc
// SYMBOL: _ZN5Print26on_coolRightFanDec_clickedEv
void Print::on_coolRightFanDec_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = static_cast<float>(m_coolFan - 0.099);
    resetCoollingFan();
}

// ADDRESS: FIRMWAREEXE 0x0013b0f8
// SYMBOL: _ZN5Print26on_coolRightFanInc_clickedEv
void Print::on_coolRightFanInc_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = m_coolFan + 0.1;
    resetCoollingFan();
}

// ADDRESS: FIRMWAREEXE 0x001479d8
// SYMBOL: _ZN5Print18completeDialogNextEv
void Print::completeDialogNext()
{
    continuePrint();
}

// ============================================================
// moc_print.cpp (generated meta-object TU, grouped separately)
// ============================================================
// Stock STT_FILE moc_print.cpp block 0x0026b8c4..0x0026c138:
// metaObject / activate signal stubs (local indices 0..10) /
// qt_metacall. Kept in this consolidated -O2 TU only because the
// toml rows bind here; no body moves across the print.cpp /
// moc_print.cpp boundary (rehome/rebind refuse .cpp, see header).

// ADDRESS: FIRMWAREEXE 0x0026b8c4
// SYMBOL: _ZNK5Print10metaObjectEv
const QMetaObject *Print::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026b8d8
// SYMBOL: _ZN5Print10beforeM114E7QString
void Print::beforeM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b8f8
// SYMBOL: _ZN5Print7endM114E7QString
void Print::endM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b918
// SYMBOL: _ZN5Print7setM114E7QString
void Print::setM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b938
// SYMBOL: _ZN5Print15closeDataWidgetEv
void Print::closeDataWidget()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b948
// SYMBOL: _ZN5Print10noFilamentE12ExtruderType
void Print::noFilament(ExtruderType _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b96c
// SYMBOL: _ZN5Print27sig_autoCalibrationCompleteEv
void Print::sig_autoCalibrationComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b97c
// SYMBOL: _ZN5Print16printPauseToMainEv
void Print::printPauseToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b98c
// SYMBOL: _ZN5Print16printBuildToMainEv
void Print::printBuildToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b99c
// SYMBOL: _ZN5Print25setMainWindowButtonEnableEbbbbbb
void Print::setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6)
{
    void *_a[] = {
        0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t4)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t5)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t6))
    };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b9e8
// SYMBOL: _ZN5Print23sig_preparationFinishedEv
void Print::sig_preparationFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b9f8
// SYMBOL: _ZN5Print17sig_endUncompressEi
void Print::sig_endUncompress(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c138
// SYMBOL: _ZN5Print11qt_metacallEN11QMetaObject4CallEiPPv
int Print::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 93)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 93;
    }
    return _id;
}
