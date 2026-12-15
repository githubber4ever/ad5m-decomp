// TU layout: anchor-only moc_NetworkEth TU (consolidated 2026-12-14).
// Lane-13 recheck 2026-12-15 (rebrew 6.154.0): planner maps
// moc_networkEth.cpp->moc_network_eth.cpp (5 matched/6, 2
// movable 0x26aea8/0x26aeb8, all -O2, contiguous); live rehome
// 0x26aeb8 to this file still errors "does not define
// NetworkEth::qt_static_metacall" and destination
// moc_network_eth.cpp stays outside this lane's writable
// scope, so this single-anchor TU stays (EXACT 8B + RELOC
// .part.1 unchanged). See blockers below.
// Bound body lives in this TU (NetworkEth::qt_static_metacall
// @0x26aeb8 below, adjacent in .symtab to NetworkStatic moc
// @0x26b038 in ff_batch11_dialogs.cpp; .symtab order .part.1
// @0x26aea8 < qt_static_metacall @0x26aeb8 < qt_metacast @0x26aec0 <
// qt_metacall @0x26aeec). Kept as single-anchor TU because rebrew
// stored binding (file=, above) names 0x26aea8/0x26aeb8 to this file
// and per-row cflags are default -O2 (no -ffunction-sections, no Qt
// includes), unlike dialogs (-O2 -ffunction-sections + staged Qt) and
// moc_metacast (-ffunction-sections): rebrew test --va for 0x26aeb8
// from dialogs emits IPA-clone bytes, not the stock 8B.
// `source rehome` short-name form (0x26aeb8=<dialogs>:qt_static_metacall)
// dry-runs, but a real rehome writes rebrew-functions.toml -- outside
// this lane's writable scope -- and the two rows share one symbol
// (0x26aeb8 + .part.1) so they move together or not at all. Headline
// "refuses C++ methods" no longer holds for the short-name form.
// Removing this TU needs a toml-scoped rehome (both rows) + dialogs
// flag alignment reproducing EXACT 8B + .part.1 RELOC.
// Consolidation 2026-12-14: the unanchored duplicate copy of this
// qt_static_metacall in ff_batch11_dialogs.cpp was removed (under
// that TU's flags it does not reproduce 0x26aeb8); this TU now holds
// the single definition. No VA moved; bound EXACT/RELOC unchanged.
// Anchor + stub hierarchy below retain EXACT 8B + RELOC .part.1
// under default -O2 (no -ffunction-sections); this is now the single
// qt_static_metacall definition (the former dialogs duplicate was
// removed, see above -- it was verified NOT byte-identical under
// dialogs flags).
// Layout evidence: _ZTI10NetworkEth @0x3da920 (12B .rodata,
// base _ZTI7QDialog), _ZTV10NetworkEth @0x3da930 (264B .rodata:
// 57 primary slots + 8B secondary header + 5 QWidget-base entries)
// slots metaObject 0x26ae94 / qt_metacast 0x26aec0 / qt_metacall
// 0x26aeec / D1 0x10bdd8 / D0 0x10bf90; staticMetaObject
// _ZN10NetworkEth16staticMetaObjectE @0x3da860 (16B .rodata:
// super _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss), stringdata
// _ZL29qt_meta_stringdata_NetworkEth @0x3da870 (60B LOCAL .rodata),
// data _ZL23qt_meta_data_NetworkEth @0x3da8ac (100B LOCAL .rodata);
// header word4 methodCount=2, word13 signalCount=0; methods
// [0] changeConnectedStatus(), [1] on_switchEth_clicked() --
// stub switch below uses the same indices).
// Stub hierarchy declares metaObject/qt_metacast slots 0/1 before
// qt_metacall (slot 2), matching _ZTV10NetworkEth word order
// (metaObject 0x26ae94 / qt_metacast 0x26aec0 / qt_metacall
// 0x26aeec); verified EXACT 8B retained after alignment.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only; lane-13
// re-verified): zero LIBRARY rows bound here (2 FUNCTION rows:
// qt_static_metacall EXACT 8B + .part.1 RELOC 16B, first-party moc;
// Qt 4.8.6 weak instantiations stay sourceless LIBRARY elsewhere);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY with
// 0 no-row, libgcc.a 0, libc_nonshared.a absent from the Linaro tree
// so no result; upstream third_party sources uninitialized/empty)
// touch none of this TU's VAs. Do not hand-edit toml.
#include <stdint.h>
// Real Qt 4.8.6 headers when the caller supplies
// -I../../build/upstream-libs/qt-4.8.6/include (toml rows for this TU
// carry no include path, so the stub branch below stays the rebrew
// default); real QDialog is 0x14 and qt_static_metacall codegen is
// byte-identical (verified by direct arm-linux-gnueabi-g++ compile).
#if defined(__has_include) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtGui/QDialog>) && __has_include(<QtCore/QTimer>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QDialog>
#include <QtCore/QTimer>
#else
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
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_c);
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
#endif

static void _b9_seed(int c, int id) {}
// Stock Ui_NetworkEth is a top-level class (_ZN13Ui_NetworkEth7setupUiEP7QDialog
// @0x10c7a4, see ff_batch11_dialogs.cpp); the Ui::NetworkEth pointer below is
// the stub access spelling for this TU only (never dereferenced here, so
// naming its slots changes no codegen). Layout evidenced by setupUi stores
// str [ui,#off] @0x10c7a4.. and by connectedStyle @0x10b5b4 loading
// [this+0x14]->[ui,#0x10] for setText (connectStatus).
namespace Ui {
struct NetworkEth {
    void *heatWidget;     // +0x00 QWidget* "heatWidget"
    void *description;    // +0x04 QLabel* "description"
    void *title;          // +0x08 QPushButton* "title"
    void *label;          // +0x0c QLabel* "label"
    void *connectStatus;  // +0x10 QToolButton* "connectStatus"
    void *switchEth;      // +0x14 QToolButton* "switchEth"
};
} // namespace Ui
namespace UiNetworkEthLayoutCheck {
typedef char UiNetworkEth_connectStatus_at_0x10[__builtin_offsetof(Ui::NetworkEth, connectStatus) == 0x10 ? 1 : -1];
typedef char UiNetworkEth_switchEth_at_0x14[__builtin_offsetof(Ui::NetworkEth, switchEth) == 0x14 ? 1 : -1];
typedef char UiNetworkEth_size_0x18[(sizeof(Ui::NetworkEth) == 0x18) ? 1 : -1];
} // namespace UiNetworkEthLayoutCheck
class QTimer;
class NetworkEth : public QDialog {
public:
    // _ZN10NetworkEth16staticMetaObjectE @0x3da860 16B OBJECT GLOBAL
    // .rodata sec15; _ZN10NetworkEth25staticMetaObjectExtraDataE
    // @0x3daa38 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0,
    // qt_static_metacall @0x26aeb8} (SMO word3). Real Qt 4.8.6 type
    // is QMetaObjectExtraData {objects*, static_metacall} (8B ARM32,
    // cf. ff_batch9_moc03.cpp FlashConfig); Decl-only here.
    static const QMetaObject staticMetaObject;
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>)
// Real Qt 4.8.6: ::QMetaObjectExtraData (qobjectdefs.h, global, 8B
// {objects*, static_metacall}) -- same type as ff_batch11_dialogs.cpp
// NetworkEth. A nested struct here would shadow it with a distinct
// (if layout-identical) type in this branch only.
    static const ::QMetaObjectExtraData staticMetaObjectExtraData;
#else
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
#endif
    // Canonical head per dialogs NetworkEth (ui +0x14, timer +0x18);
    // stub base is vptr-only so pad keeps absolute offsets.
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    // real QDialog ends at +0x14: no pad before ui
#else
    uint8_t pad_00[0x14];
#endif
    Ui::NetworkEth *ui; // +0x14
    QTimer *m_timer;    // +0x18
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026aeb8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkEth::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkEth *_t = static_cast<NetworkEth *>(_o);
        switch (_id) {
        case 0: _t->changeConnectedStatus(); break;
        case 1: _t->on_switchEth_clicked(); break;
        default: ;
        }
    }
}
// IPA-load-bearing duplicate (bound copy in moc_metacast.cpp);
// removing collapses .part.1 split to size-mismatch.
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
