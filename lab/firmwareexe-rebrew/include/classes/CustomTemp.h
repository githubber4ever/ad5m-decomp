#ifndef REBREW_SCAFFOLD_CUSTOMTEMP_H
#define REBREW_SCAFFOLD_CUSTOMTEMP_H

#include <QtGui/QDialog>

// LIBRARY audit 2026-12-15 (lane 13): CustomTemp/Ui_CustomTemp are
// first-party FUNCTION (stock customtemp.cpp/ui), never LIBRARY;
// Qt 4.8.6 template/weak rows emitted for its signal types stay
// sourceless LIBRARY (note 'Qt 4.8.6') in the toml.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003df5c0) & vtable (_ZTV @ 0x003df5d0)
class CustomTemp : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003df238, super=QDialog)
public:
    // _ZN10CustomTemp16staticMetaObjectE @0x003df238, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL29qt_meta_stringdata_CustomTemp
    // @0x003df248 (430B), data _ZL23qt_meta_data_CustomTemp
    // @0x003df3f8 (440B: rev6, methodCount 19 = 1 signal + 18 slots), extradata
    // _ZN10CustomTemp25staticMetaObjectExtraDataE @0x003df6d8 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Verified member tail (ctor _ZN10CustomTempC1EP7QWidget @0x17db28,
    // new(0x54): sizeof==0x54; QDialog base 0x14): Ui pointer stored
    // at +0x14 (str [r5,#20] @0x17db4e, from new Ui_CustomTemp(84B)
    // @0x17db40); m_maxTemp/m_minTemp/m_curTemp int slots follow in
    // the canonical sibling spelling (ff_batch11_kb_temp.cpp
    // CustomTemp: ui/max/min/cur); keep offsets pinned below.
    // Stock Ui type is Ui_CustomTemp (_ZN13Ui_CustomTemp7setupUiEP7QDialog
    // @0x17e310, 4716B; ctor new(84) @0x17db40 stores to [this+0x14]
    // @0x17db4e, setupUi loaded [this+0x14] @0x17dc4a -- 84B = 21
    // ptr slots per ff_batch11_kb_temp.cpp Ui::CustomTemp body view
    // (widget/title/ok/label/decrease/increase/temp/cancel/
    // widgetNumber/number1..numberClear @+0x00..+0x50); pointer-only
    // alias keeps that TU's Ui::CustomTemp spelling compatible,
    // offset unchanged at +0x14).
    struct Ui_CustomTemp;
    Ui_CustomTemp *ui; // +0x14 (Ui_CustomTemp*)
    int m_maxTemp;    // +0x18
    int m_minTemp;    // +0x1c
    int m_curTemp;    // +0x20
    // Singleton _ZN10CustomTemp14instCustomTempE
    // @0x006a2190, 4B OBJECT GLOBAL sec26 (.bss) = CustomTemp*
    // (.symtab-verified; zero-init, decl-only in this header).
    static CustomTemp *instCustomTemp;
    CustomTemp(QWidget *parent = 0);
    virtual ~CustomTemp();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_sendValue(int _t1);
    void appendDigit(const QString &digit);
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_cancel_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_sendValue(int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_decrease_clicked()
    //   slot:   on_increase_clicked()
    //   slot:   on_ok_clicked()
    //   slot:   on_number0_clicked()
    //   slot:   on_number1_clicked()
    //   slot:   on_number2_clicked()
    //   slot:   on_number3_clicked()
    //   slot:   on_number4_clicked()
    //   slot:   on_number5_clicked()
    //   slot:   on_number6_clicked()
    //   slot:   on_number7_clicked()
    //   slot:   on_number8_clicked()
    //   slot:   on_number9_clicked()
    //   slot:   on_numberDelete_clicked()
    //   slot:   on_numberClear_clicked()
    //   slot:   on_cancel_clicked()
    //   slot:   on_numberClear_pressed()
    //   slot:   on_numberClear_released()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026cd04: CustomTemp::metaObject() const
    // slot[ 1] @ 0x0026cdfc: CustomTemp::qt_metacast(char const*)
    // slot[ 2] @ 0x0026ce28: CustomTemp::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0017d964: CustomTemp::~CustomTemp()
    // slot[ 4] @ 0x0017db0c: CustomTemp::~CustomTemp()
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
    // Secondary QWidget-base vtable group (offset-to-top -8,
    // RTTI _ZTI10CustomTemp @0x3df5c0; _ZTV 264B = 8B header +
    // 57 primary + 8B secondary header + 5 entries):
    // slot[57] @ 0x0017db04: non-virtual thunk to CustomTemp::~CustomTemp() (D1)
    // slot[58] @ 0x0017db20: non-virtual thunk to CustomTemp::~CustomTemp() (D0)
    // slot[59] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[60] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[61] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI10CustomTemp @0x003df5c0,
    // then D1 thunk _ZThn8_N10CustomTempD1Ev @0x0017db04,
    // D0 thunk _ZThn8_N10CustomTempD0Ev @0x0017db20,
    // QWidget devType/paintEngine/metric thunks
    // @0x0002e6e4/@0x0002ebb8/@0x000303e8 (not ~QWidget thunks).
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x0017d094 (208 B) _ZN10CustomTemp19on_decrease_clickedEv
    //   CustomTemp::on_decrease_clicked();
    // 0x0017d164 (208 B) _ZN10CustomTemp19on_increase_clickedEv
    //   CustomTemp::on_increase_clicked();
    // 0x0017d234 (334 B) _ZN10CustomTemp11appendDigitERK7QString
    //   CustomTemp::appendDigit(QString const&);
    // 0x0017d384 (78 B) _ZN10CustomTemp18on_number0_clickedEv
    //   CustomTemp::on_number0_clicked();
    // 0x0017d3d4 (78 B) _ZN10CustomTemp18on_number1_clickedEv
    //   CustomTemp::on_number1_clicked();
    // 0x0017d424 (78 B) _ZN10CustomTemp18on_number2_clickedEv
    //   CustomTemp::on_number2_clicked();
    // 0x0017d474 (78 B) _ZN10CustomTemp18on_number3_clickedEv
    //   CustomTemp::on_number3_clicked();
    // 0x0017d4c4 (78 B) _ZN10CustomTemp18on_number4_clickedEv
    //   CustomTemp::on_number4_clicked();
    // 0x0017d514 (78 B) _ZN10CustomTemp18on_number5_clickedEv
    //   CustomTemp::on_number5_clicked();
    // 0x0017d564 (78 B) _ZN10CustomTemp18on_number6_clickedEv
    //   CustomTemp::on_number6_clicked();
    // 0x0017d5b4 (78 B) _ZN10CustomTemp18on_number7_clickedEv
    //   CustomTemp::on_number7_clicked();
    // 0x0017d604 (78 B) _ZN10CustomTemp18on_number8_clickedEv
    //   CustomTemp::on_number8_clicked();
    // 0x0017d654 (78 B) _ZN10CustomTemp18on_number9_clickedEv
    //   CustomTemp::on_number9_clicked();
    // 0x0017d6a4 (122 B) _ZN10CustomTemp23on_numberDelete_clickedEv
    //   CustomTemp::on_numberDelete_clicked();
    // 0x0017d720 (80 B) _ZN10CustomTemp22on_numberClear_clickedEv
    //   CustomTemp::on_numberClear_clicked();
    // 0x0017d770 (104 B) _ZN10CustomTemp13on_ok_clickedEv
    //   CustomTemp::on_ok_clicked();
    // 0x0017d7d8 (4 B) _ZN10CustomTemp17on_cancel_clickedEv
    //   CustomTemp::on_cancel_clicked();
    // 0x0017d7dc (196 B) _ZN10CustomTemp22on_numberClear_pressedEv
    //   CustomTemp::on_numberClear_pressed();
    // 0x0017d8a0 (196 B) _ZN10CustomTemp23on_numberClear_releasedEv
    //   CustomTemp::on_numberClear_released();
    // 0x0017d964 (416 B) _ZN10CustomTempD1Ev
    //   CustomTemp::~CustomTemp();
    // 0x0017d964 (416 B) _ZN10CustomTempD2Ev
    //   CustomTemp::~CustomTemp();
    // 0x0017db04 (8 B) _ZThn8_N10CustomTempD1Ev
    //   non-virtual thunk to CustomTemp::~CustomTemp();
    // 0x0017db0c (18 B) _ZN10CustomTempD0Ev
    //   CustomTemp::~CustomTemp();
    // 0x0017db20 (8 B) _ZThn8_N10CustomTempD0Ev
    //   non-virtual thunk to CustomTemp::~CustomTemp();
    // 0x0017db28 (688 B) _ZN10CustomTempC2EP7QWidget
    //   CustomTemp::CustomTemp(QWidget*);
    // 0x0017db28 (688 B) _ZN10CustomTempC1EP7QWidget
    //   CustomTemp::CustomTemp(QWidget*);
    // 0x0026cd04 (20 B) _ZNK10CustomTemp10metaObjectEv
    //   CustomTemp::metaObject() const;
    // 0x0026cd18 (174 B) _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   CustomTemp::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026cdc8 (16 B) _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CustomTemp::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026cdd8 (34 B) _ZN10CustomTemp13sig_sendValueEi
    //   CustomTemp::sig_sendValue(int);
    // 0x0026cdfc (44 B) _ZN10CustomTemp11qt_metacastEPKc
    //   CustomTemp::qt_metacast(char const*);
    // 0x0026ce28 (42 B) _ZN10CustomTemp11qt_metacallEN11QMetaObject4CallEiPPv
    //   CustomTemp::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char CustomTemp_ui_at_0x14[__builtin_offsetof(CustomTemp, ui) == 0x14 ? 1 : -1];
typedef char CustomTemp_maxTemp_at_0x18[__builtin_offsetof(CustomTemp, m_maxTemp) == 0x18 ? 1 : -1];
typedef char CustomTemp_minTemp_at_0x1c[__builtin_offsetof(CustomTemp, m_minTemp) == 0x1c ? 1 : -1];
typedef char CustomTemp_curTemp_at_0x20[__builtin_offsetof(CustomTemp, m_curTemp) == 0x20 ? 1 : -1];

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_CUSTOMTEMP_H
