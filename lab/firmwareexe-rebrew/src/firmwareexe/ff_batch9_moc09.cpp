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
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): planner
// maps moc_license.cpp->moc_license.cpp (5 matched, 2 bound
// here, -O2); rehome 0x26d908 to moc_license.cpp errors "is
// not a file" (destination not writable here), so no rename;
// 2 anchors VA-ordered, per-file test 1 RELOC + 1 EXACT.
// LIBRARY audit 2026-12-15 (lane-9, rebrew 6.154.0, --dry-run):
// match-lib (-O2) reproduced both rows (30B RELOC + 8B EXACT) as
// bound FUNCTION -- moc output is first-party, never LIBRARY.
// Per-file test (--no-promote) still 1 RELOC + 1 EXACT.
// Consolidation recheck 2026-12-15 (lane-9, rebrew 6.154.0):
// planner moc_license.cpp->moc_license.cpp 5 matched/2 movable/
// 3 home (moc_meta_object/moc_metacast/moc_metacall), all -O2,
// 0 conflicts. Live rehome (--dry-run) 0x0026d908 to this file
// still errors "does not define License::qt_static_metacall";
// moc_license.cpp + sibling moc holders outside writable scope.
// Keep moc fragment separated per ownership (not merged with
// moc08/moc10); 2 anchors VA-ordered, 1 RELOC + 1 EXACT. No move.
// Consolidation 2026-12-15 (lane-9b): live rehome (--dry-run)
// 0x26d95c (License::qt_metacall, bound in moc_metacall.cpp) to
// this file now succeeds (changed=true), exposing that this TU's
// unanchored out-of-line qt_metacall diverged from the bound body
// (direct qt_static_metacall call vs builtin_expect+part0 shim).
// Aligned tail to bound moc_metacall.cpp/moc10 shape: free
// qt_static_metacall_part0 shim + builtin_expect dispatch;
// objdump proves .part.0 (30B) + full (8B) anchors byte-identical,
// per-file test still 1 RELOC + 1 EXACT. No VA/binding moved
// (rehome itself writes toml + moc_metacall.cpp, both out of
// writable scope); duplicate definition consolidated in-file.
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc02/moc03/moc10 in this batch); stub
// fallback below preserves RELOC/EXACT matches under the default
// no-Qt cflags recorded in rebrew-functions.toml. Real Q_OBJECT
// declares metaObject/qt_metacast/qt_metacall in stock slot order on
// QObject/QWidget/QDialog (qobjectdefs.h), so stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QFile>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QFile>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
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
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (moc02/moc03/moc10 stubs; was InvokeMetaMethod-only here).
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    const QMetaObject *superdata;   // +0x00 (16B total, qobjectdefs.h)
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extradata;          // +0x0c
};

class QObject {
public:
    // Real Qt 4.8.6 QObject: vptr +0x00, QScopedPointer<QObjectData>
    // d_ptr +0x04 (qobject.h; 4B ptr-sized wrapper, same offset/size
    // as the former void* spelling; moc10 canonical form).
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
    // Stock slot order per _ZTV7License @0x3e18d8 (264B .rodata):
    // slot0 metaObject (_ZNK7License10metaObjectEv), slot1
    // qt_metacast (_ZN7License11qt_metacastEPKc), slot2 qt_metacall,
    // slot3/4 D1/D0 (_ZN7LicenseD1Ev/D0Ev). ~QObject after qt_metacall
    // is load-bearing (moc10 note): without it D1 lands at the wrong
    // slot. Prior stub declared qt_metacall alone, emitting a 12B
    // vtable with qt_metacall at slot 0.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

// Qt 4.8.6 qpaintdevice.h: QPaintDevice is QWidget's second base
// (qwidget.h:150); vptr +0x08, ushort painters +0x0c. Declared-only.
// Canonical per ff_batch9_moc10.cpp: paintEngine() returns
// QPaintEngine* (was void*; same 4B slot, decl-only) and metric()
// is the third QPaintDevice virtual after paintEngine (stock
// _ZTV7License secondary vtable slot @+0xec area / QWidget::metric
// slot44 in _ZTV7License; missing here made the stub secondary
// vtable one slot short of the 24B stock shape).
class QPaintEngine;
class QPaintDevice {
public:
    enum PaintDeviceMetric { };
    virtual ~QPaintDevice();
    virtual int devType() const;
    virtual QPaintEngine *paintEngine() const;
    virtual int metric(PaintDeviceMetric metric) const;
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

class QWidgetData;
class QWidget : public QObject, public QPaintDevice {
public:
    QWidgetData *data; // +0x10 (qwidget.h; last QWidget member)
    virtual ~QWidget();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual ~QDialog();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

namespace Ui { class License; }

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
    // Ordinary member (not a Qt slot: SMO methodCount=4 above is
    // the four slots): _ZN7License10initWidgetEv @0x00199418 (180B,
    // include/classes/License.h), body owned by ff_batch11_dialogs.cpp
    // (canonical License decl there/ff_batch7_ui2.cpp). Declared-only
    // here so this TU's License spelling matches siblings; moc bodies
    // below touch no member, codegen unchanged.
    void initWidget();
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
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} sec15 @0x3e19e0 GLOBAL HIDDEN (SMO word3); cf. include/classes/License.h
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Offset pins (License ctor @0x1994cc: ui+0x14, QFile m_file+0x18;
// ff_batch7_ui2.cpp on_close_clicked @0x199234: m_flag+0x20/m_closed
// +0x21/m_canClose+0x22). typedef-char form, cf. moc10: TU default
// cflags lack -std=gnu++11, so static_assert is unavailable.
typedef char License_ui_at_0x14[__builtin_offsetof(License, ui) == 0x14 ? 1 : -1];
typedef char License_m_file_at_0x18[__builtin_offsetof(License, m_file) == 0x18 ? 1 : -1];
typedef char License_m_flag_at_0x20[__builtin_offsetof(License, m_flag) == 0x20 ? 1 : -1];
typedef char License_m_closed_at_0x21[__builtin_offsetof(License, m_closed) == 0x21 ? 1 : -1];
typedef char License_m_canClose_at_0x22[__builtin_offsetof(License, m_canClose) == 0x22 ? 1 : -1];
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
// License::qt_metacall (VA 0x0026d95c) is bound in moc_metacall.cpp; its
// body there dispatches via qt_static_metacall_part0(this, _id). Keep the
// same free shim here (moc10 SetFanDialog pattern) so this TU's caller
// drives the .part.0 split of qt_static_metacall without duplicating a
// divergent out-of-line qt_metacall definition.
void qt_static_metacall_part0(QObject *_o, int _id)
{
    License::qt_static_metacall(_o, QMetaObject::InvokeMetaMethod, _id, 0);
}
int License::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (__builtin_expect(_id < 4, 1))
            qt_static_metacall_part0(this, _id);
        _id -= 4;
    }
    return _id;
}
