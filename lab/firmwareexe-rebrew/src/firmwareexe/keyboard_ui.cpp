#include <stdint.h>
#include <string.h>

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
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04
};

class QWidget : public QObject {
public:
    bool close();
};

class QDialog : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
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

// Canonical Keyboard head, cross-checked with ff_batch11_kb_temp.cpp:
//   +0x14 Ui::Keyboard *ui  (ui->lineEdit there; stub QDialog base is 8B,
//                            so bytes 0x08..0x13 stay pad, ui lands at +0x14)
//   +0x18 m_mode            (m_unk18 at +0x18 there; enum values/stores here)
// Later members (m_specialPage +0x1c, letter/special buttons, m_text,
// m_hidePasswd) are not accessed by this TU, so they stay undeclared here.
class Keyboard : public QDialog {
public:
    uint8_t pad0[0xc];
    Ui::Keyboard *ui;           // +0x14
    Table_Diaplay_Mode m_mode;  // +0x18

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

    const QMetaObject *metaObject() const;
    void sendData(QString _t1);
    __attribute__((noinline)) void backDialog();
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x000e538c
void Keyboard::on_digital_pressed()
{
    m_mode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e5394
void Keyboard::on_letter_pressed()
{
    m_mode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e539c
void Keyboard::on_sign_pressed()
{
    m_mode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e53a4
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
void Keyboard::on_back_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56c0
void Keyboard::on_backNumber_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56d4
void Keyboard::on_toolButton_del_number_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e56d8
void Keyboard::on_singNumber_clicked()
{
    m_mode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e56e0
void Keyboard::on_special_letter_clicked()
{
    m_mode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e56e8
void Keyboard::on_special_digital_clicked()
{
    m_mode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e56f0
void Keyboard::on_backSpecial_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e5704
void Keyboard::on_specialDel_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e5844
void Keyboard::on_back2_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x0026a288
const QMetaObject *Keyboard::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026a420
void Keyboard::sendData(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a440
void Keyboard::backDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a47c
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
