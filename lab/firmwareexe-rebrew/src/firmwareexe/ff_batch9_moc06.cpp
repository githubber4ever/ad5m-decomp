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

class DelayDialog : public QDialog {
public:
    // Ui pointer at +0x14 per ff_batch7_ui.cpp DelayDialog (ui->label_0c
    // in setLabelText 0x0018b8b0); moc bodies below touch no members,
    // so the explicit slot does not change their codegen. Declaration
    // only: member/dtor types must not define a new layout here.
    void *ui; // +0x14 in full hierarchy (ff_batch7_ui.cpp UiLabel8 *ui)
    // moc slot order per qt_meta_data_DelayDialog (0x3e064c, 3 methods)
    // and qt_static_metacall disasm (0x26d334):
    // _id 0 -> on_close_clicked, 1 -> on_confirm_clicked, 2 -> slot_delay.
    void on_close_clicked();
    void on_confirm_clicked();
    void slot_delay();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d334
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d34c
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void DelayDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DelayDialog *_t = static_cast<DelayDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        case 2: _t->slot_delay(); break;
        default: ;
        }
    }
    (void)_a;
}

// Unanchored caller (cf. ff_batch9_moc02.cpp Filament): GCC 4.9.4 only
// partial-inlines qt_static_metacall into .part.0 (24B) + 8B wrapper
// when a same-TU qt_metacall calls it; declaration-only left a single
// 26B body (EXTRACT_ERROR/SIZE_MISMATCH). Stock dispatcher anchor
// 0x0026d380 stays in moc_metacall.cpp; no ADDRESS anchor here.
int DelayDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
