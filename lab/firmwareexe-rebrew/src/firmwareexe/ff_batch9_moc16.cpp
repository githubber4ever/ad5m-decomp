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
// Consolidation re-verified 2026-12-13: renaming this file to the
// original moc_drawWidget.cpp and/or folding the moc_metacall.cpp
// qt_metacall row (0x271c10) in needs a rebrew rehome, which still
// refuses C++ method names ("does not define
// DrawWidget::qt_static_metacall" even for the current file), so the
// ff_batch9_moc16.cpp binding is retained until rehome handles .cpp
// methods (same blocker as ff_batch8_singletons.cpp above).

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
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

class QObject {
public:
    // Stock Qt4 vtable head (_ZTV10DrawWidget at 0x3e6e38, 264B
    // .rodata = 66 words: offset-to-top, _ZTI10DrawWidget @0x3e6e2c,
    // then slot0 metaObject 0x271b95, slot1 qt_metacast 0x271be5,
    // slot2 qt_metacall 0x271c11, slot3 D1 0x244821, slot4 D0
    // 0x2449d9, remainder QWidget/QDialog slots via PLT to 264B).
    // Declaring only qt_metacall here put it in slot0 (stock
    // slot2, 0x271c10).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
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
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v
// with no binary counterpart (cf. ff_batch9_moc13.cpp/moc14.cpp).
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the EXACT row's symbol name.
class DrawWidget : public QDialog {
public:
    // _ZN10DrawWidget14instDrawWidgetE 4B GLOBAL @0x6a250c
    // (ff_batch11_print_wifi.cpp sole definition/use:
    // `DrawWidget::instDrawWidget = new DrawWidget(...)`).
    static DrawWidget *instDrawWidget;
    // Data members evidenced in ff_batch7_ui2.cpp (on_xLeft/on_xRight/
    // on_yUp/on_yDown adjust them by 20.0f): m_x +0x20, m_y +0x24 in the
    // real hierarchy. This TU's stub hierarchy is vptr-only (4B), so the
    // pad is sized to land m_x at +0x20 here too. Not accessed by the
    // metacall functions below; declaring them does not affect the vtable.
    // pad_00 covers stub QObject storage (vptr + d_ptr, 8B on arm32)
    // plus the QWidget/QDialog storage the stub omits; 0x18 bytes land
    // m_x at +0x20 exactly as in ff_batch7_ui2.cpp (pad1[0x0c] after
    // its deeper stub base) and ff_batch11_print_wifi.cpp
    // (pad_14[0x1c] after 0x14 of real Qt base). uint8_t matches
    // sibling TUs; char here was the only non-canonical pad type.
    // Slots inside pad_00 proven by ctor @0x245b38 (str [this,#0x14]
    // Ui_DrawWidget* new 0x24; str [this,#0x28] QList d_ptr;
    // +0x18=2.0f/+0x1c=0.7f inits) stay pad: no TU accessor names
    // them, and Ui_DrawWidget::setupUi(QDialog*) @0x246ea8 confirms
    // only the +0x14 Ui* type. Do not guess names without evidence.
    uint8_t pad_00[0x20 - 0x08];
    float m_x; // +0x20 (ff_batch7_ui2.cpp on_xLeft @0x2444c4 ldr/str)
    float m_y; // +0x24 (ff_batch7_ui2.cpp on_yUp @0x2444fc)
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
static_assert(offsetof(DrawWidget, m_x) == 0x20, "DrawWidget m_x +0x20");
static_assert(offsetof(DrawWidget, m_y) == 0x24, "DrawWidget m_y +0x24");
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
