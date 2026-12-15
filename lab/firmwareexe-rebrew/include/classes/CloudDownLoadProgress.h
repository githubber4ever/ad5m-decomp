#ifndef REBREW_SCAFFOLD_CLOUDDOWNLOADPROGRESS_H
#define REBREW_SCAFFOLD_CLOUDDOWNLOADPROGRESS_H

#include <stdint.h>

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QWidget>

class QCloseEvent;

// Canonical ::Ui_CloudDownLoadProgress (.symtab
// _ZN24Ui_CloudDownLoadProgress7setupUiEP7QDialog @0x12e5fc:
// widget QWidget ctor PLT str [ui], progressBar QProgressBar
// @ui+0x04, label @ui+0x08, title @ui+0x0c, progressNum
// @ui+0x10; cf. ff_batch11_dialogs.cpp local Ui:: view,
// identical offsets/names). 0x14B (setupUi movs #0x14).
class Ui_CloudDownLoadProgress {
public:
    QWidget *widget;          // +0x00 "widget"
    QProgressBar *progressBar; // +0x04 "progressBar"
    QLabel *label;            // +0x08 "label"
    QLabel *title;            // +0x0c "title"
    QLabel *progressNum;      // +0x10 "progressNum"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dcb88) & vtable (_ZTV @ 0x003dcb98)
class CloudDownLoadProgress : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dcac0, super=QDialog)
public:
    // .symtab: instCloudDownLoadProgress @0x6a20e4 4B .bss sec26; staticMetaObject @0x3dcac0 16B .rodata sec15; qt_meta_stringdata @0x3dcad0 60B, qt_meta_data @0x3dcb0c 100B.
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    static const QMetaObject staticMetaObject;
    // _ZN21CloudDownLoadProgress25staticMetaObjectExtraDataE @0x3dcca0 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x26b84d} (SMO word3 @0x3dcac0+12; canonical ProgressDialog/Serial spelling, lone void* typed it 4B).
    static const void *const staticMetaObjectExtraData[2];
    // QDialog head ends +0x14: ui str [this+0x14] in ctor
    // @0x12e360 (new #0x14 @0x12e358); +0x18/+0x1c are
    // QString members (ctor stores QString::shared_null @0x6a1598
    // + refcount++ at [this+0x18] @0x12e366 and [this+0x1c]
    // @0x12e37a; ctor cleanup destroys +0x1c then +0x18
    // @0x12e5bc..0x12e5c8). Ctor args (title,label) go straight
    // to ui->title/ui->label (@0x12e4ee..0x12e4fe), never to
    // +0x18/+0x1c, so no evidenced name: keep positional.
    // m_max ldr [this+0x20] in setValue @0x12ded0, init #0x64
    // [this+0x20] @0x12e4e8, setMax @0x12df98 stores it.
    // +0x18/+0x1c stay positional field_0xNN: both are
    // address-taken only by QString refcount/dtor paths (ctor
    // cleanup order +0x1c then +0x18 @0x12e5bc..0x12e5c8); no
    // other load/store, getter, slot, or .symtab name evidences
    // a semantic name for either (ctor args title/label go to
    // ui->title/ui->label, never here). Inventing m_title/
    // m_label would repeat the failure the sibling evidence
    // rule exists to prevent; see WaitMovieDialog field_0x20..
    // 0x25 twins (ctor strb-0 only, likewise unnamed).
    Ui_CloudDownLoadProgress *ui; // +0x14
    QString field_0x18;           // +0x18 (shared_null store @0x12e366)
    QString field_0x1c;           // +0x1c (shared_null store @0x12e37a)
    int m_max;                     // +0x20 (setValue ldr [r0,#0x20])
    CloudDownLoadProgress(QString title, QString label, QWidget *parent = 0);
    ~CloudDownLoadProgress();
    // virtual: _ZTV slot[32] @0x12dea4 is this override of
    // QDialog::closeEvent (classes-rtti.json vtable_slots[32]);
    // sibling TU ff_batch11_dialogs.cpp already spells it virtual.
    // Declaration-only here (body in ff_batch7_ui2.cpp), so no
    // codegen in includers changes.
    virtual void closeEvent(QCloseEvent *);
    void setLabelText(QString text);
    void setTitle(QString title);
    void setValue(int value);
    void setMax(int max);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   setMax(int)
    //   slot:   setValue(int)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b838: CloudDownLoadProgress::metaObject() const
    // slot[ 1] @ 0x0026b868: CloudDownLoadProgress::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b894: CloudDownLoadProgress::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0012e130: CloudDownLoadProgress::~CloudDownLoadProgress()
    // slot[ 4] @ 0x0012e314: CloudDownLoadProgress::~CloudDownLoadProgress()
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
    // slot[32] @ 0x0012dea4: CloudDownLoadProgress::closeEvent(QCloseEvent*)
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
    // 264B _ZTV @0x3dcb98 = 2 header words + 57 primary slots + 7-word
    // secondary (QWidget subobject, offset -8) group; slots[57+] below
    // verified against raw .rodata words (classes-rtti.json lists
    // primary slots only). Thunk targets already in Discovered below.
    // sec hdr    @ 0x003dcc84: -8 (0xfffffff8), ZTI @0x003dcb88
    // sec slot[0] @ 0x0012e30c: non-virtual thunk to CloudDownLoadProgress::~CloudDownLoadProgress() (D1, _ZThn8_N21CloudDownLoadProgressD1Ev)
    // sec slot[1] @ 0x0012e328: non-virtual thunk to CloudDownLoadProgress::~CloudDownLoadProgress() (D0, _ZThn8_N21CloudDownLoadProgressD0Ev)
    // sec slot[2] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // sec slot[3] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // sec slot[4] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x0012dea4 (22 B) _ZN21CloudDownLoadProgress10closeEventEP11QCloseEvent
    //   CloudDownLoadProgress::closeEvent(QCloseEvent*);
    // 0x0012debc (8 B) _ZN21CloudDownLoadProgress12setLabelTextE7QString
    //   CloudDownLoadProgress::setLabelText(QString);
    // 0x0012dec4 (8 B) _ZN21CloudDownLoadProgress8setTitleE7QString
    //   CloudDownLoadProgress::setTitle(QString);
    // 0x0012decc (202 B) _ZN21CloudDownLoadProgress8setValueEi
    //   CloudDownLoadProgress::setValue(int);
    // 0x0012df98 (408 B) _ZN21CloudDownLoadProgress6setMaxEi
    //   CloudDownLoadProgress::setMax(int);
    // 0x0012e130 (476 B) _ZN21CloudDownLoadProgressD2Ev
    //   CloudDownLoadProgress::~CloudDownLoadProgress();
    // 0x0012e130 (476 B) _ZN21CloudDownLoadProgressD1Ev
    //   CloudDownLoadProgress::~CloudDownLoadProgress();
    // 0x0012e30c (8 B) _ZThn8_N21CloudDownLoadProgressD1Ev
    //   non-virtual thunk to CloudDownLoadProgress::~CloudDownLoadProgress();
    // 0x0012e314 (18 B) _ZN21CloudDownLoadProgressD0Ev
    //   CloudDownLoadProgress::~CloudDownLoadProgress();
    // 0x0012e328 (8 B) _ZThn8_N21CloudDownLoadProgressD0Ev
    //   non-virtual thunk to CloudDownLoadProgress::~CloudDownLoadProgress();
    // 0x0012e330 (716 B) _ZN21CloudDownLoadProgressC1E7QStringS0_P7QWidget
    //   CloudDownLoadProgress::CloudDownLoadProgress(QString, QString, QWidget*);
    // 0x0012e330 (716 B) _ZN21CloudDownLoadProgressC2E7QStringS0_P7QWidget
    //   CloudDownLoadProgress::CloudDownLoadProgress(QString, QString, QWidget*);
    // 0x0026b838 (20 B) _ZNK21CloudDownLoadProgress10metaObjectEv
    //   CloudDownLoadProgress::metaObject() const;
    // 0x0026b84c (28 B) _ZN21CloudDownLoadProgress18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CloudDownLoadProgress::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b868 (44 B) _ZN21CloudDownLoadProgress11qt_metacastEPKc
    //   CloudDownLoadProgress::qt_metacast(char const*);
    // 0x0026b894 (46 B) _ZN21CloudDownLoadProgress11qt_metacallEN11QMetaObject4CallEiPPv
    //   CloudDownLoadProgress::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt 4.8.6 bases; fail compile on drift).
typedef char clouddownloadprogress_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char clouddownloadprogress_assert_ui[( __builtin_offsetof(CloudDownLoadProgress, ui) == 0x14) ? 1 : -1];
typedef char clouddownloadprogress_assert_field_0x18[( __builtin_offsetof(CloudDownLoadProgress, field_0x18) == 0x18) ? 1 : -1];
typedef char clouddownloadprogress_assert_field_0x1c[( __builtin_offsetof(CloudDownLoadProgress, field_0x1c) == 0x1c) ? 1 : -1];
typedef char clouddownloadprogress_assert_m_max[( __builtin_offsetof(CloudDownLoadProgress, m_max) == 0x20) ? 1 : -1];
typedef char clouddownloadprogress_assert_size[(sizeof(CloudDownLoadProgress) == 0x24) ? 1 : -1];
typedef char clouddownloadprogress_assert_ui_size[(sizeof(Ui_CloudDownLoadProgress) == 0x14) ? 1 : -1];
typedef char clouddownloadprogress_assert_ui_progressbar[( __builtin_offsetof(Ui_CloudDownLoadProgress, progressBar) == 0x04) ? 1 : -1];
typedef char clouddownloadprogress_assert_ui_progressnum[( __builtin_offsetof(Ui_CloudDownLoadProgress, progressNum) == 0x10) ? 1 : -1];

#endif // REBREW_SCAFFOLD_CLOUDDOWNLOADPROGRESS_H
