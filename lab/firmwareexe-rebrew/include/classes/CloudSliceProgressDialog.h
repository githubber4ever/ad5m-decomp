#ifndef REBREW_SCAFFOLD_CLOUDSLICEPROGRESSDIALOG_H
#define REBREW_SCAFFOLD_CLOUDSLICEPROGRESSDIALOG_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>

class QCloseEvent;
namespace Ui { class CloudSliceProgressDialog; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7ed0) & vtable (_ZTV @ 0x003e7ee0)
class CloudSliceProgressDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7df8, super=QDialog)
public:
    // _ZN24CloudSliceProgressDialog16staticMetaObjectE @0x003e7df8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL43qt_meta_stringdata_CloudSliceProgressDialog
    // @0x003e7e08 (69B), data _ZL37qt_meta_data_CloudSliceProgressDialog
    // @0x003e7e50 (100B: rev6, methodCount 2 = 1 signal + 1 slot), extradata
    // _ZN24CloudSliceProgressDialog25staticMetaObjectExtraDataE @0x003e7fe8 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN24CloudSliceProgressDialog25staticMetaObjectExtraDataE
    // @0x003e7fe8, 8B OBJECT GLOBAL HIDDEN .rodata = {0,
    // qt_static_metacall @0x002721e1} (nm --print-size; Qt 4.8.6 moc
    // extra-data block, paired with SMO @0x003e7df8 16B). Real
    // type per Qt 4.8.6 qobjectdefs.h is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32; cf.
    // ff_batch9_moc03.cpp precedent) -- the former
    // `void *const[2]` spelling misstated the type. Decl-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN24CloudSliceProgressDialog28instCloudSliceProgressDialogE
    // @0x006a25bc, 4B OBJECT GLOBAL sec26 (.bss) = CloudSliceProgressDialog*
    // (.symtab-verified; zero-init, decl-only in this header).
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    // Verified layout (canonical ff_batch11_dialogs.cpp
    // CloudSliceProgressDialog): QDialog ends +0x14; ui@+0x14,
    // m_closed bool@+0x18 (closeEvent @0x264f28 sets it); sizeof 0x1c.
    Ui::CloudSliceProgressDialog *ui; // +0x14
    bool m_closed;                    // +0x18
    // Ctor/dtor/metaObject/qt_metacast/qt_metacall in .symtab
    // (_ZN24CloudSliceProgressDialogC1EP7QWidget @0x264c28,
    // D1Ev/D0Ev @0x264a5c/0x264c0c, metaObject @0x2721cc,
    // qt_metacast @0x272210, qt_metacall @0x27223c); decl-only
    // here (bodies in canonical TUs), declared so this header is
    // a usable canonical declaration, not a data-only fragment.
    CloudSliceProgressDialog(QWidget *parent = 0);
    virtual ~CloudSliceProgressDialog();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x002721e0 (30B)
    virtual void closeEvent(QCloseEvent *e); // stock _ZTV slot32 override
    void sig_cancelSlice();
    void setProgressValue(int value);
    void on_btn_cancel_clicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_cancelSlice()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_btn_cancel_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002721cc: CloudSliceProgressDialog::metaObject() const
    // slot[ 1] @ 0x00272210: CloudSliceProgressDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0027223c: CloudSliceProgressDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00264a5c: CloudSliceProgressDialog::~CloudSliceProgressDialog()
    // slot[ 4] @ 0x00264c0c: CloudSliceProgressDialog::~CloudSliceProgressDialog()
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
    // slot[32] @ 0x00264f28: CloudSliceProgressDialog::closeEvent(QCloseEvent*)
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
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e7ed0: _ZTI24CloudSliceProgressDialog
    // slot[59] @ 0x00264c04: non-virtual thunk to CloudSliceProgressDialog::~CloudSliceProgressDialog() [D1]
    // slot[60] @ 0x00264c20: non-virtual thunk to CloudSliceProgressDialog::~CloudSliceProgressDialog() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x002648a8 (164 B) _ZN24CloudSliceProgressDialog16setProgressValueEi
    //   CloudSliceProgressDialog::setProgressValue(int);
    // 0x0026494c (272 B) _ZN24CloudSliceProgressDialog21on_btn_cancel_clickedEv
    //   CloudSliceProgressDialog::on_btn_cancel_clicked();
    // 0x00264a5c (424 B) _ZN24CloudSliceProgressDialogD1Ev
    //   CloudSliceProgressDialog::~CloudSliceProgressDialog();
    // 0x00264a5c (424 B) _ZN24CloudSliceProgressDialogD2Ev
    //   CloudSliceProgressDialog::~CloudSliceProgressDialog();
    // 0x00264c04 (8 B) _ZThn8_N24CloudSliceProgressDialogD1Ev
    //   non-virtual thunk to CloudSliceProgressDialog::~CloudSliceProgressDialog();
    // 0x00264c0c (18 B) _ZN24CloudSliceProgressDialogD0Ev
    //   CloudSliceProgressDialog::~CloudSliceProgressDialog();
    // 0x00264c20 (8 B) _ZThn8_N24CloudSliceProgressDialogD0Ev
    //   non-virtual thunk to CloudSliceProgressDialog::~CloudSliceProgressDialog();
    // 0x00264c28 (768 B) _ZN24CloudSliceProgressDialogC2EP7QWidget
    //   CloudSliceProgressDialog::CloudSliceProgressDialog(QWidget*);
    // 0x00264c28 (768 B) _ZN24CloudSliceProgressDialogC1EP7QWidget
    //   CloudSliceProgressDialog::CloudSliceProgressDialog(QWidget*);
    // 0x00264f28 (32 B) _ZN24CloudSliceProgressDialog10closeEventEP11QCloseEvent
    //   CloudSliceProgressDialog::closeEvent(QCloseEvent*);
    // 0x002721cc (20 B) _ZNK24CloudSliceProgressDialog10metaObjectEv
    //   CloudSliceProgressDialog::metaObject() const;
    // 0x002721e0 (30 B) _ZN24CloudSliceProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CloudSliceProgressDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00272200 (16 B) _ZN24CloudSliceProgressDialog15sig_cancelSliceEv
    //   CloudSliceProgressDialog::sig_cancelSlice();
    // 0x00272210 (44 B) _ZN24CloudSliceProgressDialog11qt_metacastEPKc
    //   CloudSliceProgressDialog::qt_metacast(char const*);
    // 0x0027223c (46 B) _ZN24CloudSliceProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CloudSliceProgressDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// ILP32-only pins (LP64 hosts widen pointers; cf. SetFanDialog.h).
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char csprogress_assert_qobject_head[(sizeof(QObject) == 8) ? 1 : -1];
typedef char csprogress_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char csprogress_assert_ui[( __builtin_offsetof(CloudSliceProgressDialog, ui) == 0x14) ? 1 : -1];
typedef char csprogress_assert_closed[( __builtin_offsetof(CloudSliceProgressDialog, m_closed) == 0x18) ? 1 : -1];
typedef char csprogress_assert_size[(sizeof(CloudSliceProgressDialog) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_CLOUDSLICEPROGRESSDIALOG_H
