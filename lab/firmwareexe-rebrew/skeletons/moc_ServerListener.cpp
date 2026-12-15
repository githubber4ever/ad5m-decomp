/* Auto-scaffolded TU skeleton from STT_FILE 'moc_ServerListener.cpp'
 * Total: 16 funcs (1,256 B), unmatched: 2 funcs
 * Canonical layout/signals: lab/firmwareexe-rebrew/include/classes/ServerListener.h
 * Consolidation (2026-12-14): stock TU VA-contiguous
 * 0x0026a4ac..0x0026a920+48B (16 funcs, plain -O2 Qt), but its
 * bodies live in polar_flash_client.cpp (signals/metaObject/
 * qt_metacast/qt_metacall + unanchored qt_static_metacall,
 * all out of this lane's writable scope) with no toml row at
 * 0x0026a5bc. Moving/staging here needs polar_flash_client.cpp
 * in scope plus a toml rebind (`rebrew source rehome` refuses
 * C++ methods, 6.154.0), so keep split; the two unmatched
 * anchors below stay as the TU's gap list.
 * Attribution: both anchors are first-party moc FUNCTIONs
 * (ServerListener, GLOBAL T/t in .symtab), not Qt 4.8.6
 * LIBRARY rows -- Qt is DT_NEEDED; do not match-lib them. */

// ADDRESS: FIRMWAREEXE 0x00039b60
// SYMBOL: _GLOBAL__sub_I__ZN14ServerListener18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// DEMANGLED: _GLOBAL__sub_I__ZN14ServerListener18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv  (80 B)

// ADDRESS: FIRMWAREEXE 0x0026a5bc
// SYMBOL: _ZN14ServerListener18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// DEMANGLED: ServerListener::qt_static_metacall(QObject*, QMetaObject::Call, int, void**)  (734 B)
