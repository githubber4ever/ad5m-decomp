struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class DrawWidget : public QDialog {
public:
    void on_close_clicked();
    void on_xInc_clicked();
    void on_xDec_clicked();
    void on_set_clicked();
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271ba8
// ADDRESS: FIRMWAREEXE 0x00271bdc
void DrawWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DrawWidget *_t = static_cast<DrawWidget *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_xInc_clicked(); break;
        case 2: _t->on_xDec_clicked(); break;
        case 3: _t->on_set_clicked(); break;
        case 4: _t->on_xLeft_clicked(); break;
        case 5: _t->on_xRight_clicked(); break;
        case 6: _t->on_yUp_clicked(); break;
        case 7: _t->on_yDown_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
// DrawWidget::qt_metacall (0x00271c10) is defined in moc_metacall.cpp and
// chains to QObject::qt_metacall; do not redefine it here (duplicate symbol,
// and QDialog::qt_metacall does not match the bound VA's call target).
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
