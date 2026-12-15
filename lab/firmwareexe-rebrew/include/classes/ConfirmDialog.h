#ifndef REBREW_SCAFFOLD_CONFIRMDIALOG_H
#define REBREW_SCAFFOLD_CONFIRMDIALOG_H

#include <QtCore/QString>
#include <QtGui/QWidget>
#include <QtGui/QDialog>

namespace Ui { class ConfirmDialog; }

// Icon_Type enumerators attested in ff_batch11_dialogs.cpp
// (Icon_Type_0/1/2) and ff_batch11_mainwindow.cpp (Icon_Type_3,
// passed to ConfirmDialog ctor/setLabelText for "Unbinding
// failed"); ctor symbol _ZN13ConfirmDialogC1E9Icon_Type...
// @0x000d06ac mangles the unscoped enum name. setLabelText
// @0x000d0294 cmp r1,#4 / bhi default + tbb dispatch proves
// values 0..4 are all valid (4 has its own case @0xd044a
// mirroring case 0); callers pass only 1 and 3, so 4's stock
// name is unattested and kept numeric.
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d864c) & vtable (_ZTV @ 0x003d8658)
class ConfirmDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d8598, super=QDialog)
public:
    // .symtab: instConfirmDialog @0x6a1de0 4B .bss sec26; staticMetaObject @0x3d8598 16B .rodata; qt_meta_stringdata @0x3d85a8 46B, qt_meta_data @0x3d85d8 100B.
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    // _ZN13ConfirmDialog25staticMetaObjectExtraDataE @0x3d8760 8B HIDDEN .rodata (SMO word3;
    // Qt 4.8.6 moc extra-data block, paired with SMO @0x3d8598 16B).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32), not void*const[2];
    // decl-only here (definition in moc TU; cf. Serial.h precedent).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x269949}
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14, sizeof
    // 0x18): ctor @0x000d06ac new Ui alloc str [r4,#20] is ui at
    // +0x14 (ff_batch11_dialogs.cpp/ff_batch11_kb_temp.cpp canonical;
    // ff_batch10_ui_core.cpp pins sizeof==0x18, ui@+0x14). No
    // further member is evidenced; ctor args are consumed by
    // setLabelText, not stored.
    Ui::ConfirmDialog *ui; // +0x14
    ConfirmDialog(Icon_Type type, QString msg, QString okText, QWidget *parent = 0);
    virtual ~ConfirmDialog();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void setLabelText(Icon_Type type, QString msg);
    void on_close_clicked();
    void sigClose();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigClose()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269934: ConfirmDialog::metaObject() const
    // slot[ 1] @ 0x00269978: ConfirmDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x002699a4: ConfirmDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000d04e8: ConfirmDialog::~ConfirmDialog()
    // slot[ 4] @ 0x000d0690: ConfirmDialog::~ConfirmDialog()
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

    // --- Discovered methods (.symtab) ---
    // 0x000d0294 (566 B) _ZN13ConfirmDialog12setLabelTextE9Icon_Type7QString
    //   ConfirmDialog::setLabelText(Icon_Type, QString);
    // 0x000d04cc (28 B) _ZN13ConfirmDialog16on_close_clickedEv
    //   ConfirmDialog::on_close_clicked();
    // 0x000d04e8 (416 B) _ZN13ConfirmDialogD1Ev
    //   ConfirmDialog::~ConfirmDialog();
    // 0x000d04e8 (416 B) _ZN13ConfirmDialogD2Ev
    //   ConfirmDialog::~ConfirmDialog();
    // 0x000d0688 (8 B) _ZThn8_N13ConfirmDialogD1Ev
    //   non-virtual thunk to ConfirmDialog::~ConfirmDialog();
    // 0x000d0690 (18 B) _ZN13ConfirmDialogD0Ev
    //   ConfirmDialog::~ConfirmDialog();
    // 0x000d06a4 (8 B) _ZThn8_N13ConfirmDialogD0Ev
    //   non-virtual thunk to ConfirmDialog::~ConfirmDialog();
    // 0x000d06ac (1320 B) _ZN13ConfirmDialogC1E9Icon_Type7QStringS1_P7QWidget
    //   ConfirmDialog::ConfirmDialog(Icon_Type, QString, QString, QWidget*);
    // 0x000d06ac (1320 B) _ZN13ConfirmDialogC2E9Icon_Type7QStringS1_P7QWidget
    //   ConfirmDialog::ConfirmDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00269934 (20 B) _ZNK13ConfirmDialog10metaObjectEv
    //   ConfirmDialog::metaObject() const;
    // 0x00269948 (30 B) _ZN13ConfirmDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ConfirmDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269968 (16 B) _ZN13ConfirmDialog8sigCloseEv
    //   ConfirmDialog::sigClose();
    // 0x00269978 (44 B) _ZN13ConfirmDialog11qt_metacastEPKc
    //   ConfirmDialog::qt_metacast(char const*);
    // 0x002699a4 (46 B) _ZN13ConfirmDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   ConfirmDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char confirm_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char confirm_assert_ui[( __builtin_offsetof(ConfirmDialog, ui) == 0x14) ? 1 : -1];
typedef char confirm_assert_size[(sizeof(ConfirmDialog) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_CONFIRMDIALOG_H
