// moc_guiderPrintState.cpp: GuiderPrintState meta-object TU (qt_static_metacall +
// qt_metacall for on_home_clicked/on_again_clicked). Renamed from
// ff_batch9_moc01.cpp; code unchanged. Original .symtab: .part.0 @0x26d79c
// (16B, LOCAL) + HIDDEN wrapper @0x26d7ac (8B); qt_metacall @0x26d7e0 is
// anchored in ff_batch9_moc_metacall.cpp (sibling anchor, not duplicated here).
// Consolidation verdict (verified): already the class-owned moc unit;
// the unanchored qt_metacall body below duplicates the anchored copy in
// moc_metacast.cpp (out of scope, -O2 -ffunction-sections cflags) —
// removing it here or rehoming needs moc_metacast.cpp in scope, so keep
// as-is. Sibling moc20 (GuiderFilament) likewise stays separate.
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

class GuiderPrintState : public QDialog {
public:
    // Layout (no member accessed in this TU): ff_batch7_ui.cpp
    // canonical GuiderPrintState has UiGuiderPrintState *ui @+0x14
    // and setLabelText loads ui+0x14; stock new(24) in
    // MainWindow::guiderPrintResult @0x449e0. Stub QDialog chain
    // here is vptr-only, so no member is declared (would shift
    // nothing; kept declaration-free to preserve IPA clone shape).
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d79c
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d7ac
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderPrintState::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderPrintState *_t = static_cast<GuiderPrintState *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        case 1: _t->on_again_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderPrintState::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
