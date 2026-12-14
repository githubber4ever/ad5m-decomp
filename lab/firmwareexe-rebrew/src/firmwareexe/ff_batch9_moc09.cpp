// TU layout: moc_License.cpp fragment (License::qt_static_metacall
// .part.0 @0x0026d908 + full @0x0026d928, 30B+8B). Project-default
// -O2 flags (no per-row cflags in rebrew-functions.toml); sibling
// moc fragments ff_batch9_moc08/moc10 (MaintenanceDialog/SetFanDialog
// @0x0026df4c/@0x0026d998) are VA-adjacent but distinct moc units
// with distinct classes; keep separated per moc ownership.
// License::qt_metacall @0x0026d95c is bound in moc_metacall.cpp
// (kept unanchored here, see tail note); License body/canon layout
// live in ff_batch11_dialogs.cpp/ff_batch7_ui2.cpp.
// Live recheck 2026-12-14 (rebrew 6.154.0, --dry-run): rehome to
// self errors "does not define License::qt_static_metacall";
// anchors 0x0026d908 < 0x0026d928 strictly VA-ordered, project-
// default -O2. Distinct moc unit: not merged with moc08/moc10.
#include <stdint.h>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    void *d_ptr; // +4 (QObjectData*; ff_batch7_ui2.cpp QFile base)
    // Stock slot order per _ZTV7License @0x3e18d8 (264B .rodata):
    // slot0 metaObject (_ZNK7License10metaObjectEv), slot1
    // qt_metacast (_ZN7License11qt_metacastEPKc), slot2 qt_metacall,
    // slot3/4 D1/D0 (_ZN7LicenseD1Ev/D0Ev). Mirrors canonical head in
    // ff_batch10_serial_qtlog.cpp; prior stub declared qt_metacall
    // alone, emitting a 12B vtable with qt_metacall at slot 0.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

// QFile (Qt 4.8.6 QFile : QIODevice : QObject, 8B: vptr+d_ptr only).
// Canonical per ff_batch7_ui2.cpp License::m_file; typed member here
// replaces opaque uint8_t[8] at identical offset/size.
class QFile : public QObject {
public:
    QFile();
    ~QFile();
};

namespace Ui { class License; }

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class License : public QDialog {
public:
    // Canonical layout per ff_batch11_dialogs.cpp License (_ZTI7License
    // base _ZTI7QDialog): Ui::License *ui @+0x14, QFile m_file @+0x18,
    // bool m_flag @+0x20 (ff_batch7_ui2.cpp adds m_closed +0x21 /
    // m_canClose +0x22 from on_close_clicked @0x199234). Only the moc
    // dispatch below is defined in this TU, so the fields are spelled
    // here solely to pin the canonical offsets; no member is accessed.
    // Stub QDialog chain here is 8B (vptr+d_ptr) vs stock 0x14;
    // pad0 0x0c brings fields to canonical absolute offsets.
    // No member accessed in moc dispatch below.
    // Stock _ZTV7License slots 0-2 overrides (metaObject/qt_metacast);
    // declared so slot 2 stays qt_metacall (see QObject note above).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    uint8_t pad0[0x0c];
    Ui::License *ui; // +0x14 Ui::License* (ff_batch11_dialogs.cpp/ff_batch7_ui2.cpp)
    QFile m_file;    // +0x18 QFile (8B: vptr+d_ptr; _ZN5QFileC1Ev UND in
                     // .dynsym, no in-binary VA; 0x1994cc is _ZN7LicenseC1EP7QWidget)
    bool m_flag;    // +0x20
    bool m_closed;  // +0x21
    bool m_canClose; // +0x22
    void on_up_pressed();
    void on_down_pressed();
    void showLicenses();
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d908
// SYMBOL: _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d928
// SYMBOL: _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void License::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        License *_t = static_cast<License *>(_o);
        switch (_id) {
        case 0: _t->on_up_pressed(); break;
        case 1: _t->on_down_pressed(); break;
        case 2: _t->showLicenses(); break;
        case 3: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
// License::qt_metacall (VA 0x0026d95c) is bound in moc_metacall.cpp and
// intentionally carries no ADDRESS annotation here; the definition is kept
// because the caller in this TU drives the .part.0 split of qt_static_metacall.
int License::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}
