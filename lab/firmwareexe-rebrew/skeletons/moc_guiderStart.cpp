/* Auto-scaffolded TU skeleton from STT_FILE 'moc_guiderStart.cpp'
 * Total: 6 funcs (188 B), unmatched: 1 funcs
 * Canonical layout/signals: lab/firmwareexe-rebrew/include/classes/GuiderStart.h
 * Consolidation (2026-12-14): stock TU VA-contiguous
 * 0x0026d3a8..0x0026d408+38B, all plain -O2, but split across
 * moc_meta_object.cpp (metaObject 0x26d3a8), ff_batch9_moc07.cpp
 * (qt_static_metacall 0x26d3bc/0x26d3d4), moc_metacast.cpp
 * (qt_metacast 0x26d3dc) and moc_metacall.cpp (qt_metacall
 * 0x26d408). Only the metaObject endpoint is in this lane's
 * writable scope; staging it in ff_batch9_moc07.cpp (out of
 * scope) or rehoming via `rebrew source rehome` (refuses C++
 * methods, 6.154.0) is blocked, so keep split until both
 * endpoints + moc07 are in one lane's scope.
 * _GLOBAL__sub_I (54B @0x0003a3e8): staged below via the stock
 * TU-local static QString. Stock disassembly is the direct
 * QString(const char*) ctor shape (fromAscii_helper(r0=":/res/icon/",
 * r1=-1), str to ICON_PATH, __cxa_atexit tail), i.e.
 * `static QString ICON_PATH(":/res/icon/");` -- NOT
 * `= QString::fromAscii(...)` (that holds the address in r4
 * across the call). qt_static_metacall is staged unanchored
 * (bound body stays in ff_batch9_moc07.cpp) only so GCC names
 * the initializer _GLOBAL__sub_I__ZN11GuiderStart18qt_static_metacall...
 * as in stock.
 */
// Real Qt 4.8.6 headers when built with the Qt include path
// (__has_include pattern as ff_batch7_ui.cpp); stub fallback
// preserves the 54B RELOC match under the default no-Qt cflags.
// Verified 54/54 RELOC with both spellings.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#else
#include <QtCore/QString>
#endif
#include <stdint.h>

#if !(defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>))
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};
class QObject {
public:
    // Stock slot order (_ZTI11GuiderStart 12B, _ZTV11GuiderStart
    // 264B: slots 0-2 metaObject/qt_metacast/qt_metacall, 3-4
    // ~GuiderStart D1/D0): dtor-only stub would emit D1/D0 at
    // slots 0-1 if a vtable were ever emitted from this TU.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
};
#endif

static QString ICON_PATH(":/res/icon/");

class GuiderStart {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};
// ADDRESS: FIRMWAREEXE 0x0003a3e8
// SYMBOL: _GLOBAL__sub_I__ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Staged unanchored (bound row in ff_batch9_moc07.cpp, out of scope):
// present only to anchor the _GLOBAL__sub_I mangling above.
void GuiderStart::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a)
{
    (void)o;
    (void)c;
    (void)id;
    (void)a;
}
