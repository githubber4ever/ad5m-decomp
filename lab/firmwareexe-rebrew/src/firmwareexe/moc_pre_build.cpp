// Qt 4.8.6 moc_preBuild.cpp — PreBuild::qt_static_metacall (recovered from staticMetaObject).

#include <QtCore/QObject>
#include <QtCore/QString>

// Canonical base chain per _ZTI8PreBuild @0x3d7918 -> _ZTI7QDialog
// (include/classes/PreBuild.h; staticMetaObject superdata
// _ZN7QDialog16staticMetaObjectE). Stub QDialog adds no members/
// virtuals here and this TU's only body is qt_static_metacall
// (static_cast + direct slot calls, indexed by _id), so the base
// fix cannot change its codegen; ui @+0x14 lives in sibling TUs.
class QWidget : public QObject {};
class QDialog : public QWidget {};

class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_print(QString _t1, bool _t2, int _t3);
    void sig_remove(QString _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 1, _a);
    }
    void sig_copy(QString _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 2, _a);
    }
    void sig_endUncompress() {
        QMetaObject::activate(this, &staticMetaObject, 3, 0);
    }
    void on_print_clicked();
    void on_close_clicked();
    void on_remove_clicked();
    void on_copy_clicked();
    void slot_usbRemove();
    void on_btnBoxLevel_clicked();
    void on_boxLevel_clicked();
    void initWidget();
    void on_down_clicked();
    void on_up_clicked();
    void doEndUncompress();
};

// ADDRESS: FIRMWAREEXE 0x00268a54
// SYMBOL: _ZN8PreBuild18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PreBuild::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        PreBuild *_t = static_cast<PreBuild *>(_o);
        switch (_id) {
        case 0: _t->sig_print((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3]))); break;
        case 1: _t->sig_remove((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->sig_copy((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->sig_endUncompress(); break;
        case 4: _t->on_print_clicked(); break;
        case 5: _t->on_close_clicked(); break;
        case 6: _t->on_remove_clicked(); break;
        case 7: _t->on_copy_clicked(); break;
        case 8: _t->slot_usbRemove(); break;
        case 9: _t->on_btnBoxLevel_clicked(); break;
        case 10: _t->on_boxLevel_clicked(); break;
        case 11: _t->initWidget(); break;
        case 12: _t->on_down_clicked(); break;
        case 13: _t->on_up_clicked(); break;
        case 14: _t->doEndUncompress(); break;
        default: ;
        }
    }
}
