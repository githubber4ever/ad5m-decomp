#include <stdint.h>
#include <string.h>

// TU layout: first-party FlashForge Keyboard UI (Qt 4.8.6
// widget slots), FUNCTION not LIBRARY. VA-ordered slots
// 0x000e538c..; keep declaration order (vtable/layout pinned).

struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    enum Call {
        InvokeMetaMethod = 0
    };

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObjectData {
public:
    void *vptr;
    QObject *parent;
    uint8_t pad[0x10];
    QMetaObject *metaObject; // +0x18
};

class QObject {
public:
    // Stock Qt4 vtable head (_ZTV8Keyboard/_ZTV10DrawWidget, 264B
    // .rodata): slot0 metaObject, slot1 qt_metacast, slot2
    // qt_metacall, slot3 D1, slot4 D0. Declaring only ~QObject put
    // D1/D0 in slots 0/1 and dropped the first three slots.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04
};

class QWidget : public QObject {
public:
    bool close();
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
};

enum Table_Diaplay_Mode {
    MODE_DIGITAL = 0,
    MODE_UPPER = 1,
    MODE_LOWER = 2,
    MODE_SIGN = 3
};

namespace Ui {
class Keyboard;
}

class QToolButton;

// Canonical Keyboard layout, cross-checked with ff_batch11_kb_temp.cpp
// (full member list there; this TU's stub QDialog base is 8B, so
// bytes 0x08..0x13 stay pad and ui lands at +0x14 as in the real Qt
// hierarchy):
//   +0x14 Ui::Keyboard *ui  (ui->lineEdit there)
//   +0x18 m_mode            (m_displayMode there; enum values/stores here)
//   +0x1c m_specialPage     (declared there, no accessor in either TU)
//   +0x20 m_letterBtns[26]  (slot_click_btn_file compares sender())
//   +0x88 m_specialBtns[9]  (slot_special_clicked compares sender())
//   +0xac m_text            (on_toolButton_del_pressed edits it)
//   +0xb0.. tail names/offsets carried over verbatim from
//   ff_batch11_kb_temp.cpp (still opaque where that TU has no evidence;
//   m_hidePasswd is the evidenced name). None of the tail members are
//   accessed by this TU; declaring them keeps sizeof/offsets canonical
//   without touching any defined function's codegen.
class Keyboard : public QDialog {
public:
    uint8_t pad0[0xc];
    Ui::Keyboard *ui;           // +0x14
    Table_Diaplay_Mode m_mode;  // +0x18
    int m_specialPage;          // +0x1c
    QToolButton *m_letterBtns[26];  // +0x20
    QToolButton *m_specialBtns[9];  // +0x88
    QString m_text;             // +0xac
    QString m_unkB0;            // +0xb0 (kb_temp: ctor QString arg)
    uint32_t m_unkB4;           // +0xb4 (kb_temp: zero-init in ctor)
    bool m_unkB8;               // +0xb8 (kb_temp: zero-init in ctor)
    bool m_hidePasswd;          // +0xb9
    bool m_unkBa;               // +0xba (kb_temp: toggled with m_hidePasswd)
    bool m_unkBb;               // +0xbb (kb_temp: ctor bool arg)
    bool m_unkBc;               // +0xbc (kb_temp: ctor bool arg)
    uint8_t pad_bd[3];          // +0xbd
    int m_unkC0;                // +0xc0 (kb_temp: ctor int arg)
    int m_unkC4;                // +0xc4 (kb_temp: ctor int arg)

    static const QMetaObject staticMetaObject;

    void displayMode(Table_Diaplay_Mode mode);
    void on_toolButton_del_pressed();

    void on_digital_pressed();
    void on_letter_pressed();
    void on_sign_pressed();
    void on_toolButton_cap_pressed();
    void on_back_clicked();
    void on_backNumber_clicked();
    void on_toolButton_del_number_clicked();
    void on_singNumber_clicked();
    void on_special_letter_clicked();
    void on_special_digital_clicked();
    void on_backSpecial_clicked();
    void on_specialDel_clicked();
    void on_back2_clicked();

    virtual const QMetaObject *metaObject() const;
    void sendData(QString _t1); // Qt signal 0 (qt_meta_data_Keyboard 0x3d9b44: 39 methods, 2 signals)
    __attribute__((noinline)) void backDialog(); // Qt signal 1
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x000e538c
// SYMBOL: _ZN8Keyboard18on_digital_pressedEv
void Keyboard::on_digital_pressed()
{
    m_mode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e5394
// SYMBOL: _ZN8Keyboard17on_letter_pressedEv
void Keyboard::on_letter_pressed()
{
    m_mode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e539c
// SYMBOL: _ZN8Keyboard15on_sign_pressedEv
void Keyboard::on_sign_pressed()
{
    m_mode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e53a4
// SYMBOL: _ZN8Keyboard25on_toolButton_cap_pressedEv
void Keyboard::on_toolButton_cap_pressed()
{
    if (m_mode == MODE_LOWER) {
        m_mode = MODE_UPPER;
        displayMode(MODE_UPPER);
    } else if (m_mode == MODE_UPPER) {
        m_mode = MODE_LOWER;
        displayMode(MODE_LOWER);
    }
}

// ADDRESS: FIRMWAREEXE 0x000e5484
// SYMBOL: _ZN8Keyboard15on_back_clickedEv
void Keyboard::on_back_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56c0
// SYMBOL: _ZN8Keyboard21on_backNumber_clickedEv
void Keyboard::on_backNumber_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56d4
// SYMBOL: _ZN8Keyboard32on_toolButton_del_number_clickedEv
void Keyboard::on_toolButton_del_number_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e56d8
// SYMBOL: _ZN8Keyboard21on_singNumber_clickedEv
void Keyboard::on_singNumber_clicked()
{
    m_mode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e56e0
// SYMBOL: _ZN8Keyboard25on_special_letter_clickedEv
void Keyboard::on_special_letter_clicked()
{
    m_mode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e56e8
// SYMBOL: _ZN8Keyboard26on_special_digital_clickedEv
void Keyboard::on_special_digital_clicked()
{
    m_mode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e56f0
// SYMBOL: _ZN8Keyboard22on_backSpecial_clickedEv
void Keyboard::on_backSpecial_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e5704
// SYMBOL: _ZN8Keyboard21on_specialDel_clickedEv
void Keyboard::on_specialDel_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e5844
// SYMBOL: _ZN8Keyboard16on_back2_clickedEv
void Keyboard::on_back2_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x0026a288
// SYMBOL: _ZNK8Keyboard10metaObjectEv
const QMetaObject *Keyboard::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026a420
// SYMBOL: _ZN8Keyboard8sendDataE7QString
void Keyboard::sendData(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a440
// SYMBOL: _ZN8Keyboard10backDialogEv
void Keyboard::backDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a47c
// SYMBOL: _ZN8Keyboard11qt_metacallEN11QMetaObject4CallEiPPv
int Keyboard::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 39)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 39;
    }
    return _id;
}
