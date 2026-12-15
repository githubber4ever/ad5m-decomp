#ifndef REBREW_SCAFFOLD_KEYBOARD_H
#define REBREW_SCAFFOLD_KEYBOARD_H

#include <stddef.h>
#include <stdint.h>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>

namespace Ui {
class Keyboard {
public:
    uint8_t pad0[0xfc];
    QPushButton *specialUp;        // +0xfc (setupUi store)
    QPushButton *specialDown;      // +0x100
    QPushButton *backSpecial;      // +0x104 "backSpecial"
    QPushButton *special_digital;  // +0x108 "special_digital"
    QPushButton *specialSpace;     // +0x10c "specialSpace"
    QWidget *widget;               // +0x110 "widget"
    QToolButton *hidePasswd;       // +0x114 "hidePasswd" (QToolButton ctor)
    QLineEdit *lineEdit;           // +0x118 (setupUi objname "pinyin")
    QPushButton *back2;            // +0x11c "back2"
    QPushButton *pushButton_Enter; // +0x120 "pushButton_Enter"
    QLabel *tip;                   // +0x124 "tip"
};
} // namespace Ui

// Stock spelling Table_Diaplay_Mode (ctor/dtor/Enter asm scans in
// keyboard_ui.cpp/ff_batch11_kb_temp.cpp; displayMode param mangling
// _ZN8Keyboard11displayModeE18Table_Diaplay_Mode in .symtab below).
enum Table_Diaplay_Mode {
    MODE_DIGITAL = 0,
    MODE_UPPER = 1,
    MODE_LOWER = 2,
    MODE_SIGN = 3
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d9e98) & vtable (_ZTV @ 0x003d9ea8)
class Keyboard : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d9770, super=QDialog)
    // static Keyboard *instKeyboard @ 0x006a1f78 (4B .bss, _ZN8Keyboard12instKeyboardE)
public:
    // Canonical layout (keyboard_ui.cpp + ff_batch11_kb_temp.cpp,
    // cross-checked ctor _ZN8KeyboardC1Eb7QStringS0_bbiiS0_P7QWidget
    // @0x000e6da8 / dtor @0x000e5858 / Enter @0x000e5a68; real Qt
    // 4.8.6 QDialog ends +0x14, sizeof==0xc8): ui@+0x14,
    // m_displayMode@+0x18, m_specialPage@+0x1c, m_letterBtns[26]@+0x20,
    // m_specialBtns[9]@+0x88, m_text@+0xac, m_initText@+0xb0,
    // m_unkB4@+0xb4 (ctor-only zero @0xe6f7a, sealed/unnamed),
    // m_unkB8@+0xb8 (ctor-only zero @0xe70be, sealed/unnamed),
    // m_hidePasswd@+0xb9/m_hidePasswdVisible@+0xba (toggled together
    // @0xe5498), m_notEmpty@+0xbb, m_checkLength@+0xbc,
    // m_minLength@+0xc0, m_maxLength@+0xc4. Offsets only; Ui interior
    // carved per setupUi @0xe859c pointer slots (canonical above).
    static QString SpecialCode[3][9];
    static QString LowerKeyCode[26];
    static QString CapKeyCode[26];
    static Keyboard *instKeyboard;
    static const QMetaObject staticMetaObject;
    // _ZN8Keyboard25staticMetaObjectExtraDataE @0x003d9fb0,
    // 8B OBJECT GLOBAL HIDDEN .rodata = {0,
    // qt_static_metacall @0x0026a29d}; SMO word4 @0x003d9770+12.
    // Declared-only (ProgressDialog.h spelling).
    static const void *const staticMetaObjectExtraData[2];
    Ui::Keyboard *ui;                    // +0x14
    Table_Diaplay_Mode m_displayMode;    // +0x18
    int m_specialPage;                   // +0x1c
    QToolButton *m_letterBtns[26];       // +0x20
    QToolButton *m_specialBtns[9];       // +0x88
    QString m_text;                      // +0xac
    QString m_initText;                  // +0xb0 (ctor QString arg2)
    uint32_t m_unkB4;                    // +0xb4 (sealed, see above)
    bool m_unkB8;                        // +0xb8 (sealed, see above)
    bool m_hidePasswd;                   // +0xb9 (ctor bool arg1)
    bool m_hidePasswdVisible;            // +0xba
    bool m_notEmpty;                     // +0xbb (ctor bool arg3)
    bool m_checkLength;                  // +0xbc (ctor bool arg4)
    uint8_t pad_bd[3];                   // +0xbd..0xbf
    int m_minLength;                     // +0xc0 (ctor int arg1)
    int m_maxLength;                     // +0xc4 (ctor int arg2)
    Keyboard(bool hidePasswd, QString initText, QString text, bool notEmpty,
             bool checkLength, int minLength, int maxLength, QString hint,
             QWidget *parent = 0);
    void displayMode(Table_Diaplay_Mode mode);
    void get_key_letter(QString str);
    void sendData(QString text);
    void backDialog();
    void on_digital_pressed();
    void on_letter_pressed();
    void on_sign_pressed();
    void on_toolButton_cap_pressed();
    void on_toolButton_del_pressed();
    void on_back_clicked();
    void on_hidePasswd_clicked();
    void on_hidePasswd_pressed();
    void on_hidePasswd_released();
    void on_backNumber_clicked();
    void on_toolButton_del_number_clicked();
    void on_singNumber_clicked();
    void on_special_letter_clicked();
    void on_special_digital_clicked();
    void on_backSpecial_clicked();
    void on_specialDel_clicked();
    void on_specialUp_clicked();
    void on_specialDown_clicked();
    void on_back2_clicked();
    void slot_click_btn_file();
    void slot_special_clicked();
    void on_toolButton_space_pressed();
    void on_toolButton_1_clicked();
    void on_toolButton_2_clicked();
    void on_toolButton_3_clicked();
    void on_toolButton_4_clicked();
    void on_toolButton_5_clicked();
    void on_toolButton_6_clicked();
    void on_toolButton_7_clicked();
    void on_toolButton_8_clicked();
    void on_toolButton_9_clicked();
    void on_toolButton_0_clicked();
    void on_spaceNumber_clicked();
    void on_pointNumber_clicked();
    void on_specialSpace_clicked();
    void on_point_clicked();
    void on_pushButton_Enter_clicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sendData(QString)
    //   signal: backDialog()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_digital_pressed()
    //   slot:   on_letter_pressed()
    //   slot:   on_sign_pressed()
    //   slot:   on_toolButton_cap_pressed()
    //   slot:   on_toolButton_del_pressed()
    //   slot:   slot_click_btn_file()
    //   slot:   on_pushButton_Enter_clicked()
    //   slot:   on_toolButton_space_pressed()
    //   slot:   on_hidePasswd_clicked()
    //   slot:   on_hidePasswd_pressed()
    //   slot:   on_hidePasswd_released()
    //   slot:   on_back_clicked()
    //   slot:   on_toolButton_1_clicked()
    //   slot:   on_toolButton_2_clicked()
    //   slot:   on_toolButton_3_clicked()
    //   slot:   on_toolButton_4_clicked()
    //   slot:   on_toolButton_5_clicked()
    //   slot:   on_toolButton_6_clicked()
    //   slot:   on_toolButton_7_clicked()
    //   slot:   on_toolButton_8_clicked()
    //   slot:   on_toolButton_9_clicked()
    //   slot:   on_toolButton_0_clicked()
    //   slot:   on_backNumber_clicked()
    //   slot:   on_spaceNumber_clicked()
    //   slot:   on_pointNumber_clicked()
    //   slot:   on_toolButton_del_number_clicked()
    //   slot:   on_singNumber_clicked()
    //   slot:   on_special_letter_clicked()
    //   slot:   on_specialSpace_clicked()
    //   slot:   on_special_digital_clicked()
    //   slot:   on_backSpecial_clicked()
    //   slot:   on_specialDel_clicked()
    //   slot:   on_specialUp_clicked()
    //   slot:   on_specialDown_clicked()
    //   slot:   slot_special_clicked()
    //   slot:   on_point_clicked()
    //   slot:   on_back2_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026a288: Keyboard::metaObject() const
    // slot[ 1] @ 0x0026a450: Keyboard::qt_metacast(char const*)
    // slot[ 2] @ 0x0026a47c: Keyboard::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000e5858: Keyboard::~Keyboard()
    // slot[ 4] @ 0x000e5a4c: Keyboard::~Keyboard()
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
    // 0x000e50b4 (728 B) _ZN8Keyboard11displayModeE18Table_Diaplay_Mode
    //   Keyboard::displayMode(Table_Diaplay_Mode);
    // 0x000e538c (8 B) _ZN8Keyboard18on_digital_pressedEv
    //   Keyboard::on_digital_pressed();
    // 0x000e5394 (8 B) _ZN8Keyboard17on_letter_pressedEv
    //   Keyboard::on_letter_pressed();
    // 0x000e539c (8 B) _ZN8Keyboard15on_sign_pressedEv
    //   Keyboard::on_sign_pressed();
    // 0x000e53a4 (28 B) _ZN8Keyboard25on_toolButton_cap_pressedEv
    //   Keyboard::on_toolButton_cap_pressed();
    // 0x000e53c0 (196 B) _ZN8Keyboard25on_toolButton_del_pressedEv
    //   Keyboard::on_toolButton_del_pressed();
    // 0x000e5484 (18 B) _ZN8Keyboard15on_back_clickedEv
    //   Keyboard::on_back_clicked();
    // 0x000e5498 (544 B) _ZN8Keyboard21on_hidePasswd_clickedEv
    //   Keyboard::on_hidePasswd_clicked();
    // 0x000e56b8 (2 B) _ZN8Keyboard21on_hidePasswd_pressedEv
    //   Keyboard::on_hidePasswd_pressed();
    // 0x000e56bc (2 B) _ZN8Keyboard22on_hidePasswd_releasedEv
    //   Keyboard::on_hidePasswd_released();
    // 0x000e56c0 (18 B) _ZN8Keyboard21on_backNumber_clickedEv
    //   Keyboard::on_backNumber_clicked();
    // 0x000e56d4 (4 B) _ZN8Keyboard32on_toolButton_del_number_clickedEv
    //   Keyboard::on_toolButton_del_number_clicked();
    // 0x000e56d8 (8 B) _ZN8Keyboard21on_singNumber_clickedEv
    //   Keyboard::on_singNumber_clicked();
    // 0x000e56e0 (8 B) _ZN8Keyboard25on_special_letter_clickedEv
    //   Keyboard::on_special_letter_clicked();
    // 0x000e56e8 (8 B) _ZN8Keyboard26on_special_digital_clickedEv
    //   Keyboard::on_special_digital_clicked();
    // 0x000e56f0 (18 B) _ZN8Keyboard22on_backSpecial_clickedEv
    //   Keyboard::on_backSpecial_clicked();
    // 0x000e5704 (4 B) _ZN8Keyboard21on_specialDel_clickedEv
    //   Keyboard::on_specialDel_clicked();
    // 0x000e5708 (160 B) _ZN8Keyboard20on_specialUp_clickedEv
    //   Keyboard::on_specialUp_clicked();
    // 0x000e57a8 (156 B) _ZN8Keyboard22on_specialDown_clickedEv
    //   Keyboard::on_specialDown_clicked();
    // 0x000e5844 (18 B) _ZN8Keyboard16on_back2_clickedEv
    //   Keyboard::on_back2_clicked();
    // 0x000e5858 (492 B) _ZN8KeyboardD2Ev
    //   Keyboard::~Keyboard();
    // 0x000e5858 (492 B) _ZN8KeyboardD1Ev
    //   Keyboard::~Keyboard();
    // 0x000e5a44 (8 B) _ZThn8_N8KeyboardD1Ev
    //   non-virtual thunk to Keyboard::~Keyboard();
    // 0x000e5a4c (18 B) _ZN8KeyboardD0Ev
    //   Keyboard::~Keyboard();
    // 0x000e5a60 (8 B) _ZThn8_N8KeyboardD0Ev
    //   non-virtual thunk to Keyboard::~Keyboard();
    // 0x000e5a68 (2232 B) _ZN8Keyboard27on_pushButton_Enter_clickedEv
    //   Keyboard::on_pushButton_Enter_clicked();
    // 0x000e6320 (804 B) _ZN8Keyboard14get_key_letterE7QString
    //   Keyboard::get_key_letter(QString);
    // 0x000e6644 (342 B) _ZN8Keyboard19slot_click_btn_fileEv
    //   Keyboard::slot_click_btn_file();
    // 0x000e679c (346 B) _ZN8Keyboard20slot_special_clickedEv
    //   Keyboard::slot_special_clicked();
    // 0x000e68f8 (78 B) _ZN8Keyboard27on_toolButton_space_pressedEv
    //   Keyboard::on_toolButton_space_pressed();
    // 0x000e6948 (78 B) _ZN8Keyboard23on_toolButton_1_clickedEv
    //   Keyboard::on_toolButton_1_clicked();
    // 0x000e6998 (78 B) _ZN8Keyboard23on_toolButton_2_clickedEv
    //   Keyboard::on_toolButton_2_clicked();
    // 0x000e69e8 (78 B) _ZN8Keyboard23on_toolButton_3_clickedEv
    //   Keyboard::on_toolButton_3_clicked();
    // 0x000e6a38 (78 B) _ZN8Keyboard23on_toolButton_4_clickedEv
    //   Keyboard::on_toolButton_4_clicked();
    // 0x000e6a88 (78 B) _ZN8Keyboard23on_toolButton_5_clickedEv
    //   Keyboard::on_toolButton_5_clicked();
    // 0x000e6ad8 (78 B) _ZN8Keyboard23on_toolButton_6_clickedEv
    //   Keyboard::on_toolButton_6_clicked();
    // 0x000e6b28 (78 B) _ZN8Keyboard23on_toolButton_7_clickedEv
    //   Keyboard::on_toolButton_7_clicked();
    // 0x000e6b78 (78 B) _ZN8Keyboard23on_toolButton_8_clickedEv
    //   Keyboard::on_toolButton_8_clicked();
    // 0x000e6bc8 (78 B) _ZN8Keyboard23on_toolButton_9_clickedEv
    //   Keyboard::on_toolButton_9_clicked();
    // 0x000e6c18 (78 B) _ZN8Keyboard23on_toolButton_0_clickedEv
    //   Keyboard::on_toolButton_0_clicked();
    // 0x000e6c68 (78 B) _ZN8Keyboard22on_spaceNumber_clickedEv
    //   Keyboard::on_spaceNumber_clicked();
    // 0x000e6cb8 (78 B) _ZN8Keyboard22on_pointNumber_clickedEv
    //   Keyboard::on_pointNumber_clicked();
    // 0x000e6d08 (78 B) _ZN8Keyboard23on_specialSpace_clickedEv
    //   Keyboard::on_specialSpace_clicked();
    // 0x000e6d58 (78 B) _ZN8Keyboard16on_point_clickedEv
    //   Keyboard::on_point_clicked();
    // 0x000e6da8 (1468 B) _ZN8KeyboardC1Eb7QStringS0_bbiiS0_P7QWidget
    //   Keyboard::Keyboard(bool, QString, QString, bool, bool, int, int, QString, QWidget*);
    // 0x000e6da8 (1468 B) _ZN8KeyboardC2Eb7QStringS0_bbiiS0_P7QWidget
    //   Keyboard::Keyboard(bool, QString, QString, bool, bool, int, int, QString, QWidget*);
    // 0x0026a288 (20 B) _ZNK8Keyboard10metaObjectEv
    //   Keyboard::metaObject() const;
    // 0x0026a29c (386 B) _ZN8Keyboard18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Keyboard::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026a420 (30 B) _ZN8Keyboard8sendDataE7QString
    //   Keyboard::sendData(QString);
    // 0x0026a440 (16 B) _ZN8Keyboard10backDialogEv
    //   Keyboard::backDialog();
    // 0x0026a450 (44 B) _ZN8Keyboard11qt_metacastEPKc
    //   Keyboard::qt_metacast(char const*);
    // 0x0026a47c (48 B) _ZN8Keyboard11qt_metacallEN11QMetaObject4CallEiPPv
    //   Keyboard::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt 4.8.6 bases, ARM32 QString 4B).
#if __SIZEOF_POINTER__ == 4
typedef char kb_assert_ui[( __builtin_offsetof(Keyboard, ui) == 0x14) ? 1 : -1];
typedef char kb_assert_displayMode[( __builtin_offsetof(Keyboard, m_displayMode) == 0x18) ? 1 : -1];
typedef char kb_assert_letterBtns[( __builtin_offsetof(Keyboard, m_letterBtns) == 0x20) ? 1 : -1];
typedef char kb_assert_specialBtns[( __builtin_offsetof(Keyboard, m_specialBtns) == 0x88) ? 1 : -1];
typedef char kb_assert_text[( __builtin_offsetof(Keyboard, m_text) == 0xac) ? 1 : -1];
typedef char kb_assert_initText[( __builtin_offsetof(Keyboard, m_initText) == 0xb0) ? 1 : -1];
typedef char kb_assert_b4[( __builtin_offsetof(Keyboard, m_unkB4) == 0xb4) ? 1 : -1];
typedef char kb_assert_b8[( __builtin_offsetof(Keyboard, m_unkB8) == 0xb8) ? 1 : -1];
typedef char kb_assert_hidePasswd[( __builtin_offsetof(Keyboard, m_hidePasswd) == 0xb9) ? 1 : -1];
typedef char kb_assert_notEmpty[( __builtin_offsetof(Keyboard, m_notEmpty) == 0xbb) ? 1 : -1];
typedef char kb_assert_minLength[( __builtin_offsetof(Keyboard, m_minLength) == 0xc0) ? 1 : -1];
typedef char kb_assert_maxLength[( __builtin_offsetof(Keyboard, m_maxLength) == 0xc4) ? 1 : -1];
typedef char kb_assert_size[(sizeof(Keyboard) == 0xc8) ? 1 : -1];
typedef char kb_assert_specialCode[(sizeof(Keyboard::SpecialCode) == 108) ? 1 : -1];
typedef char kb_assert_lowerKeyCode[(sizeof(Keyboard::LowerKeyCode) == 104) ? 1 : -1];
typedef char kb_assert_capKeyCode[(sizeof(Keyboard::CapKeyCode) == 104) ? 1 : -1];
typedef char kb_assert_instKeyboard[(sizeof(Keyboard::instKeyboard) == 4) ? 1 : -1];
typedef char kb_assert_ui_specialUp[( __builtin_offsetof(Ui::Keyboard, specialUp) == 0xfc) ? 1 : -1];
typedef char kb_assert_ui_lineEdit[( __builtin_offsetof(Ui::Keyboard, lineEdit) == 0x118) ? 1 : -1];
typedef char kb_assert_ui_tip[( __builtin_offsetof(Ui::Keyboard, tip) == 0x124) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_KEYBOARD_H
