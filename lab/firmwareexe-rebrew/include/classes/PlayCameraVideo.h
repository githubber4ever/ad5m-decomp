#ifndef REBREW_SCAFFOLD_PLAYCAMERAVIDEO_H
#define REBREW_SCAFFOLD_PLAYCAMERAVIDEO_H
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): canonical
// PlayCameraVideo/Ui_PlayCameraVideo layout header (STT_FILE
// playCameraVideo.cpp TU, 12/24 matched per tu-coverage.txt).
// Matched bodies live in camera_ui.cpp; signal emitters in
// moc_ui_signals.cpp; 12 unmatched VAs stay in
// skeletons/playCameraVideo.cpp for first-party decompilation.
// Folding into one playcameravideo.cpp TU needs rehome-per-VA
// (toml outside this header's writable scope). Decl-only here.

#include <QtCore/QString>
#include <QtGui/QDialog>

#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Icon_Type (oneButtonDialogShow 1st arg
// _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString
// @0x1785ec forwards it untouched to
// ConfirmDialog::setLabelText(Icon_Type,QString) @0xd0294, whose
// cmp r1,#4/bhi + tbb dispatch @0xd02a0 proves values 0..4 valid;
// enumerators canonically named in ff_batch11_dialogs.cpp /
// CancelDialog.h / ConfirmDialog.h (0/1/2 there, 3/4 attested
// via ConfirmDialog).
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

// FFmpeg types (finishPlayVideo args @0x178a40; pointer-only
// here, owning TUs include the real FFmpeg headers).
struct AVFormatContext;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;
struct SwsContext;

// Stock Ui_PlayCameraVideo (_ZN18Ui_PlayCameraVideo7setupUiEP7QDialog
// @0x17c7d8, 28B alloc in ctor @0x1798a6): setupUi stores widget
// pointers at +0x00 dataWidget, +0x04 playBtn, +0x08 exportBtn,
// +0x0c back, +0x10 label, +0x14 fileName, +0x18 delectBtn (str
// [r4,#N] @0x17c8a0..0x17cd70, each followed by setObjectName of
// same string), canonical per camera_ui.cpp. Global-scope spelling
// matches the stock mangled Ui class name; Ui::PlayCameraVideo is
// the generated namespace alias only, never the storage type.
struct Ui_PlayCameraVideo {
    QWidget *dataWidget;      // +0x00 "dataWidget"
    QToolButton *playBtn;     // +0x04 "playBtn"
    QToolButton *exportBtn;   // +0x08 "exportBtn"
    QToolButton *back;        // +0x0c "back"
    QWidget *label;           // +0x10 "label" (QWidget*, @0x17cb1e)
    QWidget *fileName;        // +0x14 "fileName" (QWidget*, @0x17cb86)
    QToolButton *delectBtn;   // +0x18 "delectBtn" (stock spelling)
    void setupUi(QDialog *);
};
namespace Ui { typedef ::Ui_PlayCameraVideo PlayCameraVideo; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003df118) & vtable (_ZTV @ 0x003df128)
class PlayCameraVideo : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003def68, super=QDialog)
public:
    // _ZN15PlayCameraVideo16staticMetaObjectE @0x003def68, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL34qt_meta_stringdata_PlayCameraVideo
    // @0x003def78 (173B), data _ZL28qt_meta_data_PlayCameraVideo
    // @0x003df028 (220B: rev6, methodCount 8 = 2 signals +
    // 6 slots below), extradata
    // _ZN15PlayCameraVideo25staticMetaObjectExtraDataE @0x003df230 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN15PlayCameraVideo25staticMetaObjectExtraDataE @0x003df230,
    // 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x0026cc89} (word1 0x26cc89 == @0x26cc88+Thumb; SMO word4
    // @0x3def68+12 points here, verified in firmwareExe .rodata).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32, qobjectdefs.h:478),
    // not void*const[2]; nested spelling matches Serial.h /
    // DelayDialog.h / settings_ui.cpp precedents (decl-only,
    // codegen-neutral: no member of this header is defined here).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN15PlayCameraVideo19instPlayCameraVideoE
    // @0x006a2188, 4B OBJECT GLOBAL sec26 (.bss) = PlayCameraVideo*
    // (.symtab-verified; defined in moc_ui_signals.cpp (the TU owning
    // this class's signal emitters); ff_batch11_mainwindow.cpp:461
    // spells the same PlayCameraVideo* type).
    static PlayCameraVideo *instPlayCameraVideo;
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14):
    // ctor _ZN15PlayCameraVideoC1E7QStringP7QWidget @0x17986c stores
    // arg QString rep ptr at [this,#20] @0x179890 (refcount++ @0x179894)
    // and passes add.w r5,r4,#20 @0x179a16/0x179fd6/0x17a074 (QString
    // copy/dtor), so m_filePath is QString at +0x14 (4B). Next new(28)
    // Ui_PlayCameraVideo alloc stored at [this,#24] @0x1798ac is ui*
    // at +0x18 (setupUi widgets dataWidget/playBtn/exportBtn/back/
    // label/fileName/delectBtn per camera_ui.cpp); sizeof 0x1c.
    // Name m_filePath: ctor arg is the video file path consumed by
    // playVideo/on_exportBtn_clicked via this+0x14; no qt_meta
    // member string exists (private, unexposed), label is evidentiary.
    QString m_filePath;              // +0x14 (ctor @0x179890)
    Ui_PlayCameraVideo *ui;          // +0x18 (ctor @0x1798ac, new 28)
    PlayCameraVideo(QString filePath, QWidget *parent = 0);
    virtual ~PlayCameraVideo();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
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
    void copyProcess(int msec1, int msec2);
    void delayTime(int msec);
    void setEnableBtn(bool enable);
    void oneButtonDialogShow(Icon_Type type, QString text);
    void playVideo();
    void finishPlayVideo(AVFormatContext *fmtCtx, AVCodecContext *codecCtx, AVFrame *frame, AVFrame *frame2, unsigned char *buffer, AVPacket *packet, SwsContext *swsCtx);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_copyFinished()
    //   signal: sig_copyFail()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_back_clicked()
    //   slot:   on_exportBtn_clicked()
    //   slot:   on_delectBtn_clicked()
    //   slot:   on_playBtn_clicked()
    //   slot:   slot_copyFinished()
    //   slot:   slot_copyFail()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026cc28: PlayCameraVideo::metaObject() const
    // slot[ 1] @ 0x0026ccb0: PlayCameraVideo::qt_metacast(char const*)
    // slot[ 2] @ 0x0026ccdc: PlayCameraVideo::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0017885c: PlayCameraVideo::~PlayCameraVideo()
    // slot[ 4] @ 0x00178a24: PlayCameraVideo::~PlayCameraVideo()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI15PlayCameraVideo @0x003df118,
    // then D1 thunk _ZThn8_N15PlayCameraVideoD1Ev @0x00178a1c,
    // D0 thunk _ZThn8_N15PlayCameraVideoD0Ev @0x00178a38,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x001785e8 (4 B) _ZN15PlayCameraVideo15on_back_clickedEv
    //   PlayCameraVideo::on_back_clicked();
    // 0x001785ec (298 B) _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString
    //   PlayCameraVideo::oneButtonDialogShow(Icon_Type, QString);
    // 0x00178718 (4 B) _ZN15PlayCameraVideo12copyFinishedEv
    //   PlayCameraVideo::copyFinished();
    // 0x0017871c (4 B) _ZN15PlayCameraVideo8copyFailEv
    //   PlayCameraVideo::copyFail();
    // 0x00178720 (102 B) _ZN15PlayCameraVideo17slot_copyFinishedEv
    //   PlayCameraVideo::slot_copyFinished();
    // 0x00178788 (102 B) _ZN15PlayCameraVideo13slot_copyFailEv
    //   PlayCameraVideo::slot_copyFail();
    // 0x001787f0 (2 B) _ZN15PlayCameraVideo11copyProcessEii
    //   PlayCameraVideo::copyProcess(int, int);
    // 0x001787f4 (54 B) _ZN15PlayCameraVideo9delayTimeEi
    //   PlayCameraVideo::delayTime(int);
    // 0x0017882c (48 B) _ZN15PlayCameraVideo12setEnableBtnEb
    //   PlayCameraVideo::setEnableBtn(bool);
    // 0x0017885c (448 B) _ZN15PlayCameraVideoD2Ev
    //   PlayCameraVideo::~PlayCameraVideo();
    // 0x0017885c (448 B) _ZN15PlayCameraVideoD1Ev
    //   PlayCameraVideo::~PlayCameraVideo();
    // 0x00178a1c (8 B) _ZThn8_N15PlayCameraVideoD1Ev
    //   non-virtual thunk to PlayCameraVideo::~PlayCameraVideo();
    // 0x00178a24 (18 B) _ZN15PlayCameraVideoD0Ev
    //   PlayCameraVideo::~PlayCameraVideo();
    // 0x00178a38 (8 B) _ZThn8_N15PlayCameraVideoD0Ev
    //   non-virtual thunk to PlayCameraVideo::~PlayCameraVideo();
    // 0x00178a40 (1480 B) _ZN15PlayCameraVideo15finishPlayVideoEP15AVFormatContextP14AVCodecContextP7AVFrameS5_PhP8AVPacketP10SwsContext
    //   PlayCameraVideo::finishPlayVideo(AVFormatContext*, AVCodecContext*, AVFrame*, AVFrame*, unsigned char*, AVPacket*, SwsContext*);
    // 0x0017986c (2072 B) _ZN15PlayCameraVideoC2E7QStringP7QWidget
    //   PlayCameraVideo::PlayCameraVideo(QString, QWidget*);
    // 0x0017986c (2072 B) _ZN15PlayCameraVideoC1E7QStringP7QWidget
    //   PlayCameraVideo::PlayCameraVideo(QString, QWidget*);
    // 0x0017a084 (1592 B) _ZN15PlayCameraVideo20on_delectBtn_clickedEv
    //   PlayCameraVideo::on_delectBtn_clicked();
    // 0x0017a6bc (1492 B) _ZN15PlayCameraVideo20on_exportBtn_clickedEv
    //   PlayCameraVideo::on_exportBtn_clicked();
    // 0x0017ac90 (6490 B) _ZN15PlayCameraVideo9playVideoEv
    //   PlayCameraVideo::playVideo();
    // 0x0017c5ec (492 B) _ZN15PlayCameraVideo18on_playBtn_clickedEv
    //   PlayCameraVideo::on_playBtn_clicked();
    // 0x0026cc28 (20 B) _ZNK15PlayCameraVideo10metaObjectEv
    //   PlayCameraVideo::metaObject() const;
    // 0x0026cc3c (74 B) _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   PlayCameraVideo::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0026cc88 (8 B) _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PlayCameraVideo::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026cc90 (16 B) _ZN15PlayCameraVideo16sig_copyFinishedEv
    //   PlayCameraVideo::sig_copyFinished();
    // 0x0026cca0 (16 B) _ZN15PlayCameraVideo12sig_copyFailEv
    //   PlayCameraVideo::sig_copyFail();
    // 0x0026ccb0 (44 B) _ZN15PlayCameraVideo11qt_metacastEPKc
    //   PlayCameraVideo::qt_metacast(char const*);
    // 0x0026ccdc (38 B) _ZN15PlayCameraVideo11qt_metacallEN11QMetaObject4CallEiPPv
    //   PlayCameraVideo::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char pcv_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char pcv_assert_filepath[( __builtin_offsetof(PlayCameraVideo, m_filePath) == 0x14) ? 1 : -1];
typedef char pcv_assert_ui[( __builtin_offsetof(PlayCameraVideo, ui) == 0x18) ? 1 : -1];
typedef char pcv_assert_size[(sizeof(PlayCameraVideo) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_PLAYCAMERAVIDEO_H
