#ifndef REBREW_SCAFFOLD_SELECTFILAMENT_H
#define REBREW_SCAFFOLD_SELECTFILAMENT_H

#include <QtGui/QDialog>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Canonical Filament_Type (ff_batch7_extra.cpp/language_filament_ui.cpp:
// on_btn*_clicked stores to [this+0x1c], e.g. PLA @0x1195ec).
enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};

// Ui_SelectFilament::setupUi @0x119af8 stores "onePagewidget"@+0
// (QWidget PLT 0x313e8, name @0x3a6278) then QToolButton PLT 0x2efc8
// (_ZN11QToolButtonC1EP7QWidget) slots "btnPLA"@+4 (@0x3b04e0),
// "btnABS"@+8, "btnPETG"@+12, "btnTPU"@+16, "btnPETG_CF"@+20,
// "btnPLA_CF"@+24, "defineType"@+28, "btnPC"@+32, "btnPA"@+36
// (consecutive .rodata names @0x3b0628..), "toolButton"@+40
// (QToolButton ctor @0x11a202, str [r4,#40] @0x11a210, name
// @0x3b0674). 11 slots == 44B ctor alloc (movs r0,#44 @0x1198c2).
struct UiSelectFilament {
    QWidget *onePagewidget; // +0x00 "onePagewidget"
    QToolButton *btnPLA;    // +0x04 "btnPLA"
    QToolButton *btnABS;    // +0x08 "btnABS"
    QToolButton *btnPETG;   // +0x0c "btnPETG"
    QToolButton *btnTPU;    // +0x10 "btnTPU"
    QToolButton *btnPETG_CF;// +0x14 "btnPETG_CF"
    QToolButton *btnPLA_CF; // +0x18 "btnPLA_CF"
    QToolButton *defineType;// +0x1c "defineType"
    QToolButton *btnPC;     // +0x20 "btnPC"
    QToolButton *btnPA;     // +0x24 "btnPA"
    QToolButton *toolButton;// +0x28 "toolButton" (on_toolButton_clicked slot)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003db618) & vtable (_ZTV @ 0x003db628)
class SelectFilament : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003db3a0, super=QDialog)
public:
    // _ZN14SelectFilament16staticMetaObjectE @0x003db3a0, 16B
    // .rodata (super _ZN7QDialog16staticMetaObjectE); declared-only.
    static const QMetaObject staticMetaObject;
    // _ZN14SelectFilament18instSelectFilamentE @0x6a2068, 4B OBJECT
    // GLOBAL .bss (canonical ff_batch7_extra.cpp).
    static SelectFilament *instSelectFilament;
    // Canonical layout (language_filament_ui.cpp/ff_batch7_extra.cpp):
    // ctor @0x1198ac new(44) Ui* str [r4,#20] @0x1198d0, setupUi arg
    // [r4,#20] @0x1199c6; m_temp str [this,#24], m_type [this,#28]
    // (getTempValue @0x1196b0 stores both). sizeof 0x20 (alloc
    // `movs r0,#32` in LoadFilament path). Real Qt QDialog ends +0x14.
    UiSelectFilament *ui; // +0x14
    int m_temp;           // +0x18
    Filament_Type m_type; // +0x1c
    SelectFilament(QWidget *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~SelectFilament();
    void confirmType(Filament_Type type, int temp);
    void chooseFilamentFinished(Filament_Type t);
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnTPU_clicked();
    void on_btnPC_clicked();
    void on_btnPA_clicked();
    void on_defineType_clicked();
    void getTempValue(int temp);
    void on_toolButton_clicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: confirmType(Filament_Type,int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_btnPLA_clicked()
    //   slot:   on_btnPLA_CF_clicked()
    //   slot:   on_btnABS_clicked()
    //   slot:   on_btnPETG_clicked()
    //   slot:   on_btnPETG_CF_clicked()
    //   slot:   on_btnTPU_clicked()
    //   slot:   on_defineType_clicked()
    //   slot:   getTempValue(int)
    //   slot:   on_toolButton_clicked()
    //   slot:   on_btnPC_clicked()
    //   slot:   on_btnPA_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b260: SelectFilament::metaObject() const
    // slot[ 1] @ 0x0026b300: SelectFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b32c: SelectFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001196e8: SelectFilament::~SelectFilament()
    // slot[ 4] @ 0x00119890: SelectFilament::~SelectFilament()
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
    // slot[58] @ 0x003db618: _ZTI14SelectFilament
    // slot[59] @ 0x00119888: non-virtual thunk to SelectFilament::~SelectFilament() [D1]
    // slot[60] @ 0x001198a4: non-virtual thunk to SelectFilament::~SelectFilament() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001195d8 (20 B) _ZN14SelectFilament22chooseFilamentFinishedE13Filament_Type
    //   SelectFilament::chooseFilamentFinished(Filament_Type);
    // 0x001195ec (12 B) _ZN14SelectFilament17on_btnPLA_clickedEv
    //   SelectFilament::on_btnPLA_clicked();
    // 0x001195f8 (12 B) _ZN14SelectFilament20on_btnPLA_CF_clickedEv
    //   SelectFilament::on_btnPLA_CF_clicked();
    // 0x00119604 (12 B) _ZN14SelectFilament17on_btnABS_clickedEv
    //   SelectFilament::on_btnABS_clicked();
    // 0x00119610 (12 B) _ZN14SelectFilament18on_btnPETG_clickedEv
    //   SelectFilament::on_btnPETG_clicked();
    // 0x0011961c (12 B) _ZN14SelectFilament21on_btnPETG_CF_clickedEv
    //   SelectFilament::on_btnPETG_CF_clicked();
    // 0x00119628 (12 B) _ZN14SelectFilament17on_btnTPU_clickedEv
    //   SelectFilament::on_btnTPU_clicked();
    // 0x00119634 (14 B) _ZN14SelectFilament16on_btnPC_clickedEv
    //   SelectFilament::on_btnPC_clicked();
    // 0x00119644 (14 B) _ZN14SelectFilament16on_btnPA_clickedEv
    //   SelectFilament::on_btnPA_clicked();
    // 0x00119654 (90 B) _ZN14SelectFilament21on_defineType_clickedEv
    //   SelectFilament::on_defineType_clicked();
    // 0x001196b0 (52 B) _ZN14SelectFilament12getTempValueEi
    //   SelectFilament::getTempValue(int);
    // 0x001196e4 (4 B) _ZN14SelectFilament21on_toolButton_clickedEv
    //   SelectFilament::on_toolButton_clicked();
    // 0x001196e8 (416 B) _ZN14SelectFilamentD1Ev
    //   SelectFilament::~SelectFilament();
    // 0x001196e8 (416 B) _ZN14SelectFilamentD2Ev
    //   SelectFilament::~SelectFilament();
    // 0x00119888 (8 B) _ZThn8_N14SelectFilamentD1Ev
    //   non-virtual thunk to SelectFilament::~SelectFilament();
    // 0x00119890 (18 B) _ZN14SelectFilamentD0Ev
    //   SelectFilament::~SelectFilament();
    // 0x001198a4 (8 B) _ZThn8_N14SelectFilamentD0Ev
    //   non-virtual thunk to SelectFilament::~SelectFilament();
    // 0x001198ac (588 B) _ZN14SelectFilamentC1EP7QWidget
    //   SelectFilament::SelectFilament(QWidget*);
    // 0x001198ac (588 B) _ZN14SelectFilamentC2EP7QWidget
    //   SelectFilament::SelectFilament(QWidget*);
    // 0x0026b260 (20 B) _ZNK14SelectFilament10metaObjectEv
    //   SelectFilament::metaObject() const;
    // 0x0026b274 (40 B) _ZN14SelectFilament11confirmTypeE13Filament_Typei
    //   SelectFilament::confirmType(Filament_Type, int);
    // 0x0026b29c (82 B) _ZN14SelectFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   SelectFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026b2f0 (16 B) _ZN14SelectFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   SelectFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b300 (44 B) _ZN14SelectFilament11qt_metacastEPKc
    //   SelectFilament::qt_metacast(char const*);
    // 0x0026b32c (42 B) _ZN14SelectFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   SelectFilament::qt_metacall(QMetaObject::Call, int, void**);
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
typedef char rebrew_assert_selectfilament_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_selectfilament_ui[( __builtin_offsetof(SelectFilament, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_selectfilament_temp[( __builtin_offsetof(SelectFilament, m_temp) == 0x18) ? 1 : -1];
typedef char rebrew_assert_selectfilament_type[( __builtin_offsetof(SelectFilament, m_type) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_selectfilament_size[(sizeof(SelectFilament) == 0x20) ? 1 : -1];
typedef char rebrew_assert_selectfilament_ui_size[(sizeof(UiSelectFilament) == 0x2c) ? 1 : -1];
typedef char rebrew_assert_selectfilament_ui_toolbutton[( __builtin_offsetof(UiSelectFilament, toolButton) == 0x28) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_SELECTFILAMENT_H
