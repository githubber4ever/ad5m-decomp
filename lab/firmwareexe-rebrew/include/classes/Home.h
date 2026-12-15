#ifndef REBREW_SCAFFOLD_HOME_H
#define REBREW_SCAFFOLD_HOME_H

// LIBRARY audit 2026-12-15: first-party FlashForge capital-Home
// QDialog scaffold (FUNCTION lane); Qt 4.8.6 bodies are
// DT_NEEDED, zero rows bound here. Do not tag LIBRARY.
#include <stdint.h>
#include <QtGui/QDialog>
#include <QtGui/QMovie>

class SerialObject;

// SetTempType (SetTempDialog.h canonical; TEMP_EXTRUDER_L=2,
// TEMP_PLATFORM=3 per ff_batch8_settings_ui.cpp Home handlers,
// stored at +0x1c by on_extruderL/on_platform). 0/1 not evidenced.
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

namespace Ui {
class Home;
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d4bac) & vtable (_ZTV @ 0x003d4bb8)
class Home : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d4910, super=QDialog)
public:
    // _ZN4Home16staticMetaObjectE @0x003d4910, 16B OBJECT GLOBAL
    // sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata, data, extradata (8B)}. Declared-only
    // here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN4Home25staticMetaObjectExtraDataE @0x003d4cc0, 8B OBJECT
    // GLOBAL HIDDEN sec15 (.rodata) = {0, qt_static_metacall}
    // @0x002679dd; SMO word4 points here. Real Qt 4.8.6 type
    // QMetaObjectExtraData {objects*, static_metacall} (8B ARM32,
    // qobjectdefs.h:478; MoreInfo.h / ff_batch11_dialogs.cpp Home
    // canonical) -- former void*const[2] misstated the type.
    // Declared-only (scaffold header, no definition).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN4Home8instHomeE @0x006a18e4, 4B OBJECT GLOBAL
    // sec26 (.bss) = Home* (canonical ff_batch9_moc17.cpp /
    // ff_batch10_ui_core.cpp spelling; home.cpp
    // _GLOBAL__sub_I__ZN4Home8instHomeE @0x00035a78).
    static Home *instHome;
    // Canonical layout (sizeof 0x28; ctor _ZN4HomeC1EP7QWidget
    // @0x000646f0: Ui alloc 184B stored [this+0x14] @0x64716,
    // SerialObject::getInstance() stored [this+0x18] @0x648a4,
    // SetTempType 0 stored [this+0x1c] @0x64884, QMovie new
    // stored [this+0x20] @0x648e6; ff_batch9_moc17.cpp /
    // ff_batch10_ui_core.cpp / ff_batch11_dialogs.cpp). Real Qt
    // QDialog base is 0x14, so ui lands at +0x14 with no pad.
    // Member types are forward-declared pointer stubs matching
    // the canonical TUs (Ui::Home full type in ff_batch7_ui2.cpp);
    // +0x24/+0x25 TVOC gif shown-flags: entry ldrb +0x24 @0x6171e
    // gates green branch (+0x24=0/+0x25=1 @0x61cfc/@0x61d04, loads
    // tvoc_green.gif @0x39df94) vs orange branch (+0x25=0/+0x24=1
    // @0x61ade/@0x61ae6, loads tvoc_orange.gif @0x39e088); canonical
    // Print pair m_tvocOrangeShown/m_tvocGreenShown (checkTvocFan
    // @0x12f140 loads same two gifs into +0xb4/+0xb5). Tail bytes
    // +0x26/+0x27 have no evidenced access (ctor strb block ends
    // at +0x25); kept as size pad to sizeof 0x28, not named.
private:
    Ui::Home *ui;           // +0x14 Ui::Home* (ctor str [r4,#20]; Ui::Home setupUi @0x65780)
    SerialObject *m_serial; // +0x18 SerialObject* (getInstance store; ff_batch10_ui_core.cpp m_serial +0x18)
    SetTempType m_tempType; // +0x1c SetTempType (TEMP_EXTRUDER_L=2/TEMP_PLATFORM=3; ctor stores 0 @0x64884)
    QMovie *m_movie;        // +0x20 QMovie* (ctor new+store; ~Home stop/delete @0x000623d8)
    bool m_tvocOrangeShown; // +0x24 (ctor strb 1 @0x64886; getTemperature toggle @0x6171e/@0x61ae6/@0x61cfc)
    bool m_tvocGreenShown;  // +0x25 (ctor strb 1 @0x6488e; getTemperature toggle @0x61ac6/@0x61ade/@0x61d04)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   getTemperature()
    //   slot:   doTranslationLabel()
    //   slot:   on_info_clicked()
    //   slot:   on_back_clicked()
    //   slot:   on_led_clicked()
    //   slot:   on_infoAdm_clicked()
    //   slot:   on_platform_clicked()
    //   slot:   on_extruderL_clicked()
    //   slot:   getTempValue(int)
    //   slot:   on_platformAdm_clicked()
    //   slot:   on_extruderAdm_clicked()
    //   slot:   on_fileList_clicked()
    //   slot:   on_remove_clicked()
    //   slot:   on_ossInfo_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00267974: Home::metaObject() const
    // slot[ 1] @ 0x002679ec: Home::qt_metacast(char const*)
    // slot[ 2] @ 0x00267a18: Home::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000622cc: Home::~Home()
    // slot[ 4] @ 0x0006248c: Home::~Home()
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
    // 0x00060c3c (888 B) _ZN4Home18doTranslationLabelEv
    //   Home::doTranslationLabel();
    // 0x00060fb4 (3690 B) _ZN4Home14getTemperatureEv
    //   Home::getTemperature();
    // 0x00061e20 (32 B) _ZN4Home15on_back_clickedEv
    //   Home::on_back_clicked();
    // 0x00061e40 (414 B) _ZN4Home22checkNozzleTemperatureEv
    //   Home::checkNozzleTemperature();
    // 0x00061fe0 (414 B) _ZN4Home19checkBedTemperatureEv
    //   Home::checkBedTemperature();
    // 0x00062180 (130 B) _ZN4Home20on_extruderL_clickedEv
    //   Home::on_extruderL_clicked();
    // 0x00062204 (130 B) _ZN4Home19on_platform_clickedEv
    //   Home::on_platform_clicked();
    // 0x00062288 (4 B) _ZN4Home22on_extruderAdm_clickedEv
    //   Home::on_extruderAdm_clicked();
    // 0x0006228c (4 B) _ZN4Home22on_platformAdm_clickedEv
    //   Home::on_platformAdm_clicked();
    // 0x00062290 (20 B) _ZN4Home19on_fileList_clickedEv
    //   Home::on_fileList_clicked();
    // 0x000622a4 (18 B) _ZN4Home17on_remove_clickedEv
    //   Home::on_remove_clicked();
    // 0x000622b8 (18 B) _ZN4Home18on_ossInfo_clickedEv
    //   Home::on_ossInfo_clicked();
    // 0x000622cc (440 B) _ZN4HomeD2Ev
    //   Home::~Home();
    // 0x000622cc (440 B) _ZN4HomeD1Ev
    //   Home::~Home();
    // 0x00062484 (8 B) _ZThn8_N4HomeD1Ev
    //   non-virtual thunk to Home::~Home();
    // 0x0006248c (18 B) _ZN4HomeD0Ev
    //   Home::~Home();
    // 0x000624a0 (8 B) _ZThn8_N4HomeD0Ev
    //   non-virtual thunk to Home::~Home();
    // 0x000624a8 (692 B) _ZN4Home15updateLedStatusEv
    //   Home::updateLedStatus();
    // 0x0006275c (588 B) _ZN4Home12getTempValueEi
    //   Home::getTempValue(int);
    // 0x000629a8 (1768 B) _ZN4Home10mcuVersionEv
    //   Home::mcuVersion();
    // 0x00063090 (2128 B) _ZN4Home14on_led_clickedEv
    //   Home::on_led_clicked();
    // 0x000638e0 (3598 B) _ZN4Home10initWidgetEv
    //   Home::initWidget();
    // 0x000646f0 (1436 B) _ZN4HomeC2EP7QWidget
    //   Home::Home(QWidget*);
    // 0x000646f0 (1436 B) _ZN4HomeC1EP7QWidget
    //   Home::Home(QWidget*);
    // 0x00064c8c (36 B) _ZN4Home15on_info_clickedEv
    //   Home::on_info_clicked();
    // 0x00064cb0 (36 B) _ZN4Home18on_infoAdm_clickedEv
    //   Home::on_infoAdm_clicked();
    // 0x00267974 (20 B) _ZNK4Home10metaObjectEv
    //   Home::metaObject() const;
    // 0x00267988 (84 B) _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   Home::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x002679dc (16 B) _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Home::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002679ec (44 B) _ZN4Home11qt_metacastEPKc
    //   Home::qt_metacast(char const*);
    // 0x00267a18 (42 B) _ZN4Home11qt_metacallEN11QMetaObject4CallEiPPv
    //   Home::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only size pin (LP64 hosts widen pointers; cf. Keyboard.h).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char home_assert_size[(sizeof(Home) == 0x28) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_HOME_H
