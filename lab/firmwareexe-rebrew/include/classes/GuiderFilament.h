#ifndef REBREW_SCAFFOLD_GUIDERFILAMENT_H
#define REBREW_SCAFFOLD_GUIDERFILAMENT_H

#include <stddef.h>
#include <stdint.h>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>

class SerialObject;
class QCloseEvent;
namespace Ui { class GuiderFilament; }
// Canonical Filament_Type (printer_dialogs.cpp /
// language_filament_ui.cpp / ff_batch9_moc18.cpp: values proven by
// SelectFilament on_btn*_clicked asm stores to [this+0x1c] --
// PLA=1/220C @0x1195ec, PLA_CF=2/230C, ABS=3/240C, PETG=4/240C,
// PETG_CF=5/250C, PA=6/270C, TPU=7/230C, PC=8/270C; numeric values
// unchanged, only the placeholder enumerator names replaced).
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

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e0bf4) & vtable (_ZTV @ 0x003e0c00)
class GuiderFilament : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e09e8, super=QDialog)
public:
    // _ZN14GuiderFilament16staticMetaObjectE @0x003e09e8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL33qt_meta_stringdata_GuiderFilament
    // @0x003e09f8 (227B), data _ZL27qt_meta_data_GuiderFilament
    // @0x003e0adc (260B: rev6, methodCount 10 = 0 signals + 10 slots),
    // extradata _ZN14GuiderFilament25staticMetaObjectExtraDataE @0x003e0d08 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN14GuiderFilament25staticMetaObjectExtraDataE @0x003e0d08, 8B
    // OBJECT GLOBAL HIDDEN .rodata = {0, qt_static_metacall
    // @0x0026d489} (nm --print-size; Qt 4.8.6 moc extra-data block,
    // paired with SMO @0x003e09e8 16B). Real type per Qt 4.8.6
    // qobjectdefs.h is QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32; cf. ff_batch9_moc03.cpp
    // precedent) -- the former `void *const[2]` spelling
    // misstated the type. Decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN14GuiderFilament18instGuiderFilamentE
    // @0x006a2228, 4B OBJECT GLOBAL sec26 (.bss) = GuiderFilament*
    // (.symtab-verified; zero-init, decl-only in this header).
    static GuiderFilament *instGuiderFilament;
    // Verified layout (canonical ff_batch11_dialogs.cpp
    // GuiderFilament): QDialog ends +0x14; ui@+0x14, m_timer@+0x18,
    // m_serial@+0x1c, m_targetTemp@+0x20, m_retryCount@+0x24,
    // m_elapsedSec@+0x28 (doLoadProgress @0x18debc), m_isIdle bool
    // @+0x2c, pad +0x2d..+0x33, m_state@+0x34, m_stateCountdown@+0x38,
    // m_extrudeAmount@+0x3c; sizeof 0x40.
    Ui::GuiderFilament *ui;     // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    int m_targetTemp;           // +0x20
    int m_retryCount;           // +0x24
    int m_elapsedSec;           // +0x28
    bool m_isIdle;              // +0x2c
    uint8_t pad_2d[0x34 - 0x2d]; // +0x2d..+0x33
    int m_state;                // +0x34
    int m_stateCountdown;       // +0x38
    int m_extrudeAmount;        // +0x3c
    // Ctor/dtor/metaObject/qt_metacast/qt_metacall in .symtab
    // (_ZN14GuiderFilamentC1EP7QWidget @0x18e694,
    // D1Ev/D0Ev @0x18dcd8/0x18dea0, metaObject @0x26d430,
    // qt_metacast @0x26d498, qt_metacall @0x26d4c4); decl-only
    // here (bodies in canonical TUs).
    GuiderFilament(QWidget *parent = 0);
    virtual ~GuiderFilament();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x0026d488 (16B; .part.1 @0x0026d444)
    void initWidget();
    void on_cancel_clicked();
    void on_print_clicked();
    void on_load_clicked();
    void showFilamentType(Filament_Type type);
    void confirmType(Filament_Type type, int temp); // canonical ff_batch7_extra.cpp: m_targetTemp = temp
    void closeWidget();
    void on_drop_clicked();
    void doLoadProgress();
    // Remaining Qt4 slots (qt_meta_data_GuiderFilament methodCount 10;
    // symtab _ZN14GuiderFilament23on_filamentType_clickedEv 2B @0x18d4a8,
    // _ZN14GuiderFilament15on_back_clickedEv 68B @0x18d460,
    // _ZN14GuiderFilament16on_back2_clickedEv 4B @0x18d4a4; moc cases
    // 2/6/8 in ff_batch9_moc20.cpp). Declared-only here (scaffold).
    void on_filamentType_clicked();
    void on_back_clicked();
    void on_back2_clicked();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeWidget()
    //   slot:   confirmType(Filament_Type,int)
    //   slot:   on_filamentType_clicked()
    //   slot:   on_load_clicked()
    //   slot:   on_cancel_clicked()
    //   slot:   doLoadProgress()
    //   slot:   on_back_clicked()
    //   slot:   on_drop_clicked()
    //   slot:   on_back2_clicked()
    //   slot:   on_print_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d430: GuiderFilament::metaObject() const
    // slot[ 1] @ 0x0026d498: GuiderFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d4c4: GuiderFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0018dcd8: GuiderFilament::~GuiderFilament()
    // slot[ 4] @ 0x0018dea0: GuiderFilament::~GuiderFilament()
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
    // slot[58] @ 0x003e0bf4: _ZTI14GuiderFilament
    // slot[59] @ 0x0018de98: non-virtual thunk to GuiderFilament::~GuiderFilament() [D1]
    // slot[60] @ 0x0018deb4: non-virtual thunk to GuiderFilament::~GuiderFilament() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x0018d238 (550 B) _ZN14GuiderFilament10initWidgetEv
    //   GuiderFilament::initWidget();
    // 0x0018d460 (68 B) _ZN14GuiderFilament15on_back_clickedEv
    //   GuiderFilament::on_back_clicked();
    // 0x0018d4a4 (4 B) _ZN14GuiderFilament16on_back2_clickedEv
    //   GuiderFilament::on_back2_clicked();
    // 0x0018d4a8 (2 B) _ZN14GuiderFilament23on_filamentType_clickedEv
    //   GuiderFilament::on_filamentType_clicked();
    // 0x0018d4ac (992 B) _ZN14GuiderFilament16showFilamentTypeE13Filament_Type
    //   GuiderFilament::showFilamentType(Filament_Type);
    // 0x0018d88c (52 B) _ZN14GuiderFilament11confirmTypeE13Filament_Typei
    //   GuiderFilament::confirmType(Filament_Type, int);
    // 0x0018d8c0 (830 B) _ZN14GuiderFilament15on_load_clickedEv
    //   GuiderFilament::on_load_clicked();
    // 0x0018dc00 (166 B) _ZN14GuiderFilament17on_cancel_clickedEv
    //   GuiderFilament::on_cancel_clicked();
    // 0x0018dca8 (2 B) _ZN14GuiderFilament11closeWidgetEv
    //   GuiderFilament::closeWidget();
    // 0x0018dcac (42 B) _ZN14GuiderFilament15on_drop_clickedEv
    //   GuiderFilament::on_drop_clicked();
    // 0x0018dcd8 (448 B) _ZN14GuiderFilamentD2Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018dcd8 (448 B) _ZN14GuiderFilamentD1Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018de98 (8 B) _ZThn8_N14GuiderFilamentD1Ev
    //   non-virtual thunk to GuiderFilament::~GuiderFilament();
    // 0x0018dea0 (18 B) _ZN14GuiderFilamentD0Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018deb4 (8 B) _ZThn8_N14GuiderFilamentD0Ev
    //   non-virtual thunk to GuiderFilament::~GuiderFilament();
    // 0x0018debc (2008 B) _ZN14GuiderFilament14doLoadProgressEv
    //   GuiderFilament::doLoadProgress();
    // 0x0018e694 (660 B) _ZN14GuiderFilamentC1EP7QWidget
    //   GuiderFilament::GuiderFilament(QWidget*);
    // 0x0018e694 (660 B) _ZN14GuiderFilamentC2EP7QWidget
    //   GuiderFilament::GuiderFilament(QWidget*);
    // 0x0018e928 (350 B) _ZN14GuiderFilament16on_print_clickedEv
    //   GuiderFilament::on_print_clicked();
    // 0x0026d430 (20 B) _ZNK14GuiderFilament10metaObjectEv
    //   GuiderFilament::metaObject() const;
    // 0x0026d444 (68 B) _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   GuiderFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0026d488 (16 B) _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d498 (44 B) _ZN14GuiderFilament11qt_metacastEPKc
    //   GuiderFilament::qt_metacast(char const*);
    // 0x0026d4c4 (42 B) _ZN14GuiderFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderFilament::qt_metacall(QMetaObject::Call, int, void**);
};
// ILP32-only pins (LP64 hosts widen pointers; cf. SetFanDialog.h).
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char guiderfilament_assert_qobject_head[(sizeof(QObject) == 8) ? 1 : -1];
typedef char guiderfilament_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char guiderfilament_assert_ui[( __builtin_offsetof(GuiderFilament, ui) == 0x14) ? 1 : -1];
typedef char guiderfilament_assert_timer[( __builtin_offsetof(GuiderFilament, m_timer) == 0x18) ? 1 : -1];
typedef char guiderfilament_assert_state[( __builtin_offsetof(GuiderFilament, m_state) == 0x34) ? 1 : -1];
typedef char guiderfilament_assert_size[(sizeof(GuiderFilament) == 0x40) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_GUIDERFILAMENT_H
