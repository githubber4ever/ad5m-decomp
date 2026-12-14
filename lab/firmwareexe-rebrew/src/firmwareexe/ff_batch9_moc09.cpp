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

// Real-base-typed Qt 4.8.6 chain: moc10/ff_batch9_qwidget_thunks.cpp
// pattern, replacing this TU's opaque pad0. Stock evidence:
// _ZTI7License @0x3e18c8 base _ZTI7QDialog; sizeof(QDialog)==0x14
// (License ctor stores ui @+0x14, ff_batch11_dialogs.cpp), made of
// QObject(8B: vptr+d_ptr) + QPaintDevice secondary base (vptr @+0x08,
// ushort painters @+0x0c, qpaintdevice.h) + QWidget::data
// (QWidgetData* @+0x10, qwidget.h) overlapping that tail; QDialog
// adds no data members (qdialog.h). _ZTV7License @0x3e18d8 264B:
// primary slots 0-2 metaObject/qt_metacast/qt_metacall @0x26d8f4/
// 0x26d930/0x26d95c, D1/D0 @0x19924c/0x1993fc, then secondary
// QPaintDevice vptr (offset-to-top -8 @+0xec) with thunks
// _ZThn8_N7LicenseD1Ev/D0Ev. The moc bodies below touch no member,
// so retyping pad0->bases is layout-only; verified by rebrew test.
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;   // +0x00 (16B total, qobjectdefs.h)
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extradata;          // +0x0c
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

// Qt 4.8.6 qpaintdevice.h: QPaintDevice is QWidget's second base
// (qwidget.h:150); vptr +0x08, ushort painters +0x0c. Declared-only.
class QPaintDevice {
public:
    virtual ~QPaintDevice();
    virtual int devType() const;
    virtual void *paintEngine() const;
protected:
    unsigned short painters; // +0x0c
};

// Qt 4.8.6 qiodevice.h:66 QIODevice : QObject (no data members).
class QIODevice : public QObject {
public:
    QIODevice();
    ~QIODevice();
};

// QFile (Qt 4.8.6 QFile : QIODevice : QObject, 8B: vptr+d_ptr only).
// Canonical per ff_batch7_ui2.cpp License::m_file; typed member here
// replaces opaque uint8_t[8] at identical offset/size.
class QFile : public QIODevice {
public:
    QFile();
    ~QFile();
};

namespace Ui { class License; }

class QWidgetData;
class QWidget : public QObject, public QPaintDevice {
public:
    QWidgetData *data; // +0x10 (qwidget.h; last QWidget member)
    virtual ~QWidget();
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual ~QDialog();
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
    // Stock _ZTV7License slots 0-2 overrides (metaObject/qt_metacast);
    // declared so slot 2 stays qt_metacall (see QObject note above).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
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
    // Stock _ZN7License16staticMetaObjectE @0x3e17d0 (16B .rodata
    // GLOBAL OBJECT): {super _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8, stringdata _ZL26qt_meta_stringdata_License
    // @0x3e17e0 (78B), data _ZL20qt_meta_data_License @0x3e1830
    // (140B: header revision 6, methodCount 4, signalCount 0 -- all
    // four methods are slots, qt_static_metacall cases 0-3 in order),
    // extradata _ZN7License25staticMetaObjectExtraDataE @0x3e19e0}.
    // Declared only here (definition in the moc TU owning
    // License::metaObject), matching sibling moc TUs (moc10/moc19);
    // was undeclared, unlike Serial in ff_batch10_serial_qtlog.cpp.
    static const QMetaObject staticMetaObject;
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
