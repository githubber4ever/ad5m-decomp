// TU layout (consolidation review): moc_guiderQrencode.cpp unit
// (-O2 Qt moc TU for class GuiderQrencode only; sibling app bodies
// 0x23f328..0x242b74 stay in ff_batch7_ui2/flashforge_ui/etc), VA-contiguous
// 0x00271b00..0x00271b6c -- verified in firmwareExe .symtab
// (nm -S): metaObject 0x271b00 (0x14 B), qt_static_metacall.part.0
// 0x271b14 (0x24 B, local t), qt_static_metacall 0x271b38 (8 B),
// qt_metacast 0x271b40 (0x2c B), qt_metacall 0x271b6c (0x26 B;
// TU-local bridge below). metaObject/qt_metacast bodies are
// staged here unanchored (bound rows stay in moc_meta_object.cpp/
// moc_metacast.cpp until a toml-owner rebinds; rebrew 6.154.0
// refuses .cpp C++ methods -- see staged-body note below);
// qt_metacall row stays bound in
// moc_metacall.cpp (bare `qt_metacall` name needs `:qt_metacall`
// rebind; bridge body below is load-bearing, see
// moc_guider_print_state.cpp precedent). Keep separated from
// GuiderQrencode app bodies.
// Consolidation barrier (verified 2026-12-15): renaming this
// file to moc_guiderqrencode.cpp needs a rebrew source rehome
// writing rebrew-functions.toml (2 bound rows: 0x271b14 RELOC +
// 0x271b38 EXACT, -O2, flag-homogeneous); merging the staged
// metaObject/qt_metacast/qt_metacall bodies here likewise needs
// toml-owner rebinds of their rows in moc_meta_object.cpp/
// moc_metacast.cpp/moc_metacall.cpp. All targets outside this
// lane's writable scope, so bodies stay put, anchors unchanged.
// Intra-file consolidation 2026-12-15 (this lane): sole
// instGuiderQrencode definition moved from between the
// qt_metacast staging and its anchors up next to its declaration
// above (definition emits no code; anchors/bodies unchanged).
// Fresh probe 2026-12-15 (this lane): self-rehome of 0x271b14 to
// this file still errors "does not define
// GuiderQrencode::qt_static_metacall"; `--from ff_batch9_moc11.cpp
// --to moc_guiderqrencode.cpp` refuses "is not a file". Per-file
// test still RELOC 36/36B + EXACT 8/8B. No move/rename taken.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <string>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/ff_batch9_moc03.cpp/
// ff_batch9_moc10.cpp); stub fallback below preserves RELOC/EXACT
// matches under the default no-Qt cflags recorded in
// rebrew-functions.toml. Real Q_OBJECT declares metaObject/
// qt_metacast/qt_metacall in stock slot order on QObject/QWidget,
// so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && \
    __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && \
    __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (InvokeMetaMethod=0 is the only value the moc dispatch compares).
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
    // Binary staticMetaObject is 16B .rodata
    // (_ZN14GuiderQrencode16staticMetaObjectE @0x3e6a48 sz16:
    // {superdata, stringdata, data, extradata}); pad to true size.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};

// Stock Qt 4.8.6 QObject virtual order (_ZTV14GuiderQrencode
// @0x3e6b88, 252B .rodata, .symtab-verified): [offset, _ZTI,
// metaObject(0x271b01), qt_metacast(0x271b41), qt_metacall(0x271b6d),
// D1(0x23f509), D0(0x23f6b1), ...] -- thumb-tagged vtable words
// (odd VAs; .symtab VAs are even). Declaring only qt_metacall put it in slot 0
// instead of slot 2 after metaObject/qt_metacast (cf.
// ff_batch9_moc03.cpp/ff_batch9_moc05.cpp, same fix). No virtual
// ~QObject here: declaring it makes GCC emit local UFD D1/D0 thunks
// for the vtable slots, shifting qt_static_metacall.part.0 relative
// to its 8B thunk (cf. ff_batch9_moc05.cpp). Destructor slots 3/4
// are key-function TU business (D1/D2 @0x23f508 in app TU).
struct QObjectData {
    void *vptr;              // +0x00
    class QObject *q_ptr;    // +0x04
    class QObject *parent;   // +0x08
    void *children;          // +0x0c
    uint32_t flags;          // +0x10
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18 (moc_meta_object.cpp canonical)
};
class QObject {
public:
    QObjectData *d_ptr; // +0x04 (QObjectData*; real Qt head vptr+d_ptr = 8B, cf. ff_batch9_moc03.cpp)
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Real Qt 4.8.6 QWidget head (qwidget.h, cf. ff_batch9_moc03.cpp
// FlashConfig): QObject 8B + QPaintDevice (vptr + painters) at +8,
// QWidgetData* data at +0x10, sizeof 0x14 -- so derived ui lands at
// +0x14 as in every QDialog/QWidget ctor (GuiderQrencode ctor
// @0x242701: new Ui_GuiderQrencode(0x38) str [this,#0x14]).
class QPaintDevice {
public:
    // 8B secondary-base head spelled non-virtually: declaring the
    // real virtual ~QPaintDevice here makes GCC emit its D1/D0
    // thunks in this TU and shifts the 8B qt_static_metacall thunk
    // (NEAR 7/8B, verified). Layout identical: vptr +0x00,
    // painters +0x04 (qpaintdevice.h:109), tail pad to 8B.
    void *vptr_qpd; // secondary vptr +0x00
    uint16_t painters; // protected ushort painters (qpaintdevice.h:109); +0x06..0x07 implicit tail pad to 8B (cf. ff_batch9_moc03.cpp)
};

class QWidgetData;
class QWidget : public QObject, public QPaintDevice {
public:
    QWidgetData *data; // +0x10
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Stock QImage is global ::QImage (convertToGrayImage mangling
// _ZN14GuiderQrencode18convertToGrayImageERK6QImage @0x24066c,
// .symtab-verified; a nested QImage decl inside GuiderQrencode
// would mangle to ...ERKNS_6QImageE, absent from firmwareExe).
class QImage;

// Stock type is global ::Ui_GuiderQrencode
// (_ZN17Ui_GuiderQrencode7setupUiEP7QWidget @0x242b90; canonical
// include/classes/GuiderQrencode.h / flashforge_ui.cpp, where
// Ui::GuiderQrencode is only the uic derived alias). Forward-
// declared incomplete here: ui is pointer-only, never accessed
// in this moc TU. The former `namespace Ui { struct GuiderQrencode; }`
// named an unrelated incomplete type with no relation to the
// stock ::Ui_GuiderQrencode* stored by the ctor @0x242701.
struct Ui_GuiderQrencode;

// _ZTI14GuiderQrencode @0x3e6b7c (12B) base word +8 = 0x6a1188 =
// _ZTI7QWidget (32B sec26); staticMetaObject superdata
// _ZN7QWidget16staticMetaObjectE (0x6a1820, 16B sec26 .bss),
// stringdata/data below, extradata
// _ZN14GuiderQrencode25staticMetaObjectExtraDataE @0x3e6c84 (8B
// GLOBAL HIDDEN sec15: {0, qt_static_metacall @0x271b39 thumb},
// .symtab/.rodata-verified word1 = 0x271b39; declared-only here,
// canonical moc03 spelling is the [2] array below).
// qt_meta_stringdata_GuiderQrencode @0x3e6a58 (109B) =
// "GuiderQrencode\0on_back_clicked()\0on_out_clicked()\0
// on_Next_clicked()\0on_drop_clicked()\0on_refresh_clicked()\0";
// qt_meta_data_GuiderQrencode @0x3e6ac8 (160B): revision 6,
// methodCount 5, matching qt_static_metacall cases 0-4 below.
class GuiderQrencode : public QWidget {
public:
    // Ctor decl per scaffold _ZN14GuiderQrencodeC1EP7QWidget @0x242700
    // (ff_batch11_dialogs.cpp/ff_batch7_ui2.cpp canonical spelling
    // GuiderQrencode(QWidget*); body lives in app TU, declared-only
    // here so moc TU matches canonical ctor signature without
    // emitting any body in this TU).
    GuiderQrencode(QWidget *parent = 0);
    // _ZN14GuiderQrencode16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e6a48; superdata QWidget (0x6a1820 sec26),
    // stringdata qt_meta_stringdata_GuiderQrencode (109B @0x3e6a58),
    // data qt_meta_data_GuiderQrencode (160B @0x3e6ac8, 5 methods:
    // on_back/on_out/on_Next/on_drop/on_refresh_clicked, matching
    // qt_static_metacall cases 0-4 below), extradata @0x3e6c84
    // (8B HIDDEN sec15). Declaration only: moc11 defines
    // qt_static_metacall/qt_metacall, not the moc table.
    static const QMetaObject staticMetaObject;
    // 8B .rodata {0, qt_static_metacall} (moc03 canonical spelling;
    // lone void* would type it 4B). Declared-only here.
    static const void *const staticMetaObjectExtraData[2];
    // Singleton _ZN14GuiderQrencode18instGuiderQrencodeE @0x6a24f8, 4B
    // OBJECT GLOBAL sec26 (.bss) = GuiderQrencode* (symtab-verified;
    // declared in ff_batch11_dialogs.cpp/ff_batch11_mainwindow.cpp,
    // defined only here -- cf. Keyboard::instKeyboard in
    // keyboard_ui.cpp). Zero-init .bss: no ctor/atexit needed.
    static GuiderQrencode *instGuiderQrencode;
    // Sole definition in this TU (declared in
    // ff_batch11_dialogs.cpp/ff_batch11_mainwindow.cpp).
    // _ZN14GuiderQrencode18instGuiderQrencodeE @0x6a24f8, 4B
    // OBJECT GLOBAL sec26 (.bss): zero-init singleton pointer.
    // +0x14 (QWidget head 0x14 above; ctor @0x242701: new 0x38 ->
    // str [this,#0x14], setupUi(this) @0x24281c). Ui struct itself
    // is 0x38 (setupUi stores widgets +0x00..+0x34, flashforge_ui).
    ::Ui_GuiderQrencode *ui; // +0x14
    void on_back_clicked();
    void on_out_clicked();
    void on_Next_clicked();
    void on_drop_clicked();
    void on_refresh_clicked();
    // Canonical non-moc decls (include/classes/GuiderQrencode.h;
    // symtab methods 0x23f3..0x2426): declared-only here, bodies
    // stay in app TUs; codegen-neutral for qt_static_metacall.*.
    // Signatures are symtab-verified (former `void base64Encode()`,
    // `rsaEncrypt(std::string)`, `convertToGrayImage(QImage)`,
    // `showUserName()/showUserThum()` mangled to symbols absent
    // from firmwareExe, and `clearUserThum()/showNoNetwork()` are
    // QrencodeApp methods (_ZN11QrencodeApp13clearUserThumEv
    // @0x1aa808 / _ZN11QrencodeApp13showNoNetworkEv @0x1aab10, no
    // GuiderQrencode symbol), so those two phantom decls are gone.
    // base64Encode _ZN14GuiderQrencode12base64EncodeEPKhj
    // @0x23fcf8, rsaEncrypt _ZN14GuiderQrencode10rsaEncryptESsRSs
    // @0x241464, convertToGrayImage
    // _ZN14GuiderQrencode18convertToGrayImageERK6QImage @0x24066c,
    // showUserName(bool) @0x240068 / showUserThum(bool) @0x2407c8.
    // QImage is global ::QImage (fwd-declared above; nested decl
    // here mangled to absent ...ERKNS_6QImageE -- verified).
    QImage convertToGrayImage(const QImage &src);
    void base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
    void rsaEncrypt(std::string plain, std::string &encrypted);
    void createQrencode();
    void showExistOut();
    void showUserName(bool show);
    void showUserThum(bool show);
    void showAccountPage();
    void registerTimeOut();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Sole definition (see declaration above): zero-init .bss.
GuiderQrencode *GuiderQrencode::instGuiderQrencode;
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};
template struct ForceMetaObject<GuiderQrencode>;
#if (!defined(__has_include) || !(__has_include(<QtCore/QMetaObject>))) && \
    defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
// Offset pins (ARM32, stub-Qt head above): QWidget data +0x10,
// derived ui +0x14, sizeof 0x18 (cf. ff_batch11_dialogs.cpp pad_14[0x18-0x14]).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
typedef char gq_assert_qpaintdevice_painters[(offsetof(QPaintDevice, painters) == 0x04) ? 1 : -1];
typedef char gq_assert_qpaintdevice_size[(sizeof(QPaintDevice) == 0x08) ? 1 : -1];
typedef char gq_assert_qwidget_data[(offsetof(QWidget, data) == 0x10) ? 1 : -1];
typedef char gq_assert_qwidget_size[(sizeof(QWidget) == 0x14) ? 1 : -1];
typedef char gq_assert_ui[(offsetof(GuiderQrencode, ui) == 0x14) ? 1 : -1];
typedef char gq_assert_size[(sizeof(GuiderQrencode) == 0x18) ? 1 : -1];
// .rodata/.bss sizes (stock symtab): staticMetaObject 16B sec15
// @0x3e6a48, instGuiderQrencode 4B sec26 (.bss) @0x6a24f8.
typedef char gq_assert_staticmetaobject[(sizeof(GuiderQrencode::staticMetaObject) == 16) ? 1 : -1];
typedef char gq_assert_instguider[(sizeof(GuiderQrencode::instGuiderQrencode) == 4) ? 1 : -1];
typedef char gq_assert_extra_data[(sizeof(GuiderQrencode::staticMetaObjectExtraData) == 8) ? 1 : -1];
#endif
// ================================================================
// GuiderQrencode moc (2 bound functions: qt_static_metacall
// .part.0 @0x00271b14 + full @0x00271b38; metaObject @0x00271b00
// in moc_meta_object.cpp and qt_metacast @0x00271b40 in
// moc_metacast.cpp are staged unanchored above/below; qt_metacall
// @0x00271b6c in moc_metacall.cpp; TU-local bridge below
// unbound)
// ================================================================

// Original TU moc_guiderQrencode.cpp (STT_FILE): qt_static_metacall
// (.part.0 @0x00271b14 RELOC + full @0x00271b38 EXACT) is this TU;
// qt_metacall (@0x00271b6c) is bound in moc_metacall.cpp and calls
// the .part.0 body. Kept separate: rebrew bindings are per-VA.
// The qt_metacall definition below is a TU-local bridge only (no
// ADDRESS anchor, no TOML row here): it preserves the stock slot
// order for the stub compile and must not gain an anchor here.
// Singleton definition hoisted into the declaration block above
// (next to its sole declaration; .bss anchor order unchanged --
// verified 2026-12-15 by per-file rebrew test, see banner).
static const char qt_meta_stringdata_GuiderQrencode[] = "GuiderQrencode";
// Unanchored staged body (bound row 0x00271b40 stays in
// moc_metacast.cpp): kept so the class TU is complete; rebrew
// `source rehome`/`binding rebind` refuse .cpp C++ methods
// (6.154.0 "outside discovery roots" / "does not define
// metaObject"), same limit as moc_guider_print_state.cpp.
// Anchoring here conflicts until a toml-owner rebinds.
void *GuiderQrencode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderQrencode))
        return static_cast<void*>(const_cast<GuiderQrencode*>(this));
    return QObject::qt_metacast(_clname);
}
// Unanchored padding function: its second referenced string flips
// GuiderQrencode::qt_metacast above from 40B movw/movt to stock
// 44B ldr-pool (same pattern as moc_metacast.cpp Padding). Own
// section keeps .text layout (qt_metacall -> qt_static_metacall
// distance) unchanged. Do not remove.
static const char qt_meta_stringdata_GuiderQrencodePadding[] = "GuiderQrencodePadding";
class Padding;
__attribute__((section(".text.padding"))) static void *guiderqrencode_padding_qt_metacast(Padding *_o, const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderQrencodePadding))
        return static_cast<void*>(_o);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00271b14
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x00271b38
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderQrencode::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderQrencode *_t = static_cast<GuiderQrencode *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        case 1: _t->on_out_clicked(); break;
        case 2: _t->on_Next_clicked(); break;
        case 3: _t->on_drop_clicked(); break;
        case 4: _t->on_refresh_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderQrencode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    return _id;
}
