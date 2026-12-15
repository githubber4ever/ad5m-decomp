#ifndef REBREW_SCAFFOLD_FILAMENT_H
#define REBREW_SCAFFOLD_FILAMENT_H

#include <stddef.h>
#include <stdint.h>
#include <QtGui/QDialog>
#include <QtGui/QGridLayout>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Ui_Filament::setupUi @0x8c3bc (1644B) stores widget/
// extruderWidget/gridLayoutWidget/gridLayout/widget_2/clear/
// load/unload at +0x00..+0x1c (str [r4,#off] before setObjectName).
// Ctors: QWidget PLT 0x313e8 (widget/extruderWidget/gridLayoutWidget/
// widget_2), QGridLayout PLT 0x31820 (gridLayout), QToolButton PLT
// 0x2efc8 (clear/load/unload, cf. ff_batch7_ui.cpp). All 4B pointers.
namespace Ui {
struct Filament {
    QWidget *widget;           // +0x00 "widget"
    QWidget *extruderWidget;   // +0x04 "extruderWidget"
    QWidget *gridLayoutWidget; // +0x08 "gridLayoutWidget"
    QGridLayout *gridLayout;   // +0x0c "gridLayout"
    QWidget *widget_2;         // +0x10 "widget_2"
    QToolButton *clear;        // +0x14 "clear"
    QToolButton *load;         // +0x18 "load"
    QToolButton *unload;       // +0x1c "unload"
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d60f8) & vtable (_ZTV @ 0x003d6108)
class Filament : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d6020, super=QDialog)
public:
    // Declarations mirror the evidenced Qt4 meta methods below
    // (qt_meta_data_Filament @0x3d6074 120B, methods=3, all flags=8
    // slots) and vtable slots 0-4 (_ZTV8Filament @0x3d6108 264B:
    // D1==D2 alias @0x8b494 (416B), D0 @0x8b63c (18B)).
    static const QMetaObject staticMetaObject; // _ZN8Filament16staticMetaObjectE @0x3d6020 16B .rodata
    // _ZN8Filament25staticMetaObjectExtraDataE @0x3d6210, 8B OBJECT
    // GLOBAL sec15 (.rodata) = {0, qt_static_metacall} (SMO word3).
    // Real Qt 4.8.6 type is QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32), not void*const[2]; decl-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN8Filament12instFilamentE @0x6a1920, 4B OBJECT
    // GLOBAL sec26 (.bss) = Filament* (zero-init; canonical
    // main_window.cpp). ExtraData
    // _ZN8Filament25staticMetaObjectExtraDataE @0x3d6210 8B
    // .rodata; stringdata _ZL27qt_meta_stringdata_Filament
    // @0x3d6030 68B .rodata.
    static Filament *instFilament;
    // Layout (canonical ff_batch10_ui_core.cpp/flashforge_ui.cpp):
    // Ui::Filament* ui +0x14 (Ui_Filament::setupUi @0x8c3bc takes
    // QDialog*), bool m_operationFilament +0x18 (setOperationFilament
    // strb [this,#0x18] @0x8b490), sizeof 0x1c: bool at +0x18 rounds
    // to 4B alignment, so +0x19..+0x1b are trailing alignment pad
    // (no store/load evidenced in ctor @0x8bd90 after str [r4,#0x14]
    // @0x8bdb4 or dtor @0x8b494; never invent a name for pad).
    Ui::Filament *ui;          // +0x14
    bool m_operationFilament;  // +0x18
    uint8_t pad_19[0x1c - 0x19]; // +0x19..+0x1b alignment pad to sizeof 0x1c
    Filament(QWidget *parent = 0);
    void setOperationFilament(bool op);
    void initUnloadWidget();
    void initLoadWidget();
    void initClearWidget();
    void on_load_clicked();
    void on_unload_clicked();
    void on_clear_clicked();
    ~Filament();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_load_clicked()
    //   slot:   on_unload_clicked()
    //   slot:   on_clear_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268180: Filament::metaObject() const
    // slot[ 1] @ 0x002681b4: Filament::qt_metacast(char const*)
    // slot[ 2] @ 0x002681e0: Filament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0008b494: Filament::~Filament()
    // slot[ 4] @ 0x0008b63c: Filament::~Filament()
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
    // 0x0008b490 (4 B) _ZN8Filament20setOperationFilamentEb
    //   Filament::setOperationFilament(bool);
    // 0x0008b494 (416 B) _ZN8FilamentD2Ev
    //   Filament::~Filament();
    // 0x0008b494 (416 B) _ZN8FilamentD1Ev
    //   Filament::~Filament();
    // 0x0008b634 (8 B) _ZThn8_N8FilamentD1Ev
    //   non-virtual thunk to Filament::~Filament();
    // 0x0008b63c (18 B) _ZN8FilamentD0Ev
    //   Filament::~Filament();
    // 0x0008b650 (8 B) _ZThn8_N8FilamentD0Ev
    //   non-virtual thunk to Filament::~Filament();
    // 0x0008b658 (918 B) _ZN8Filament16initUnloadWidgetEv
    //   Filament::initUnloadWidget();
    // 0x0008b9f0 (4 B) _ZN8Filament17on_unload_clickedEv
    //   Filament::on_unload_clicked();
    // 0x0008b9f4 (918 B) _ZN8Filament14initLoadWidgetEv
    //   Filament::initLoadWidget();
    // 0x0008bd8c (4 B) _ZN8Filament15on_load_clickedEv
    //   Filament::on_load_clicked();
    // 0x0008bd90 (512 B) _ZN8FilamentC2EP7QWidget
    //   Filament::Filament(QWidget*);
    // 0x0008bd90 (512 B) _ZN8FilamentC1EP7QWidget
    //   Filament::Filament(QWidget*);
    // 0x0008bf90 (1062 B) _ZN8Filament15initClearWidgetEv
    //   Filament::initClearWidget();
    // 0x0008c3b8 (4 B) _ZN8Filament16on_clear_clickedEv
    //   Filament::on_clear_clicked();
    // 0x00268180 (20 B) _ZNK8Filament10metaObjectEv
    //   Filament::metaObject() const;
    // 0x00268194 (24 B) _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   Filament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x002681ac (8 B) _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Filament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002681b4 (44 B) _ZN8Filament11qt_metacastEPKc
    //   Filament::qt_metacast(char const*);
    // 0x002681e0 (38 B) _ZN8Filament11qt_metacallEN11QMetaObject4CallEiPPv
    //   Filament::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset/sizeof pins (ctor str [r4,#0x14] @0x8bdb4; bool +0x18).
typedef char rebrew_assert_Filament_ui_offset[(offsetof(Filament, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_Filament_m_operation_offset[(offsetof(Filament, m_operationFilament) == 0x18) ? 1 : -1];
typedef char rebrew_assert_Filament_sizeof[(sizeof(Filament) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_Ui_Filament_sizeof[(sizeof(Ui::Filament) == 0x20) ? 1 : -1];

#endif // REBREW_SCAFFOLD_FILAMENT_H
