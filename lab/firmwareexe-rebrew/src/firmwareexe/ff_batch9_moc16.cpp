#include <stddef.h>
#include <stdint.h>

// TU layout: original moc_drawWidget.cpp (STT_FILE in firmwareExe;
// DWARF CU moc_drawWidget.cpp at 0x271b94, addr2line-verified).
// VA-contiguous cluster 0x00271b94..0x00271c38: metaObject
// (0x271b94, 20B), qt_static_metacall.part.1 (0x271ba8, 50B),
// wrapper (0x271bdc, 8B), qt_metacast (0x271be4, 44B),
// qt_metacall (0x271c10, 38B) -- .symtab VAs (even function starts).
// This file binds only the .part.1 + wrapper pair (both
// -O2 -std=gnu++11); qt_metacall below has no ADDRESS anchor here
// because its bound definition lives in moc_metacall.cpp
// (0x00271c10) -- this TU's copy is the key-function anchor that
// keeps metaObject declared first so GCC emits no vtable here and
// splits qt_static_metacall exactly as stock (removing it breaks
// .part.1 extraction). Do not merge with -O0 ffsdk/moc TUs.
// Consolidation re-verified 2026-12-13, re-verified 2026-12-14,
// re-verified lane-16 2026-12-14 (rebrew 6.154.0): qualified rehome
// still refuses ("does not define DrawWidget::qt_static_metacall"),
// but short-name dry-runs pass same-file (:qt_static_metacall no-op)
// and cross-file (0x271c10 moc_metacall.cpp -> this file :qt_metacall).
// Renaming to moc_drawWidget.cpp / folding 0x271c10 in still needs an
// actual rehome (writes rebrew-functions.toml) plus edits to
// moc_metacall.cpp -- both outside this lane's writable scope, and
// `binding rebind` still refuses .cpp targets (.c-only discovery).
// Bindings retained here until a toml-scoped lane rehomes them.
// Library-attribution audit 2026-12-14 lane-16, re-verified
// 2026-12-14 (lane-16 repeat): both bound rows here are FUNCTION
// (RELOC .part.1 50B + EXACT wrapper 8B), zero LIBRARY -- correct;
// DrawWidget moc symbols are first-party generated moc (stock
// moc_drawWidget.cpp), not Qt LIBRARY rows (Qt 4.8.6 LIBRARY weak
// symbols live sourceless in toml). qt_metacall @0x00271c10 stays
// bound in moc_metacall.cpp (no anchor here, key-function hop
// only). Whole-file test: 2/2 pass, re-verified 2026-12-15
// (this run, --no-promote). match-lib dry-runs re-verified
// 2026-12-15 (toml outside writable scope, --dry-run only):
// libstdc++.a 5 already-recorded LIBRARY (170B; note 0x5dbd0/
// 0x1f3370 std::ctype rows still mis-noted `Qt 4.8.6` in toml,
// actually libstdc++ 0073_ctype.o -- fix needs toml-owner
// --apply, see ff_batch11_mainwindow.cpp), libgcc.a 0 new,
// libc_nonshared.a 5 still-unmatched sourceless (96B, no toml
// row); upstream dry-runs zlib 29/-O3, libqrencode 32, librtmp
// 56, paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY, none
// touching this TU's VAs. Do not hand-edit toml.
// Lane-15 consolidation planner (tools/cpp_elf_import.py
// consolidate, this run): moc_drawWidget.cpp ->
// moc_draw_widget.cpp matched=5 movable=2 home=3 conflicts=[],
// dup-VAs=0. Movable = this TU's pair (0x271ba8/0x271bdc);
// home = metaObject (moc_meta_object.cpp), qt_metacast
// (moc_metacast.cpp), qt_metacall (moc_metacall.cpp,
// 0x271c10). Folding 0x271c10 in + renaming needs creating
// moc_draw_widget.cpp + rehome writes to rebrew-functions.toml
// (moc_metacall.cpp also out of scope) -- not done here;
// short-name rehome dry-runs for 0x271c10 to this file above.
// Moc TU stays separate from class drawwidget.cpp per planner
// moc naming (moc_draw_widget.cpp != drawwidget.cpp).
// Consolidation lane 2026-12-15 (lane-16, rebrew 6.154.0): planner
// re-run confirms moc_drawWidget.cpp -> moc_draw_widget.cpp
// matched=5 movable=2 (this TU's pair 0x271ba8/0x271bdc),
// home=3, dup-VAs=0; dry-run rehome to moc_draw_widget.cpp
// refuses ("is not a file" -- target outside writable scope).
// Verified this run: 2 anchored bodies strict VA order, zero
// duplicate VAs vs scoped TUs; whole-file test 2/2 pass. No VA
// moved; rename+fold of 0x271c10 still needs toml-owner lane.

struct QMetaObject {
    // Full Qt 4.8.6 qobjectdefs.h Call (InvokeMetaMethod=0 ..
    // CreateInstance; moc_app_client.cpp stub-arm spelling);
    // declared-only values beyond InvokeMetaMethod, codegen-neutral.
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};

class QObject;
// Qt 4.8.6 QObjectData (qobject.h; moc_meta_object.cpp spelling):
// vptr +0x00, q_ptr +0x04, parent +0x08, children +0x0c (4B Qt4
// QList), flags word +0x10, postedEvents +0x14, metaObject +0x18.
// Declared-only here (no d_ptr deref in this TU); typed fields
// keep offsets identical to the prior reserved[] pad.
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock Qt4 vtable head (_ZTV10DrawWidget at 0x3e6e38, 264B
    // .rodata = 66 words: offset-to-top, _ZTI10DrawWidget @0x3e6e2c,
    // then slot0 metaObject 0x271b95, slot1 qt_metacast 0x271be5,
    // slot2 qt_metacall 0x271c11, slot3 D1 0x244821, slot4 D0
    // 0x2449d9, remainder QWidget/QDialog slots via PLT to 264B).
    // Declaring only qt_metacall here put it in slot0 (stock
    // slot2, 0x271c10). Inherited QObject slots 5-11 below
    // (ff_batch8_singletons.cpp/moc_meta_object.cpp canonical head;
    // Qt 4.8.6 qobject.h event/eventFilter/timerEvent/childEvent/
    // customEvent/connectNotify/disconnectNotify) keep this stub
    // hierarchy's vtable prefix identical to stock; declarations
    // only (key function metaObject defined elsewhere, qt_metacall
    // hop in this TU unchanged), so .part.1 clone numbering holds.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    QObjectData *d_ptr; // +0x04 (QScopedPointer<QObjectData> in Qt 4.8.6)
};

// Stubs as in moc_metacall.cpp (QWidget:QObject, QDialog:QWidget),
// each re-declaring qt_metacall (same vtable slot 2, no new slot).
// Without the redeclarations QDialog::qt_metacall below resolved
// to QObject::qt_metacall; stock DrawWidget::qt_metacall
// @0x271c10 calls _ZN7QDialog11qt_metacall... via PLT 0x2ed0c
// (.rel.plt GOT 0x69edec), as in moc_metacall.cpp's bound copy.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Stock slot5 override (include/classes/DrawWidget.h:5
    // QWidget::event @0x2f33c; .symtab _ZN7QWidget5eventEP6QEvent):
    // QObject::event above owns slot5 for direct QObject
    // classes (CameraFacade slot5), but DrawWidget's vtable
    // slot5 is QWidget::event. Redeclaring event here keeps
    // the slot (no new slot), so DrawWidget's prefix stays
    // 264B and qt_metacall hop below is unchanged.
    virtual bool event(QEvent *);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Stock slot6 override is QDialog::eventFilter
    // (DrawWidget.h slot6 @0x31f34). Redeclared here so the
    // stub hierarchy's slot6 owner matches stock; slot
    // position unchanged (declared-only, codegen-neutral).
    virtual bool eventFilter(QObject *, QEvent *);
    // Stock slot54 override (DrawWidget.h slot54 QDialog::done
    // @0x317fc): first QDialog-specific virtual beyond the
    // QWidget block. Declared here (slot position after the
    // QWidget virtuals, as in stock Qt 4.8.6 qdialog.h) so a
    // future done() definition mangles as _ZN7QDialog4doneEi;
    // declared-only in this TU, qt_metacall hop unchanged.
    virtual void done(int);
};

// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v
// with no binary counterpart (cf. ff_batch9_moc13.cpp/moc14.cpp).
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the EXACT row's symbol name.
class Ui_DrawWidget;
struct EXCLUDE_OBJECT;
// Real-Qt swap blocked (probed 2026-12-15): this TU's toml rows
// (0x271ba8/0x271bdc) carry plain -O2 cflags with no
// -I../../build/upstream-libs/qt-4.8.6/include, and toml is
// never hand-edited; <QtGui/QDialog> cannot resolve under rebrew
// test. Direct arm-g++ probe with real headers (reserved_08
// dropped, real QDialog 0x14 head) gave byte-identical .o
// (136B text, same nm/disasm) -- so the swap is codegen-neutral
// once a toml-scoped lane adds the -I flag. Until then the
// offset-identical stubs below stay (QList/QMutex 4B ARM32).
template <typename T>
class QList {
public:
    void *d; // Qt4 QList: single Data* (4B on arm32)
};
// Canonical QMutex head (Qt 4.8.6 qmutex.h:66-68: enum
// RecursionMode { NonRecursive, Recursive }, explicit
// QMutex(RecursionMode = NonRecursive), QMutexData *d 4B;
// ff_batch10_serial_free.cpp/ff_batch7_ui2.cpp spelling, which
// cite this TU). Was plain QMutex() here, contradicting the
// stock ctor symbol _ZN6QMutexC1ENS_13RecursionModeE (UND) and
// DrawWidget ctor @0x245b8a calling it on this+0x2c with r1=0
// (PLT 0x2e774, see m_mutex evidence below). Declared-only in
// this TU (metacall bodies never construct QMutex), so the
// signature fix is codegen-neutral; d stays first/only member
// (4B), layout unchanged.
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
private:
    void *d; // QMutexData* (4B ARM32)
};

class DrawWidget : public QDialog {
public:
    // _ZN10DrawWidget16staticMetaObjectE: OBJECT GLOBAL sec15
    // (.rodata) 16B @0x3e6c90, superdata _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8, stringdata _ZL29qt_meta_stringdata_DrawWidget 160B
    // @0x3e6ca0, data _ZL23qt_meta_data_DrawWidget 220B @0x3e6d40
    // (8 methods, flags slot=8; canonical moc_meta_object.cpp
    // spelling; declared only here -- qt_static_metacall/qt_metacall
    // below do not reference &staticMetaObject, codegen-neutral).
    static const QMetaObject staticMetaObject;
    // _ZN10DrawWidget25staticMetaObjectExtraDataE @0x3e6f40 8B GLOBAL
    // HIDDEN .rodata sec15 (SMO word3 extradata={0,0x271bdd}, i.e.
    // qt_static_metacall wrapper @0x271bdc Thumb; paired with SMO
    // @0x3e6c90 16B above). Declared only here (canonical
    // ff_batch9_moc03.cpp FlashConfig spelling; metacall bodies
    // below never reference it, codegen-neutral).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32, qobjectdefs.h:478),
    // not void*const[2]; nested spelling matches Serial.h /
    // ff_batch9_moc03.cpp precedents (decl-only, codegen-neutral).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // _ZN10DrawWidget14instDrawWidgetE 4B GLOBAL @0x6a250c
    // (ff_batch11_print_wifi.cpp sole definition/use:
    // `DrawWidget::instDrawWidget = new DrawWidget(...)`).
    static DrawWidget *instDrawWidget;
    // Layout in the real hierarchy (QDialog base 0x14B; sizeof 0x30,
    // operator new 48 @0x131e22). This TU's stub hierarchy is 8B
    // (vptr + d_ptr), so reserved_08 (the 0x0cB of base-class storage
    // absent from this stub hierarchy: QWidget/QDialog state to
    // +0x14) lands ui at the real +0x14 exactly as
    // ff_batch11_print_wifi.cpp (reserved_14 after its 0x14 real base).
    // None of these fields is accessed by the metacall functions
    // below; declaring them does not affect the vtable or codegen.
    // Evidence (ctor _ZN10DrawWidgetC1E5QListI14EXCLUDE_OBJECTEP7QWidget
    // @0x245b38, D1 @0x244820, paintEvent @0x2462b0):
    //   ui        +0x14 Ui_DrawWidget* (new 0x24, str [this,#20];
    //             D1 ldr [this,#20] -> operator delete; setupUi this+0x14)
    //   m_scaleX  +0x18 float 2.0f (ctor str [this,#24]=0x40000000;
    //             QPainter::scale(this+0x18,this+0x1c) @0x24647e;
    //             on_xInc/on_xDec +/-0.5f clamped >=0.5f)
    //   m_scaleY  +0x1c float 1.8f (ctor str [this,#28]=0x3fe66666;
    //             second scale arg above)
    //   m_x/m_y   +0x20/+0x24 floats (QPainter::translate args;
    //             ff_batch7_ui2.cpp on_xLeft @0x2444c4 ldr/str +/-20.0f)
    //   m_exclude +0x28 QList<EXCLUDE_OBJECT> (ctor str d_ptr +
    //             ldrex/strex ref; D1 QList<EXCLUDE_OBJECT>::D1
    //             @0x1503e4 on this+40; on_set ldr [this,#40];
    //             Print::m_exclude passed by ctor arg in
    //             ff_batch11_print_wifi.cpp)
    //   m_mutex   +0x2c QMutex (ctor QMutex::QMutex(this+44,0)
    //             PLT 0x2e774 GOT 0x69ec10; D1 QMutex::~QMutex
    //             PLT 0x307b8 on this+44; paintEvent lock add #44)
    uint8_t reserved_08[0x14 - 0x08]; // +0x08..+0x14 stub-base storage (see above)
    Ui_DrawWidget *ui;           // +0x14
    float m_scaleX;              // +0x18 (QPainter::scale sx)
    float m_scaleY;              // +0x1c (QPainter::scale sy)
    float m_x; // +0x20 (ff_batch7_ui2.cpp on_xLeft @0x2444c4 ldr/str)
    float m_y; // +0x24 (ff_batch7_ui2.cpp on_yUp @0x2444fc)
    QList<EXCLUDE_OBJECT> m_exclude; // +0x28
    QMutex m_mutex;                  // +0x2c
    void on_close_clicked();
    void on_xInc_clicked();
    void on_xDec_clicked();
    void on_set_clicked();
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // Declared before qt_metacall (moc order, as in moc_meta_object.cpp
    // where metaObject is defined): metaObject is then the key function,
    // so this TU emits no vtable/D1/D0. With qt_metacall first, this TU
    // became the key-function TU and GCC placed the qt_metacall section
    // between qt_static_metacall.part.1 and its wrapper, stretching the
    // wrapper's branch to .part.1 from the stock 52B to 92B.
    virtual const QMetaObject *metaObject() const;
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Offset guards (arm32: vptr 4B). Guarded so 64-bit host syntax
// checks do not false-fail; stock target is arm32-thumb.
#if !defined(__LP64__) && !defined(_WIN64)
#if __cplusplus >= 201103L
static_assert(offsetof(DrawWidget, ui) == 0x14, "DrawWidget ui +0x14");
static_assert(offsetof(DrawWidget, m_scaleX) == 0x18, "DrawWidget m_scaleX +0x18");
static_assert(offsetof(DrawWidget, m_scaleY) == 0x1c, "DrawWidget m_scaleY +0x1c");
static_assert(offsetof(DrawWidget, m_x) == 0x20, "DrawWidget m_x +0x20");
static_assert(offsetof(DrawWidget, m_y) == 0x24, "DrawWidget m_y +0x24");
static_assert(offsetof(DrawWidget, m_exclude) == 0x28, "DrawWidget m_exclude +0x28");
static_assert(offsetof(DrawWidget, m_mutex) == 0x2c, "DrawWidget m_mutex +0x2c");
static_assert(sizeof(DrawWidget) == 0x30, "DrawWidget sizeof 0x30");
#else
typedef char offsetof_DrwWidget_m_x[(offsetof(DrawWidget, m_x) == 0x20) ? 1 : -1];
typedef char offsetof_DrwWidget_m_y[(offsetof(DrawWidget, m_y) == 0x24) ? 1 : -1];
#endif
#endif
// IPA-clone seed helpers (below: _b9_seed/_b9_seed_caller keep the
// .part.1 clone numbering; see class comment above).
static void _b9_seed(int c, int id) { (void)c; (void)id; }
// ADDRESS: FIRMWAREEXE 0x00271ba8
// SYMBOL: _ZN10DrawWidget18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x00271bdc
// SYMBOL: _ZN10DrawWidget18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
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
int DrawWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8) qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
