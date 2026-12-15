// moc TU for FlashConfig (2 rows: 0x0026b54c .part.0 + 0x0026b564, -O2).
// FlashConfig ordinary methods live in ff_batch11_dialogs.cpp, dtors in
// ff_batch7_dtors.cpp/ff_batch9_qwidget_thunks.cpp.
// TU boundary (consolidation review, re-verified 2026-12-14):
// generated moc TU, already class-owned. Verified contiguous in firmwareExe .symtab
// (nm -S): metaObject 0x26b538 (0x14 B, moc_meta_object.cpp),
// qt_static_metacall.part.0 0x26b54c (0x18 B, local, here),
// qt_static_metacall 0x26b564 (8 B, here), qt_metacast 0x26b56c
// (0x2c B, moc_metacast.cpp), qt_metacall 0x26b598 (0x26 B,
// moc_metacall.cpp), then Language metaObject 0x26b5c0 (next moc
// TU). This TU owns only the static_metacall pair; the
// qt_metacall definition below duplicates moc_metacall.cpp's
// anchored body for slot-order codegen only (no ADDRESS anchor
// here, no toml row). Both rows share one -O2 flag set
// (-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft
// -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2, toml-verified).
// Re-probed 2026-12-14 (rebrew 6.154.0): `source rehome
// 0x26b538=<this file> --dry-run` refuses "does not define
// metaObject" (metaObject body lives in moc_meta_object.cpp);
// same for 0x26b56c/0x26b598 shapes there; short-name
// `:qt_static_metacall` dry-runs here (same-file), `:metaObject`
// still refuses (no body here). Rejoining the four moc rows
// into this TU needs rebinding those file= entries in
// rebrew-functions.toml via rehome (writes toml, never
// hand-edit; toml is outside this lane's writable scope), so
// all four rows stay split by moc-kind TU as in stock.
// Attribution: first-party moc output (not a Qt library template).
// Both rows bound here (0x0026b54c RELOC 24B, 0x0026b564 EXACT 8B)
// are kind="FUNCTION" in rebrew-functions.toml; Qt 4.8.6 headers
// are staged in build/upstream-libs/qt-4.8.6/include
// (third_party/qt v4.8.6) and Qt itself is DT_NEEDED, so no Qt
// library rows here.
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/ff_batch9_moc10.cpp);
// stub fallback below preserves RELOC/EXACT matches under the default
// no-Qt cflags recorded in rebrew-functions.toml. Real Q_OBJECT
// declares metaObject/qt_metacast/qt_metacall in stock slot order on
// QObject/QWidget, so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (cf. ff_batch9_moc02.cpp/ff_batch9_moc10.cpp stubs).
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
    // Binary staticMetaObject objects are 16B .rodata (e.g.
    // _ZN11FlashConfig16staticMetaObjectE @0x3dc000 sz16:
    // {superdata, stringdata, data, extradata}). This TU only
    // passes QMetaObject* around, so pad to the true size to
    // keep any future sizeof/array use honest; codegen-neutral.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};

// Stock Qt 4.8.6 QObject virtual order (_ZTV11FlashConfig @0x3dc0f8,
// 252B .rodata; _ZTV13ConfirmDialog @0x3d8658 is 264B QDialog vtable,
// same leading slot order):
// [offset, _ZTI, metaObject, qt_metacast, qt_metacall, D1, D0, ...].
// Declaring only qt_metacall put it in slot 0 (after implicit D1/D0)
// instead of slot 2 after metaObject/qt_metacast.
class QObject {
public:
    void *d_ptr; // +0x04 (QObjectData*; real Qt head is vptr+d_ptr = 8B)
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

class QPaintDevice {
public:
    uint16_t painters; // protected ushort painters (qpaintdevice.h:109)
    virtual ~QPaintDevice();
};

// Real Qt 4.8.6 QWidget head: QObject 8B + QPaintDevice 8B at +8 +
// QWidgetData *data at +0x10, sizeof 0x14 (cf. ff_batch9_qwidget_thunks.cpp
// stub, ui@+0x14 in every QDialog/QWidget-derived ctor). The earlier
// QObject-only stub was 8B, so FlashConfig's ui slot was misplaced
// even though this TU's metacall bodies touch no members.
class QWidget : public QObject, public QPaintDevice {
public:
    void *data; // +0x10 QWidgetData*
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

namespace Ui {
struct FlashConfig;
} // namespace Ui

// _ZTI11FlashConfig @0x3dc0e8: base _ZTI7QWidget (binary TI word2
// @0x6a1188 = _ZTI7QWidget VA; cf. ff_batch11_dialogs.cpp
// FlashConfig:public QWidget, Ui::FlashConfig* ui@+0x14). Was
// QDialog here; with the 0x14 QWidget head above, slot offsets and
// metacall codegen are unchanged (no member access in this TU).
// Tail per canonical include/classes/FlashConfig.h (ctor
// @0x18df04 136B alloc 0x20: m_cloudStatus@+0x18, m_flashClient@+0x1c;
// ff_batch11_dialogs.cpp FlashConfig canonical) - this TU touches
// no members, so spelling the full tail is codegen-neutral and
// keeps sizeof 0x20 honest in both stub and real-Qt builds.
class FlashClient; // sole use: m_flashClient pointer below (+0x1c)

class FlashConfig : public QWidget {
public:
    Ui::FlashConfig *ui; // +0x14 (ff_batch11_dialogs.cpp Ui::FlashConfig*)
    int m_cloudStatus;         // +0x18 (FlashConfig.h: word accesses
                               // ldr/str [this,#24] @0x122692/@0x122738,
                               // cmp #0/#1 -- not strb/ldrb bool)
    FlashClient *m_flashClient; // +0x1c (FlashConfig.h)
    void on_switchStatus_clicked();
    void printerNameChange();
    void setRegisterCode();
    static const QMetaObject staticMetaObject; // 16B .rodata @0x3dc000
    // _ZN11FlashConfig25staticMetaObjectExtraDataE @0x3dc1f4 8B HIDDEN
    // .rodata (SMO word3 extradata; Qt 4.8.6 moc extra-data block).
    // Real type is QMetaObjectExtraData {objects*, static_metacall}
    // (qobjectdefs.h, 8B on ARM32; binary words {0, qt_static_metacall
    // @0x26b565}); a lone `const void*` would type it 4B. Decl-only
    // here (definition lives in the moc TU), so this is size-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ILP32-only pins (LP64 hosts widen pointers; cf. scoped headers).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char FlashConfig_size_must_be_0x20[sizeof(FlashConfig) == 0x20 ? 1 : -1];
typedef char QMetaObject_size_must_be_0x10[sizeof(QMetaObject) == 0x10 ? 1 : -1];
typedef char FlashConfigExtraData_size_must_be_0x08[sizeof(FlashConfig::QMetaObjectExtraData) == 0x08 ? 1 : -1];
#endif
// ADDRESS: FIRMWAREEXE 0x0026b54c
// SYMBOL: _ZN11FlashConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b564
// SYMBOL: _ZN11FlashConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void FlashConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        FlashConfig *_t = static_cast<FlashConfig *>(_o);
        switch (_id) {
        case 0: _t->on_switchStatus_clicked(); break;
        case 1: _t->printerNameChange(); break;
        case 2: _t->setRegisterCode(); break;
        default: ;
        }
    }
    (void)_a;
}
// qt_metacall below: unanchored slot-order duplicate of moc_metacall.cpp
// (same shape as OrcaServer moc block in orca_server.cpp; no toml row here).
int FlashConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
