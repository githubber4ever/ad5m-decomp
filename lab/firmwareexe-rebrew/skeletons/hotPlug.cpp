/* Auto-scaffolded TU skeleton from STT_FILE 'hotPlug.cpp'
 * Total: 15 funcs (7,500 B), unmatched: 8 funcs (7,118 B; 382 B matched)
 * Library cluster: QList<QString>::free .isra.13 @0x000cd3ec (70B) is a
 * Qt 4.8.6 weak template instantiation (clone of
 * _ZN7QListI7QStringE4freeEPN9QListData4DataE), not first-party HotPlug
 * code; route via rebrew match-lib against staged Qt headers, do not
 * hand-match as FUNCTION. Remaining 7 entries are first-party.
 * Probed 2026-12-15: staged-Qt QList<QString>::free 0x46B identical
 * modulo relocs; match-lib returns 0 (target .isra.13 clone).
 * Canonical layout: include/classes/HotPlug.h (QObject 8B,
 * pthread_t m_thread +0x08, QString m_devName +0x0c, dev_action_t
 * DEV_ADD=0/DEV_REMOVE=1/DEV_ACTION_2=2; _ZTI @0x3d8374,
 * _ZTV @0x3d8380). Bodies below anchor against that header. */

// ADDRESS: FIRMWAREEXE 0x00036220
// SYMBOL: _GLOBAL__sub_I__ZN7HotPlugC2EP7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN7HotPlugC2EP7QObject  (42 B)

// ADDRESS: FIRMWAREEXE 0x000cd3ec
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.13]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000cd570
// SYMBOL: _Z13getMountPointRK7QStringRS_
// DEMANGLED: getMountPoint(QString const&, QString&)  (1028 B)

// ADDRESS: FIRMWAREEXE 0x000cd974
// SYMBOL: _Z10unmountDevRK7QString
// DEMANGLED: unmountDev(QString const&)  (258 B)

// ADDRESS: FIRMWAREEXE 0x000cda78
// SYMBOL: _Z8mountDevRK7QStringRS_
// DEMANGLED: mountDev(QString const&, QString&)  (1480 B)

// ADDRESS: FIRMWAREEXE 0x000ce040
// SYMBOL: _ZN7HotPlug16StartSearchUdiskEv
// DEMANGLED: HotPlug::StartSearchUdisk()  (1576 B)

// ADDRESS: FIRMWAREEXE 0x000ce6b0
// SYMBOL: _ZN7HotPlug18emitUsbNotifyEventE7QString12dev_action_t
// DEMANGLED: HotPlug::emitUsbNotifyEvent(QString, dev_action_t)  (946 B)

// ADDRESS: FIRMWAREEXE 0x000cea64
// SYMBOL: _Z14hotPlugMonitorPv
// DEMANGLED: hotPlugMonitor(void*)  (1718 B)
