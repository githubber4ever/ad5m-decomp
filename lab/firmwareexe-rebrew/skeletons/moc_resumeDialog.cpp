/* Auto-scaffolded TU skeleton from STT_FILE 'moc_resumeDialog.cpp'
 * Total: 5 funcs (166 B), unmatched: 1 funcs
 * Canonical layout/signals: lab/firmwareexe-rebrew/include/classes/ResumeDialog.h
 * Consolidation (2026-12-14): stock TU VA-contiguous
 * 0x00271c38..0x00271c84+38B, all plain -O2, but split across
 * moc_meta_object.cpp (metaObject 0x271c38, in scope),
 * ff_batch7_moc.cpp (qt_static_metacall @0x271c4c, out of scope),
 * moc_metacast.cpp (qt_metacast 0x271c58) and moc_metacall.cpp
 * (qt_metacall 0x271c84). Staging only metaObject here would
 * strand it from its qt_static_metacall owner, and `rebrew
 * source rehome` refuses C++ methods (6.154.0), so keep split
 * until ff_batch7_moc.cpp is in the same lane's scope.
 * _GLOBAL__sub_I (54B @0x0003aa68): staged below via the stock
 * TU-local static QString. Stock disassembly is the direct
 * QString(const char*) ctor shape (fromAscii_helper(r0=":/res/icon/",
 * r1=-1), str to ICON_PATH, __cxa_atexit tail), i.e.
 * `static QString ICON_PATH(":/res/icon/");` -- NOT
 * `= QString::fromAscii(...)` (that holds the address in r4
 * across the call). qt_static_metacall is staged unanchored
 * (bound body stays in ff_batch7_moc.cpp) only so GCC names
 * the initializer _GLOBAL__sub_I__ZN12ResumeDialog18qt_static_metacall...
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
    // Stock slot order (_ZTI12ResumeDialog 12B, _ZTV12ResumeDialog
    // 264B: slots 0-2 metaObject/qt_metacast/qt_metacall, 3-4
    // ~ResumeDialog D1/D0): dtor-only stub would emit D1/D0 at
    // slots 0-1 if a vtable were ever emitted from this TU.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
};
#endif

static QString ICON_PATH(":/res/icon/");

class ResumeDialog {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};
// ADDRESS: FIRMWAREEXE 0x0003aa68
// SYMBOL: _GLOBAL__sub_I__ZN12ResumeDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Staged unanchored (bound row in ff_batch7_moc.cpp, out of scope):
// present only to anchor the _GLOBAL__sub_I mangling above.
void ResumeDialog::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a)
{
    (void)o;
    (void)c;
    (void)id;
    (void)a;
}
