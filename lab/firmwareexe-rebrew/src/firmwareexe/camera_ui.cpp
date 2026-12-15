// TU boundary (consolidation review): single class-owned TU (Camera
// widget slots + helpers). Already consolidated in place; keep as one
// file, do not split per-slot or merge -O0 ffsdk helpers
// (ffsdk::Mutex shim below is declaration-only). Flags are NOT one
// set: the 42 rows bound here (file= this TU) use the default -O2
// cflags (rebrew-functions.toml), while the 8 Qt-gated anchors
// (sendVideoStreamError @0x21e690, setRtmpStreamStatus @0x21e930,
// clearCameraStreamer @0x22f7c4, closeCamera @0x22fb14,
// setRtmpStreamStatus @0x22fea8, emitSigCloseCamera @0x230fb4,
// emitSigOpenCamera @0x23115c, closeCamera @0x231364 -- the last
// six CameraControl/CameraFacade Qt-gated bodies) are size-only
// rows with per-row -O2 -std=gnu++11 -ffunction-sections + Qt
// include path cflags and sit inside __has_include(<QtCore/QString>)
// guards below. Anchors are VA-ordered within each flag group; the
// two cross-group inversions (sendFrame @0x21e8c8 before
// sendVideoStreamError @0x21e690; openCamera @0x231324 before
// emitSigCloseCamera @0x230fb4) are the Qt-gated group boundaries,
// not disorder -- do not interleave the groups. Spanning
// InputCamera (@0x21dc44+), PlayCameraVideo/ShowCameraPicture and
// CameraFacade clusters is intentional (original camera_ui.cpp TU,
// STT_FILE showCameraPicture.cpp/playCameraVideo.cpp/InputCamera.cpp/
// CameraControl.cpp/CameraFacade.cpp per tu-coverage.txt), not
// fragmentation. Class-owned sectioning (2026-12-14): each class
// section below is bannered == <Class> == with its VA span; decls
// precede their bodies contiguously, bodies VA-sorted per group.
// First-party FlashForge FUNCTIONs (ShowCameraPicture/
// PlayCameraVideo/InputCamera/CameraControl/CameraFacade): every
// row bound to this file in rebrew-functions.toml is first-party
// kind (42 FUNCTION; the 8 Qt-gated rows above are kind-less per
// audit). Qt 4.8.6 types below are stub declarations only (real
// headers under the Qt-gated cflags); no Qt template/inline weak
// symbol is defined in this TU.

#include <stdint.h>
#include <string>
#include <vector>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>

// __func__ .rodata anchor prime (cf. ff_batch11_mainwindow.cpp
// s_rodata_anchor_fn): GCC 4.9.4 pools __func__ string addresses
// (ldr [pc]) for every qDebug()/qCritical() user in this TU once
// an anchor __func__ array exists; without it the first-pooled
// user (CameraControl::closeCamera) materializes via movw/movt
// and misses stock by one pool word.
static const char *__attribute__((used)) s_camera_rodata_anchor_fn() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    uint8_t data[24];
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QDebug>
#include <QtCore/QByteArray>
#else
// QBasicAtomicInt stub mirroring upstream qatomic semantics
// (ref()/deref() via GCC __atomic builtins emit the stock
// ldrex/add.w|sub.w/strex/teq loop with no inline asm here).
struct QBasicAtomicInt {
    int _v;
    void ref() { __atomic_add_fetch(&_v, 1, __ATOMIC_RELAXED); }
    bool deref() { return __atomic_sub_fetch(&_v, 1, __ATOMIC_RELAXED) != 0; }
    operator int() const { return _v; }
};

void qFree(void *ptr);
class QByteArray {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        char *data;
        char array[1];
    };
    Data *d;
    static Data shared_null;
    QByteArray() : d(&shared_null) { d->ref.ref(); }
    ~QByteArray() { if (!d->ref.deref()) qFree(d); }
    void realloc(int size);
    void detach() { if (d->ref != 1 || d->data != d->array) realloc(d->size); }
    char *data() { detach(); return d->data; }
    const char *data() const { return d->data; }
};
class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1]; // Qt 4.8.6 qstring.h Data tail; sizeof(Data)==20 matches _ZN7QString11shared_nullE @0x6a1598 OBJECT 20 .bss (canonical moc_serial_object.cpp/moc_main_window.cpp; was void* data 16B)
    };
    Data *d; // +0x00 (4B, qstring.h Data*)
    static Data shared_null;
    QString() : d(&shared_null) { d->ref.ref(); }
    static void *fromAscii_helper(const char *str, int size);
    QString(const char *str) : d((Data *)fromAscii_helper(str, -1)) {}
    static QString fromAscii(const char *str, int size = -1);
    static void free(Data *p);
    QByteArray toLocal8Bit() const;
    ~QString() { if (!d->ref.deref()) free(d); }
};

// qCritical()/QDebug inline expansions (upstream qdebug.h under
// QT_NO_EXCEPTIONS: stock ~QDebug has cleanup-only landing pads).
// Layout matches upstream: QTextStream 8B (vptr+d_ptr), Stream
// 24B {ts,buffer,ref,type,space,message_output} with buffer+8,
// ref+12, type+16, space+20, message_output+21 (new(24) in stock).
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg };
template <typename Enum> class QFlags;
template <typename Enum>
class QFlags {
public:
    int i;
    QFlags(Enum f) : i(f) {}
    QFlags(const QFlags &f) : i(f.i) {}
};
class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0x0, ReadOnly = 0x1, WriteOnly = 0x2, ReadWrite = ReadOnly | WriteOnly };
};
class QTextStream {
    void *vptr_;
    void *d_ptr; // +0x04
public:
    QTextStream(QString *string, QFlags<QIODevice::OpenModeFlag> openMode);
    ~QTextStream();
    QTextStream &operator<<(const QString &s);
    QTextStream &operator<<(const char *c);
    QTextStream &operator<<(char c);
};
void qt_message_output(QtMsgType msgType, const char *msg);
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
    QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
};
static inline QDebug qCritical() { return QDebug(QtCriticalMsg); }
static inline QDebug qDebug() { return QDebug(QtDebugMsg); }
#endif

#if !defined(__has_include) || !__has_include(<QtCore/QString>)
template <typename T>
class QList {
public:
    void *d;
    void clear();
    int indexOf(const T &t, int from = 0) const;
};

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable,
                QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
                CreateInstance = 50 };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock slots 0..4 (_ZTV* = D1, D0, metaObject, qt_metacast,
    // qt_metacall per Qt 4.8.6 qobject.h; _ZTV15PlayCameraVideo
    // @0x3df128 funcslot13 = QDialog::setVisible);
    // fillers 5..12 (event..devType), setVisible at funcslot 13/+0x34.
    virtual ~QObject();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
};
#endif
class QWidget : public QObject {
public:
    // Funcslots 5..12 inherited from QObject above (event..devType);
    // setVisible is next new virtual = funcslot 13/+0x34. QDialog
    // receivers dispatch to QDialog::setVisible (stock funcslot13);
    // this TU calls setVisible only on QWidget receivers.
    virtual void setVisible(bool visible); // vtable +0x34 (funcslot 13)

    bool close();
    void setEnabled(bool enable);
};

class QAbstractButton : public QWidget {
public:
    void setChecked(bool checked);
};

// QDialog adds no non-virtual members (PlayCameraVideo ui stays at
// +0x18 either way); declared so the base matches firmwareExe
// _ZTI15PlayCameraVideo (base _ZTI7QDialog, ff_batch9_moc22.cpp).
class QDialog : public QWidget {
};

// QToolButton/QPushButton are QAbstractButton subclasses whose
// setEnabled resolves to the inherited QWidget::setEnabled symbol
// (_ZN7QWidget10setEnabledEb) in firmwareExe; the button types below
// only name the Ui members, they add no overrides in this TU.
class QToolButton : public QAbstractButton {
};

class QPushButton : public QAbstractButton {
};

// QCheckBox (ff_batch11_print_wifi.cpp ShowCameraPicture m_checkBoxes):
// setChecked resolves to QAbstractButton::setChecked, setVisible to
// QWidget::setVisible (vtable +0x34) here as in stock.
class QCheckBox : public QAbstractButton {
};

class QTime {
public:
    int mds;
    static QTime currentTime();
    QTime addMSecs(int ms) const;
    bool operator<(const QTime &other) const { return mds < other.mds; }
};

class QEventLoop {
public:
    enum ProcessEventsFlag { AllEvents = 0x00 };
};


class QCoreApplication {
public:
    static void processEvents(QFlags<QEventLoop::ProcessEventsFlag> flags, int maxtime);
};

class QMainWindow : public QWidget {
};

class OutputHttp {
public:
    void clearStreamerClient();
    void stopHttpServerPthread();
};

class Config {
public:
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class RTMPControl : public QObject { // _ZTI11RTMPControl base _ZTI7QObject (main_window.cpp)
public:
    bool sendVideoByRtmp(unsigned char *data, int flag, int len);
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    bool sendRtmpH264Frame(unsigned char *data, int len);
    // Canonical MainWindow layout (main_window.cpp /
    // ff_batch11_mainwindow.cpp): +0x16c is RTMPControl* m_rtmpControl.
    // InputCamera::setRtmpStreamStatus @0x21eabc loads that word
    // (movw #0x1878/movt #0x6a -> instMainWindow @0x6a1878, then
    // ldr.w [r3,#0x16c] @0x21eac8 -> m_streamFlag @+0x34c); the load
    // is pointer-width, so spelling it RTMPControl* vs int is
    // codegen-identical. m_streamFlag is int in InputCamera below.
#if defined(__has_include) && __has_include(<QtCore/QString>)
    uint8_t pad16c[0x164]; // real QObject head 8B vs stub 4B
#else
    uint8_t pad16c[0x168];
#endif
    RTMPControl *m_rtmpControl; // +0x16c (main_window.cpp canonical)
};

struct CameraClientInfo {
    uint8_t pad0[8];
    int clientCount;       // +0x08
    pthread_mutex_t mutex; // +0x0c
};

struct V4l2FmtDesc {
    uint32_t index;        // +0x00
    uint32_t type;         // +0x04
    uint32_t flags;        // +0x08
    uint8_t description[32]; // +0x0c
    uint32_t pixelformat;  // +0x2c
    uint32_t reserved[4];  // +0x30
};

// V4L2 ioctl structs at InputCamera slots below, canonical per
// ff_batch10_camera.cpp (same spellings/sizes there; declared here
// so the InputCamera members can be typed instead of pad bytes).
struct V4l2Format {
    uint32_t type;        // +0x00 (VIDIOC_G_FMT ioctl 0xc0cc5604)
    uint32_t width;       // +0x04 (pix.width)
    uint32_t height;      // +0x08 (pix.height)
    uint32_t pixelformat; // +0x0c ('MJPG')
    uint32_t field;       // +0x10 (pix.field)
};

struct V4l2StreamParm {
    uint8_t pad0[12];     // +0x00..+0x0b
    uint32_t numerator;   // +0x0c
    uint32_t denominator; // +0x10
};

struct V4l2RequestBuffers {
    uint32_t count;    // +0x00
    uint32_t type;     // +0x04
    uint32_t memory;   // +0x08
    uint32_t reserved[2]; // +0x0c (20B total)
};

struct V4l2Buffer {
    uint32_t index;    // +0x00
    uint32_t type;     // +0x04
    uint8_t pad0[0x28]; // +0x08..+0x2f (bytesused/flags/field/timestamp/...)
    uint32_t memory;   // +0x30
    uint32_t offset;   // +0x34
    uint32_t length;   // +0x38
    uint8_t pad1[0x08]; // +0x3c..+0x43 (68B total)
};

enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

// Canonical names/offsets per ff_batch11_print_wifi.cpp
// Ui_ShowCameraPicture (setupUi 0x174da0 objectNames): +0x18 back,
// +0x4c widgetTip, +0x50 groupBox2, +0x60 selectAllBtn, +0x64 groupBox.
// camera_ui bodies load only +0x50/+0x64 here (initWidgetShow
// 0x16cff2/0x16cffe); naming the remaining slots (same sizes/types
// as the canonical TU) does not change codegen.
struct Ui_ShowCameraPicture {
    uint8_t pad00[0x18];
    QWidget *back;         // +0x18 (was w18)
    uint8_t pad1c[0x30];
    QPushButton *widgetTip; // +0x4c (was titleBtn)
    QWidget *groupBox2;    // +0x50 (was selectBar)
    uint8_t pad54[0x0c];
    QWidget *selectAllBtn; // +0x60 (was selectBtn)
    QWidget *groupBox;     // +0x64 (was pageBar)
};

// Canonical per ff_batch11_print_wifi.cpp (20B element).
struct CameraFileItem {
    uint8_t data[20];
};

// ============================================================
// == ShowCameraPicture: 0x0016cc14..0x001726a8 (STT_FILE showCameraPicture.cpp)
// ============================================================
// QWidget-derived (ff_batch11_print_wifi.cpp: ui at +0x20 under a 0x14
// QWidget base; ff_batch9_qwidget_thunks.cpp _ZThn8 thunk; moc21
// _ZTI17ShowCameraPicture base _ZTI7QDialog). Stub QWidget above is
// vptr-only (4B), so pad0[0x14] keeps verified offsets (+0x18..+0x7c).
class ShowCameraPicture : public QDialog {
public:
    uint8_t pad0[0x14];
    QList<QString> m_selectedList; // +0x18 (initWidgetShow add r0,#0x18 -> QList::clear)
    uint8_t pad1[4];
    Ui_ShowCameraPicture *ui;      // +0x20
    // m_files vector<CameraFileItem> (12B) per
    // ff_batch11_print_wifi.cpp ShowCameraPicture (on_select_clicked
    // reads size there); no camera_ui body touches it, layout only.
    std::vector<CameraFileItem> m_files; // +0x24 (12B)
    ShowCameraImageVideo m_mode;   // +0x30 (initWidgetShow/currentRootPath cmp #1; was int)
    uint8_t pad3[4];
    QPushButton *m_picBtns[4];     // +0x38 (ff_batch11_print_wifi.cpp)
    QCheckBox *m_checkBoxes[4];    // +0x48 (ff_batch11_print_wifi.cpp; was m_boxes QAbstractButton*)
    uint8_t pad4[0x6c - 0x58];
    int m_page;                    // +0x6c (print_wifi TU; untouched here, kept for parity)
    uint8_t pad5[0x7c - 0x70];
    bool m_bSelectMode;            // +0x7c (canonical print_wifi name; was m_isSelecting)

    void disableBox();
    void selectBox(bool checked);
    QString currentRootPath();
    void sig_copyFailed();
    void sig_copySuccessful();
    void copyFail();
    void copySuccessful();
    void initWidgetShow(ShowCameraImageVideo mode);
    void refreshCheckBox(int index, const QString &path);
    void showVideoInfo();
    void showVideoPage();
    void showAlbumInfo();
    void showPicturePage();
};

// ADDRESS: FIRMWAREEXE 0x0016cc14
// SYMBOL: _ZN17ShowCameraPicture10disableBoxEv
void ShowCameraPicture::disableBox()
{
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setEnabled(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016cc30
// SYMBOL: _ZN17ShowCameraPicture9selectBoxEb
void ShowCameraPicture::selectBox(bool checked)
{
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setChecked(checked);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016cc4c
// SYMBOL: _ZN17ShowCameraPicture15currentRootPathEv
QString ShowCameraPicture::currentRootPath()
{
    if (m_mode == 1) {
        return QString("/data/camera/video");
    }
    return QString("/data/camera/jpeg");
}

// ADDRESS: FIRMWAREEXE 0x0016cca4
// SYMBOL: _ZN17ShowCameraPicture8copyFailEv
void ShowCameraPicture::copyFail()
{
    sig_copyFailed();
}

// ADDRESS: FIRMWAREEXE 0x0016cca8
// SYMBOL: _ZN17ShowCameraPicture14copySuccessfulEv
void ShowCameraPicture::copySuccessful()
{
    sig_copySuccessful();
}

// ADDRESS: FIRMWAREEXE 0x0016cfe0
// SYMBOL: _ZN17ShowCameraPicture14initWidgetShowE20ShowCameraImageVideo
void ShowCameraPicture::initWidgetShow(ShowCameraImageVideo)
{
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(false);
    }
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setChecked(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016d0a8
// SYMBOL: _ZN17ShowCameraPicture15refreshCheckBoxEiRK7QString
void ShowCameraPicture::refreshCheckBox(int index, const QString &path)
{
    if (index < 0 || index > 3) {
        return;
    }
    if (!m_bSelectMode) {
        m_checkBoxes[index]->setVisible(false);
        return;
    }
    m_checkBoxes[index]->setChecked(m_selectedList.indexOf(path, 0) >= 0);
    m_checkBoxes[index]->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x001725e0
// SYMBOL: _ZN17ShowCameraPicture13showVideoPageEv
void ShowCameraPicture::showVideoPage()
{
    showVideoInfo();
}

// ADDRESS: FIRMWAREEXE 0x001726a8
// SYMBOL: _ZN17ShowCameraPicture15showPicturePageEv
void ShowCameraPicture::showPicturePage()
{
    showAlbumInfo();
}

// Ui_PlayCameraVideo offsets/names from Ui_PlayCameraVideo::setupUi
// (0x0017c7d8) in firmwareExe: QToolButton ctor stores playBtn@+0x04,
// exportBtn@+0x08, back@+0x0c, delectBtn@+0x18, each followed by
// setObjectName("<same>"); slots on_exportBtn_clicked/
// on_delectBtn_clicked/on_playBtn_clicked/on_back_clicked in
// ff_batch9_moc22.cpp. Members stay QToolButton* here, but setEnableBtn
// still resolves to the inherited QWidget::setEnabled symbol.
// Gap slots: setupUi stores label@+0x10 (str [r4,#0x10] @0x17cb1e,
// objectName "label" @0x39ed8c) and fileName@+0x14 (str [r4,#0x14]
// @0x17cb86, objectName "fileName" @0x3b2ae8); both are QWidget*
// widgets (ctor 0x30048/PLT + setObjectName), not pads.
struct Ui_PlayCameraVideo {
    QWidget *dataWidget;     // +0x00 (setupUi, setObjectName "dataWidget")
    QToolButton *playBtn;    // +0x04
    QToolButton *exportBtn;  // +0x08
    QToolButton *back;       // +0x0c
    QWidget *label;          // +0x10 (setupUi @0x17cb1e)
    QWidget *fileName;       // +0x14 (setupUi @0x17cb86)
    QToolButton *delectBtn;  // +0x18
};

// ============================================================
// == PlayCameraVideo: 0x001785e8..0x0017882c (STT_FILE playCameraVideo.cpp)
// ============================================================
class PlayCameraVideo : public QDialog {
public:
    // m_filePath +0x14 (ctor @0x179890 arg QString rep store; canonical
    // include/classes/PlayCameraVideo.h) precedes ui* +0x18; stub
    // QDialog head is 0x10 so pad brings m_filePath to +0x14.
    uint8_t pad0[0x14 - sizeof(QDialog)];
    QString m_filePath;           // +0x14 (ctor @0x179890)
    Ui_PlayCameraVideo *ui;       // +0x18 (ctor @0x1798ac)

    void sig_copyFinished();
    void sig_copyFail();
    void on_back_clicked();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void on_playBtn_clicked();
    void slot_copyFinished();
    void slot_copyFail();
    void copyFinished();
    void copyFail();
    void delayTime(int msec);
    void setEnableBtn(bool enable);
};

// ADDRESS: FIRMWAREEXE 0x001785e8
// SYMBOL: _ZN15PlayCameraVideo15on_back_clickedEv
void PlayCameraVideo::on_back_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00178718
// SYMBOL: _ZN15PlayCameraVideo12copyFinishedEv
void PlayCameraVideo::copyFinished()
{
    sig_copyFinished();
}

// ADDRESS: FIRMWAREEXE 0x0017871c
// SYMBOL: _ZN15PlayCameraVideo8copyFailEv
void PlayCameraVideo::copyFail()
{
    sig_copyFail();
}

// ADDRESS: FIRMWAREEXE 0x001787f4
// SYMBOL: _ZN15PlayCameraVideo9delayTimeEi
void PlayCameraVideo::delayTime(int msec)
{
    QTime dieTime = QTime::currentTime().addMSecs(msec);
    while (QTime::currentTime() < dieTime) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    }
}

// ADDRESS: FIRMWAREEXE 0x0017882c
// SYMBOL: _ZN15PlayCameraVideo12setEnableBtnEb
void PlayCameraVideo::setEnableBtn(bool enable)
{
    ui->delectBtn->setEnabled(enable);
    ui->exportBtn->setEnabled(enable);
    ui->playBtn->setEnabled(enable);
    ui->back->setEnabled(enable);
}
// ============================================================
// == InputCamera: 0x0021dc44..0x0021e8c8 default -O2 + Qt-gated
//    0x0021e690/0x0021e930 (STT_FILE InputCamera.cpp)
// ============================================================
// _ZTI11InputCamera @0x3e5c64 12B si_class (base _ZTI7QObject
// @0x6a14d8), _ZTV11InputCamera @0x3e5c70 56 .rodata (slots:
// metaObject/qt_metacast/qt_metacall/D1/D0/event...), SMO
// @0x3e5bf8 16B super QObject. Stub-QObject base is vptr-only (4B);
// pad0 keeps m_rtmpStreamStatus at +0x20 (real QObject is 8B).
class InputCamera : public QObject {
public:
#if defined(__has_include) && __has_include(<QtCore/QString>)
    uint8_t pad0[0x18]; // real QObject is 8B (vptr+d_ptr)
#else
    uint8_t pad0[0x1c]; // stub QObject is 4B (vptr only)
#endif
    bool m_rtmpStreamStatus;    // +0x20
    uint8_t pad1[3];
    ffsdk::Mutex m_rtmpMutex;   // +0x24 (24B -> 0x3c)
    // Canonical per ff_batch10_camera.cpp (evidenced there; no
    // camera_ui body touches +0x3c..+0x303 except m_fd/m_fmtDesc,
    // so typing the pads is codegen-neutral -- offsets unchanged):
    // device path string at +0x54 (ctor 0x21eb84 string-ctor
    // "/dev/video0"), frame size +0x5c/+0x60 (ctor stores 480/640),
    // v4l2_format +0x10c, stream parm +0x1d8, requestbuffers
    // +0x2a4, v4l2_buffer +0x2b8, mmap starts +0x2fc, thread +0x300.
    uint8_t pad3c[0x18];        // +0x3c..+0x53
    std::string m_devPath;      // +0x54 ("/dev/video0")
    int m_fd;                   // +0x58
    int m_frameWidth;           // +0x5c (480)
    int m_frameHeight;          // +0x60 (640)
    uint8_t pad64[0xcc - 0x64]; // +0x64..+0xcb
    V4l2FmtDesc m_fmtDesc;      // +0xcc (64B -> 0x10c)
    V4l2Format m_fmt;           // +0x10c (20B -> +0x120)
    uint8_t pad120[0x1d8 - 0x120]; // +0x120..+0x1d7
    V4l2StreamParm m_streamParm;   // +0x1d8 (20B -> +0x1ec)
    uint8_t pad1ec[0x2a4 - 0x1ec]; // +0x1ec..+0x2a3
    V4l2RequestBuffers m_reqBufs;  // +0x2a4 (20B -> +0x2b8)
    V4l2Buffer m_v4l2Buffer;       // +0x2b8 (68B -> +0x2fc)
    void *m_mmapStarts;            // +0x2fc (calloc(count,8) array)
    pthread_t m_thread;            // +0x300 (capture thread handle)
    CameraClientInfo *m_clientInfo; // +0x304
    pthread_mutex_t m_snapMutex;    // +0x308 (24B -> 0x320)
    pthread_mutex_t m_openMutex;    // +0x320 (24B -> 0x338)
    bool m_snapShot;                // +0x338
    bool m_cameraOpenStatus;        // +0x339
    uint8_t pad33a[2];
    // Canonical per ff_batch10_camera.cpp: std::string (4B COW) at
    // +0x33c/+0x340 (setSnapshotDir 0x21dfc8 add.w #0x33c;
    // setSnapShotFileName 0x21dcfc add.w #0x340), wait-time int at
    // +0x344 (ctor 0x21ec02 str.w [r4,#0x344]=0x4e20). Same +0x348
    // tail as before; no camera_ui body touches these slots.
    std::string m_snapDir;          // +0x33c
    std::string m_snapFileName;     // +0x340
    int m_cameraCaptureWaitTime;    // +0x344
    bool m_transforImageError;      // +0x348
    uint8_t pad6[3];
    int m_streamFlag;               // +0x34c
    bool m_canSendFrame;            // +0x350
    uint8_t pad7[3];
    ffsdk::Mutex m_errorMutex;      // +0x354 (24B -> 0x36c)
    bool m_cameraRunning;           // +0x36c
    uint8_t pad8[3];
    ffsdk::Mutex m_runningMutex;    // +0x370 (24B -> 0x388)
    bool m_cameraThreadExited;      // +0x388
    uint8_t pad9[3];
    ffsdk::Mutex m_exitMutex;       // +0x38c

    int checkCameraSupportFormat();
    int getConnectedClientNumber();
    void setSnapShot(bool snap);
    bool getSnapShot();
    // int returns proven in ff_batch10_camera.cpp (setSnapshotDir
    // mov.w r0,#-1/movs r0,#0); void here conflicted across TUs.
    int setSnapshotDir(const std::string &dir);
    int setSnapShotFileName(const std::string &name);
    int getSnapShotFilePathName(std::string &path);
    void setCameraCaptureWaitTime(int waitTime);
    void setCameraOpenStatus(bool status);
    bool getCameraOpenStatus();
    bool getTransforImageError();
    bool getRtmpStreamStatus();
    bool getCameraRunning();
    void setCameraThreadExited(bool exited);
    bool getCameraThreadExited();
    void sendVideoStreamError();
    void sendFrame(unsigned char *data, int len);
    int setRtmpStreamStatus(bool status);
    void transforImageError(bool error);
    void stopCamera();
};

// ADDRESS: FIRMWAREEXE 0x0021dc44
// SYMBOL: _ZN11InputCamera24checkCameraSupportFormatEv
int InputCamera::checkCameraSupportFormat()
{
    if (m_fd < 0) {
        return -1;
    }
    m_fmtDesc.index = 0;
    m_fmtDesc.type = 1;
    while (ioctl(m_fd, 0xc0405602, &m_fmtDesc) != -1) {
        printf("%d: %s\n", m_fmtDesc.index + 1, m_fmtDesc.description);
        m_fmtDesc.index++;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dca0
// SYMBOL: _ZN11InputCamera24getConnectedClientNumberEv
int InputCamera::getConnectedClientNumber()
{
    pthread_mutex_lock(&m_clientInfo->mutex);
    int num = m_clientInfo->clientCount;
    pthread_mutex_unlock(&m_clientInfo->mutex);
    return num;
}

// ADDRESS: FIRMWAREEXE 0x0021dcc0
// SYMBOL: _ZN11InputCamera11setSnapShotEb
void InputCamera::setSnapShot(bool snap)
{
    pthread_mutex_lock(&m_snapMutex);
    m_snapShot = snap;
    pthread_mutex_unlock(&m_snapMutex);
}

// ADDRESS: FIRMWAREEXE 0x0021dce0
// SYMBOL: _ZN11InputCamera11getSnapShotEv
bool InputCamera::getSnapShot()
{
    pthread_mutex_lock(&m_snapMutex);
    bool ret = m_snapShot;
    pthread_mutex_unlock(&m_snapMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021ded8
// SYMBOL: _ZN11InputCamera19setCameraOpenStatusEb
void InputCamera::setCameraOpenStatus(bool status)
{
    pthread_mutex_lock(&m_openMutex);
    m_cameraOpenStatus = status;
    pthread_mutex_unlock(&m_openMutex);
}

// ADDRESS: FIRMWAREEXE 0x0021def8
// SYMBOL: _ZN11InputCamera19getCameraOpenStatusEv
__attribute__((noinline))
bool InputCamera::getCameraOpenStatus()
{
    pthread_mutex_lock(&m_openMutex);
    bool ret = m_cameraOpenStatus;
    pthread_mutex_unlock(&m_openMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021df14
// SYMBOL: _ZN11InputCamera21getTransforImageErrorEv
__attribute__((noinline))
bool InputCamera::getTransforImageError()
{
    m_errorMutex.lock();
    bool ret = m_transforImageError;
    m_errorMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021df30
// SYMBOL: _ZN11InputCamera19getRtmpStreamStatusEv
bool InputCamera::getRtmpStreamStatus()
{
    m_rtmpMutex.lock();
    bool ret = m_rtmpStreamStatus;
    m_rtmpMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021df4c
// SYMBOL: _ZN11InputCamera16getCameraRunningEv
bool InputCamera::getCameraRunning()
{
    m_runningMutex.lock();
    bool ret = m_cameraRunning;
    m_runningMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021df68
// SYMBOL: _ZN11InputCamera21setCameraThreadExitedEb
void InputCamera::setCameraThreadExited(bool exited)
{
    m_exitMutex.lock();
    m_cameraThreadExited = exited;
    m_exitMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0021df88
// SYMBOL: _ZN11InputCamera21getCameraThreadExitedEv
bool InputCamera::getCameraThreadExited()
{
    m_exitMutex.lock();
    bool ret = m_cameraThreadExited;
    m_exitMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0021e8c8
// SYMBOL: _ZN11InputCamera9sendFrameEPhi
void InputCamera::sendFrame(unsigned char *data, int len)
{
    if (getCameraRunning()) {
        MainWindow *mw = MainWindow::instMainWindow;
        if (mw && mw->getNetworkConnectStatus() && m_streamFlag && m_canSendFrame) {
            if (!mw->sendRtmpH264Frame(data, len)) {
                m_canSendFrame = false;
                sleep(3);
                sendVideoStreamError();
            }
        }
    }
}

#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x0021e690
// SYMBOL: _ZN11InputCamera20sendVideoStreamErrorEv
void InputCamera::sendVideoStreamError()
{
    m_rtmpMutex.lock();
    bool status = m_rtmpStreamStatus;
    m_rtmpMutex.unlock();
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "cnt status: " << status;
    if (status) {
        transforImageError(true);
    } else {
        transforImageError(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0021e930
// SYMBOL: _ZN11InputCamera19setRtmpStreamStatusEb
int InputCamera::setRtmpStreamStatus(bool status)
{
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "isPush: " << status;
    transforImageError(false);
    m_rtmpMutex.lock();
    if (status) {
        m_streamFlag = (int)(uintptr_t)MainWindow::instMainWindow->m_rtmpControl;
        m_canSendFrame = true;
        m_rtmpStreamStatus = true;
    } else {
        m_canSendFrame = false;
        m_rtmpStreamStatus = false;
        m_streamFlag = 0;
    }
    sleep(1);
    m_rtmpMutex.unlock();
    return 0;
}
#endif

// ============================================================
// == CameraControl: 0x0022f720..0x0022f7b0 default -O2 + Qt-gated
//    0x0022f7c4/0x0022fb14/0x0022fea8 (STT_FILE CameraControl.cpp)
// ============================================================
// _ZTI13CameraControl @0x3e5dd4 12B si_class (base _ZTI7QObject
// @0x6a14d8), _ZTV13CameraControl @0x3e5de0 56 .rodata, SMO
// @0x3e5d68 16B super QObject. Pad keeps m_inputCamera at +0x88.
class CameraControl : public QObject {
public:
#if defined(__has_include) && __has_include(<QtCore/QString>)
    uint8_t pad0[0x80]; // real QObject is 8B (vptr+d_ptr)
#else
    uint8_t pad0[0x84]; // stub QObject is 4B (vptr only)
#endif
    InputCamera *m_inputCamera; // +0x88
    OutputHttp *m_outputHttp;   // +0x8c (clear/closeCamera ldr [this,#0x8c])
    uint8_t pad1[0x1c];
    bool m_stopSnapshot;        // +0xac
    uint8_t pad2[3];
    ffsdk::Mutex m_stopMutex;   // +0xb0

    void stopShotnapPicture(bool stop);
    bool getStopShotnapPicture();
    bool getCameraOpenStatus();
    bool getCameraErrorStatus();
    int setSnapshotDir(const std::string &dir);
    int setSnapShotFileName(const std::string &name);
    int getSnapShotFilePathName(std::string &path);
    int setCameraCaptureWaitTime(int waitTime);
    void clearCameraStreamer();
    int setRtmpStreamStatus(bool status);
    int openCamera();
    int closeCamera();
    void destroyInputAndOutputClass();
};

// ADDRESS: FIRMWAREEXE 0x0022f720
// SYMBOL: _ZN13CameraControl18stopShotnapPictureEb
__attribute__((noinline))
void CameraControl::stopShotnapPicture(bool stop)
{
    m_stopMutex.lock();
    m_stopSnapshot = stop;
    m_stopMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0022f740
// SYMBOL: _ZN13CameraControl21getStopShotnapPictureEv
bool CameraControl::getStopShotnapPicture()
{
    m_stopMutex.lock();
    bool ret = m_stopSnapshot;
    m_stopMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0022f75c
// SYMBOL: _ZN13CameraControl19getCameraOpenStatusEv
bool CameraControl::getCameraOpenStatus()
{
    if (m_inputCamera) {
        return m_inputCamera->getCameraOpenStatus();
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0022f768
// SYMBOL: _ZN13CameraControl20getCameraErrorStatusEv
__attribute__((noinline))
bool CameraControl::getCameraErrorStatus()
{
    if (m_inputCamera) {
        return m_inputCamera->getTransforImageError();
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0022f774
// SYMBOL: _ZN13CameraControl14setSnapshotDirERKSs
int CameraControl::setSnapshotDir(const std::string &dir)
{
    if (m_inputCamera) {
        m_inputCamera->setSnapshotDir(dir);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0022f788
// SYMBOL: _ZN13CameraControl19setSnapShotFileNameERKSs
int CameraControl::setSnapShotFileName(const std::string &name)
{
    if (m_inputCamera) {
        m_inputCamera->setSnapShotFileName(name);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0022f79c
// SYMBOL: _ZN13CameraControl23getSnapShotFilePathNameERSs
int CameraControl::getSnapShotFilePathName(std::string &path)
{
    if (m_inputCamera) {
        m_inputCamera->getSnapShotFilePathName(path);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0022f7b0
// SYMBOL: _ZN13CameraControl24setCameraCaptureWaitTimeEi
int CameraControl::setCameraCaptureWaitTime(int waitTime)
{
    if (m_inputCamera) {
        m_inputCamera->setCameraCaptureWaitTime(waitTime);
    }
    return 0;
}

#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x0022f7c4
// SYMBOL: _ZN13CameraControl19clearCameraStreamerEv
void CameraControl::clearCameraStreamer()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << "clearCameraStreamer";
    if (m_inputCamera && m_outputHttp) {
        m_outputHttp->clearStreamerClient();
    }
}

// ADDRESS: FIRMWAREEXE 0x0022fb14
// SYMBOL: _ZN13CameraControl11closeCameraEv
int CameraControl::closeCamera()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __func__;
    if (m_inputCamera && m_outputHttp) {
        m_outputHttp->stopHttpServerPthread();
        m_inputCamera->stopCamera();
        destroyInputAndOutputClass();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0022fea8
// SYMBOL: _ZN13CameraControl19setRtmpStreamStatusEb
int CameraControl::setRtmpStreamStatus(bool status)
{
    qDebug() << "../source/videoStreamer/CameraControl.cpp" << __func__ << "isPush: " << status;
    if (m_inputCamera) {
        m_inputCamera->setRtmpStreamStatus(status);
    }
    return 0;
}
#endif

// ============================================================
// == CameraFacade: 0x00230f20..0x00231324 default -O2 + Qt-gated
//    0x00230fb4/0x0023115c/0x00231364 (STT_FILE CameraFacade.cpp)
// ============================================================
// _ZTI12CameraFacade @0x3e5ef0 12B si_class (base _ZTI7QObject
// @0x6a14d8), _ZTV12CameraFacade @0x3e5f00 56 .rodata, SMO
// @0x3e5e20 16B super QObject. Pad keeps m_openMutex at +0x20.
class CameraFacade : public QObject {
public:
    // Six-Mutex canonical map per ff_batch8_singletons.cpp (ctor
    // @0x230e60 Mutex ctors at +0x08/+0x20/+0x38/+0x50/+0x68/+0x80;
    // D1 @0x23153c reverse dtors): pad bytes below become typed
    // 24B ffsdk::Mutex slots at identical offsets (+0x08/+0x38/
    // +0x50/+0x80). m_shotMutex guards doShotPicture @0x231f18,
    // m_shotThreadMutex guards +0x9b in startShotPictureThread
    // @0x231a08. +0x08/+0x50 stay m_mutex0/m_mutex3 pad slots (no locker
    // names them; renamed from pad_mtx0/pad_mtx3 -- same offsets).
    // Stub-QObject base is vptr-only (4B); pad0[4] restores
    // real-QObject 8B head so all six Mutex slots land at the
    // canonical offsets above. Tests below lock +0x98 byte via
    // m_runningMutex and +0x9c m_control. m_shotThreadStarted
    // (+0x9b) named per singletons (ctor strb 0 @0x230eb0).
#if defined(__has_include) && __has_include(<QtCore/QString>)
    // real QObject head is 8B; no pad needed
#else
    uint8_t pad0[4];               // +0x04..+0x07 (stub d_ptr space)
#endif
    ffsdk::Mutex m_mutex0;         // +0x08 (unnamed Mutex slot; 24B -> +0x20)
    ffsdk::Mutex m_openMutex;      // +0x20 (24B -> 0x38)
    ffsdk::Mutex m_shotMutex;      // +0x38 (doShotPicture MutexLocker @0x231f26)
    ffsdk::Mutex m_mutex3;         // +0x50 (unnamed Mutex slot)
    ffsdk::Mutex m_runningMutex;   // +0x68 (24B -> 0x80)
    ffsdk::Mutex m_shotThreadMutex; // +0x80 (startShotPictureThread MutexLocker @0x231a08)
    bool m_cameraRunning;          // +0x98
    uint8_t pad99[2];
    bool m_shotThreadStarted;      // +0x9b
    CameraControl *m_control;    // +0x9c

    void sig_mainCameraStatus(bool status);
    void sig_cameraHappendError();
    void emitSigOpenCamera();
    void emitSigCloseCamera();
    void emitSigOpenError();
    void clearCameraStreamer();
    void setCameraRunning(bool running);
    bool getCameraRunning();
    void setRtmpStreamStatus(bool status);
    bool getCameraErrorStatus();
    void cameraHappendError();
    int openCamera();
    int closeCamera();
};

// ADDRESS: FIRMWAREEXE 0x00230f20
// SYMBOL: _ZN12CameraFacade16emitSigOpenErrorEv
void CameraFacade::emitSigOpenError()
{
    setCameraRunning(false);
    m_control->stopShotnapPicture(true);
    sig_mainCameraStatus(false);
}

// ADDRESS: FIRMWAREEXE 0x00230f50
// SYMBOL: _ZN12CameraFacade19clearCameraStreamerEv
void CameraFacade::clearCameraStreamer()
{
    if (m_control) {
        m_control->clearCameraStreamer();
    }
}

// ADDRESS: FIRMWAREEXE 0x00230f5c
// SYMBOL: _ZN12CameraFacade16setCameraRunningEb
void CameraFacade::setCameraRunning(bool running)
{
    m_runningMutex.lock();
    m_cameraRunning = running;
    m_runningMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x00230f7c
// SYMBOL: _ZN12CameraFacade16getCameraRunningEv
bool CameraFacade::getCameraRunning()
{
    m_runningMutex.lock();
    bool ret = m_cameraRunning;
    m_runningMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00230f98
// SYMBOL: _ZN12CameraFacade19setRtmpStreamStatusEb
void CameraFacade::setRtmpStreamStatus(bool status)
{
    if (m_control) {
        m_control->setRtmpStreamStatus(status);
    }
}

// ADDRESS: FIRMWAREEXE 0x00230fa4
// SYMBOL: _ZN12CameraFacade20getCameraErrorStatusEv
bool CameraFacade::getCameraErrorStatus()
{
    if (m_control) {
        return m_control->getCameraErrorStatus();
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x00230fb0
// SYMBOL: _ZN12CameraFacade18cameraHappendErrorEv
void CameraFacade::cameraHappendError()
{
    sig_cameraHappendError();
}

// ADDRESS: FIRMWAREEXE 0x00231324
// SYMBOL: _ZN12CameraFacade10openCameraEv
int CameraFacade::openCamera()
{
    m_openMutex.lock();
    int ret = -1;
    if (m_control) {
        ret = m_control->openCamera();
        if (ret < 0) {
            emitSigOpenError();
            m_openMutex.unlock();
            return ret;
        }
        emitSigOpenCamera();
    }
    m_openMutex.unlock();
    return ret;
}


#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x00230fb4
// SYMBOL: _ZN12CameraFacade18emitSigCloseCameraEv
void CameraFacade::emitSigCloseCamera()
{
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << "emitSigCloseCamera";
    getConfigFile()->configFile()->setCameraStatus(false);
    getConfigFile()->configFile()->setCameraVideoStatus(false);
}

// ADDRESS: FIRMWAREEXE 0x0023115c
// SYMBOL: _ZN12CameraFacade17emitSigOpenCameraEv
void CameraFacade::emitSigOpenCamera()
{
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    setCameraRunning(true);
    getConfigFile()->configFile()->setCameraStatus(true);
    m_control->stopShotnapPicture(false);
    sig_mainCameraStatus(true);
}

// ADDRESS: FIRMWAREEXE 0x00231364
// SYMBOL: _ZN12CameraFacade11closeCameraEv
int CameraFacade::closeCamera()
{
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    m_openMutex.lock();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
    m_control->stopShotnapPicture(true);
    if (m_control) {
        m_control->closeCamera();
    }
    emitSigCloseCamera();
    sync();
    m_openMutex.unlock();
    return 0;
}

#endif
