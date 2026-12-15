#ifndef REBREW_SCAFFOLD_MAINTENANCEDIALOG_H
#define REBREW_SCAFFOLD_MAINTENANCEDIALOG_H

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

enum Enum_Maintenance_Page { // sole owner: ff_batch7_ui.cpp (on_next_clicked @0x1a7eac stores page; setMaintenanceText @0x1a7d9c consumes it)
    MAINT_PAGE_0 = 0,
    MAINT_PAGE_1 = 1
};

// Ui_MaintenanceDialog::setupUi @0x1a8304 stores "widget"@+0 (QWidget
// ctor PLT 0x313e8), "label"@+4 (QLabel PLT 0x30cd8),
// "previous"/"next"/"close"@+8/+12/+16 (QToolButton PLT 0x2efc8);
// canonical ff_batch7_ui.cpp UiMaintenanceDialog.
struct UiMaintenanceDialog {
    QWidget *widget;       // +0x00 "widget"
    QLabel *label;         // +0x04 "label" ([ui,#4] in setMaintenanceText @0x1a7e04)
    QToolButton *previous; // +0x08 "previous" ([ui,#8])
    QToolButton *next;     // +0x0c "next" ([ui,#12])
    QToolButton *close;    // +0x10 "close"
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e2fc4) & vtable (_ZTV @ 0x003e2fd0)
class MaintenanceDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e2ed8, super=QDialog)
public:
    // _ZN17MaintenanceDialog16staticMetaObjectE @0x003e2ed8, 16B
    // .rodata (super _ZN7QDialog16staticMetaObjectE); declared-only.
    static const QMetaObject staticMetaObject;
    // _ZN17MaintenanceDialog21instMaintenanceDialogE @0x6a22c4, 4B
    // OBJECT GLOBAL .bss (canonical ff_batch7_app.cpp).
    static MaintenanceDialog *instMaintenanceDialog;
    // Canonical layout (ff_batch7_ui.cpp): ctor @0x1a80a4 stores
    // Ui* at +0x14 (str [r5,#20] @0x1a80ce, 20B Ui alloc), QString
    // null-rep at +0x18 (@0x1a80f8, refcounted in ctor/dtor), page
    // enum at +0x1c (str [r0,#28] @0x1a7eae/@0x1a7eba). QDialog base
    // ends +0x14 under real Qt 4.8.6, so no pad precedes ui.
    UiMaintenanceDialog *ui;    // +0x14
    QString maintenanceText;    // +0x18 (4B d-pointer)
    Enum_Maintenance_Page page; // +0x1c
    MaintenanceDialog(QWidget *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~MaintenanceDialog();
    void setMaintenanceText(Enum_Maintenance_Page p);
    void on_next_clicked();
    void on_close_clicked();
    void on_previous_clicked();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_next_clicked()
    //   slot:   on_close_clicked()
    //   slot:   on_previous_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026df38: MaintenanceDialog::metaObject() const
    // slot[ 1] @ 0x0026df6c: MaintenanceDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026df98: MaintenanceDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001a7ec0: MaintenanceDialog::~MaintenanceDialog()
    // slot[ 4] @ 0x001a8088: MaintenanceDialog::~MaintenanceDialog()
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
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e2fc4: _ZTI17MaintenanceDialog
    // slot[59] @ 0x001a8080: non-virtual thunk to MaintenanceDialog::~MaintenanceDialog() [D1]
    // slot[60] @ 0x001a809c: non-virtual thunk to MaintenanceDialog::~MaintenanceDialog() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001a7d9c (270 B) _ZN17MaintenanceDialog18setMaintenanceTextE21Enum_Maintenance_Page
    //   MaintenanceDialog::setMaintenanceText(Enum_Maintenance_Page);
    // 0x001a7eac (8 B) _ZN17MaintenanceDialog15on_next_clickedEv
    //   MaintenanceDialog::on_next_clicked();
    // 0x001a7eb4 (4 B) _ZN17MaintenanceDialog16on_close_clickedEv
    //   MaintenanceDialog::on_close_clicked();
    // 0x001a7eb8 (8 B) _ZN17MaintenanceDialog19on_previous_clickedEv
    //   MaintenanceDialog::on_previous_clicked();
    // 0x001a7ec0 (448 B) _ZN17MaintenanceDialogD2Ev
    //   MaintenanceDialog::~MaintenanceDialog();
    // 0x001a7ec0 (448 B) _ZN17MaintenanceDialogD1Ev
    //   MaintenanceDialog::~MaintenanceDialog();
    // 0x001a8080 (8 B) _ZThn8_N17MaintenanceDialogD1Ev
    //   non-virtual thunk to MaintenanceDialog::~MaintenanceDialog();
    // 0x001a8088 (18 B) _ZN17MaintenanceDialogD0Ev
    //   MaintenanceDialog::~MaintenanceDialog();
    // 0x001a809c (8 B) _ZThn8_N17MaintenanceDialogD0Ev
    //   non-virtual thunk to MaintenanceDialog::~MaintenanceDialog();
    // 0x001a80a4 (608 B) _ZN17MaintenanceDialogC1EP7QWidget
    //   MaintenanceDialog::MaintenanceDialog(QWidget*);
    // 0x001a80a4 (608 B) _ZN17MaintenanceDialogC2EP7QWidget
    //   MaintenanceDialog::MaintenanceDialog(QWidget*);
    // 0x0026df38 (20 B) _ZNK17MaintenanceDialog10metaObjectEv
    //   MaintenanceDialog::metaObject() const;
    // 0x0026df4c (24 B) _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   MaintenanceDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026df64 (8 B) _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MaintenanceDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026df6c (44 B) _ZN17MaintenanceDialog11qt_metacastEPKc
    //   MaintenanceDialog::qt_metacast(char const*);
    // 0x0026df98 (38 B) _ZN17MaintenanceDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   MaintenanceDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char rebrew_assert_maintenancedialog_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_ui[( __builtin_offsetof(MaintenanceDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_text[( __builtin_offsetof(MaintenanceDialog, maintenanceText) == 0x18) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_page[( __builtin_offsetof(MaintenanceDialog, page) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_size[(sizeof(MaintenanceDialog) == 0x20) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_ui_size[(sizeof(UiMaintenanceDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_maintenancedialog_ui_close[( __builtin_offsetof(UiMaintenanceDialog, close) == 0x10) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_MAINTENANCEDIALOG_H
