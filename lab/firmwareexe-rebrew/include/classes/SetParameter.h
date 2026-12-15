#ifndef REBREW_SCAFFOLD_SETPARAMETER_H
#define REBREW_SCAFFOLD_SETPARAMETER_H

#include <QtGui/QWidget>
#include <QtGui/QDialog>

namespace Ui { class SetParameter; }

// SetTempType enumerators attested in ff_batch8_settings_ui.cpp
// (TEMP_EXTRUDER_L=2/TEMP_PLATFORM=3, Home::on_extruderL/
// on_platform stores) and in this ctor @0x0012859c: cmp.w r9,#5
// @0x128726 selects the print-speed branch (label
// tr("Print speed") @0x1287ae, m_max=200/m_min=30 stores
// [r5,#24]/[r5,#28] @0x1287ee/@0x1287f0); the else branch never
// stores m_max/m_min (reads m_cur @+0x20 for the value label).
// Ctor symbol _ZN12SetParameterC1E11SetTempType... @0x0012859c
// mangles the unscoped enum name. 0/1/4 are not evidenced
// for SetParameter and are not invented here (SetTempDialog
// ctor @0x1178f8 compares 1/2/3/4, a different consumer).
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3,
    TEMP_PRINT_SPEED = 5
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dc9a0) & vtable (_ZTV @ 0x003dc9b0)
class SetParameter : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dc868, super=QDialog)
public:
    // .symtab: instSetParameter @0x6a20cc 4B .bss sec26; staticMetaObject @0x3dc868 16B .rodata; qt_meta_stringdata @0x3dc878 120B, qt_meta_data @0x3dc8f0 160B.
    static SetParameter *instSetParameter;
    static const QMetaObject staticMetaObject;
    // _ZN12SetParameter25staticMetaObjectExtraDataE @0x3dcab8 8B HIDDEN .rodata (SMO word3;
    // Qt 4.8.6 moc extra-data block, paired with SMO @0x3dc868 16B).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32), not void*const[2];
    // decl-only here (definition in moc TU; cf. Serial.h precedent).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26b761}
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14):
    // ui +0x14, m_max +0x18, m_min +0x1c, m_cur +0x20 (canonical
    // ff_batch11_dialogs.cpp SetParameter; ctor @0x0012859c
    // (SetTempType,int,QWidget*): only the type==5 branch stores
    // m_max=200 [r5,#24] @0x1287ee and m_min=30 [r5,#28]
    // @0x1287f0, and m_cur=(arg2?arg2:100) (cmp r8,#0
    // @0x1287f2; str r8,[r5,#32] @0x12884a else str #100
    // [r5,#32] @0x1287fa); the else branch reads m_cur for
    // QString::number(m_cur,10) @0x128746 without storing it --
    // m_cur is the current value consumed by
    // on_ok_clicked->sig_sendValue (ff_batch11_dialogs.cpp
    // on_decrease/on_increase clamp m_cur to [m_min,m_max]);
    // sizeof 0x24. The SetTempType arg is not stored (no +0x24
    // slot evidenced in ctor/dtor).
    Ui::SetParameter *ui; // +0x14
    virtual ~SetParameter();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    int m_max;            // +0x18
    int m_min;            // +0x1c
    int m_cur;            // +0x20
    SetParameter(SetTempType type, int value, QWidget *parent = 0);
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_cancel_clicked();
    void sig_sendValue(int val);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_sendValue(int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_decrease_clicked()
    //   slot:   on_increase_clicked()
    //   slot:   on_ok_clicked()
    //   slot:   on_cancel_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b74c: SetParameter::metaObject() const
    // slot[ 1] @ 0x0026b7dc: SetParameter::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b808: SetParameter::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001283d8: SetParameter::~SetParameter()
    // slot[ 4] @ 0x00128580: SetParameter::~SetParameter()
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
    // 0x00128298 (146 B) _ZN12SetParameter19on_decrease_clickedEv
    //   SetParameter::on_decrease_clicked();
    // 0x0012832c (146 B) _ZN12SetParameter19on_increase_clickedEv
    //   SetParameter::on_increase_clicked();
    // 0x001283c0 (20 B) _ZN12SetParameter13on_ok_clickedEv
    //   SetParameter::on_ok_clicked();
    // 0x001283d4 (4 B) _ZN12SetParameter17on_cancel_clickedEv
    //   SetParameter::on_cancel_clicked();
    // 0x001283d8 (416 B) _ZN12SetParameterD1Ev
    //   SetParameter::~SetParameter();
    // 0x001283d8 (416 B) _ZN12SetParameterD2Ev
    //   SetParameter::~SetParameter();
    // 0x00128578 (8 B) _ZThn8_N12SetParameterD1Ev
    //   non-virtual thunk to SetParameter::~SetParameter();
    // 0x00128580 (18 B) _ZN12SetParameterD0Ev
    //   SetParameter::~SetParameter();
    // 0x00128594 (8 B) _ZThn8_N12SetParameterD0Ev
    //   non-virtual thunk to SetParameter::~SetParameter();
    // 0x0012859c (788 B) _ZN12SetParameterC2E11SetTempTypeiP7QWidget
    //   SetParameter::SetParameter(SetTempType, int, QWidget*);
    // 0x0012859c (788 B) _ZN12SetParameterC1E11SetTempTypeiP7QWidget
    //   SetParameter::SetParameter(SetTempType, int, QWidget*);
    // 0x0026b74c (20 B) _ZNK12SetParameter10metaObjectEv
    //   SetParameter::metaObject() const;
    // 0x0026b760 (86 B) _ZN12SetParameter18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   SetParameter::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b7b8 (34 B) _ZN12SetParameter13sig_sendValueEi
    //   SetParameter::sig_sendValue(int);
    // 0x0026b7dc (44 B) _ZN12SetParameter11qt_metacastEPKc
    //   SetParameter::qt_metacast(char const*);
    // 0x0026b808 (48 B) _ZN12SetParameter11qt_metacallEN11QMetaObject4CallEiPPv
    //   SetParameter::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char setparam_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char setparam_assert_ui[( __builtin_offsetof(SetParameter, ui) == 0x14) ? 1 : -1];
typedef char setparam_assert_max[( __builtin_offsetof(SetParameter, m_max) == 0x18) ? 1 : -1];
typedef char setparam_assert_min[( __builtin_offsetof(SetParameter, m_min) == 0x1c) ? 1 : -1];
typedef char setparam_assert_cur[( __builtin_offsetof(SetParameter, m_cur) == 0x20) ? 1 : -1];
typedef char setparam_assert_size[(sizeof(SetParameter) == 0x24) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_SETPARAMETER_H
