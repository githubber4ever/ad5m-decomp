#ifndef REBREW_SCAFFOLD_GLOBALAPPLICATION_H
#define REBREW_SCAFFOLD_GLOBALAPPLICATION_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e32f4) & vtable (_ZTV @ 0x003e3300)
class GlobalApplication : public QApplication /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e3260, super=QApplication)
public:
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   onTimeOut()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026e008: GlobalApplication::metaObject() const
    // slot[ 1] @ 0x0026e028: GlobalApplication::qt_metacast(char const*)
    // slot[ 2] @ 0x0026e054: GlobalApplication::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001a9ca4: GlobalApplication::~GlobalApplication()
    // slot[ 4] @ 0x001a9cc0: GlobalApplication::~GlobalApplication()
    // slot[ 5] @ 0x0002f5d8: QApplication::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x001a9cf4: GlobalApplication::notify(QObject*, QEvent*)
    // slot[13] @ 0x00030ab0: QApplication::compressEvent(QEvent*, QObject*, QPostEventList*)
    // slot[14] @ 0x0002fd78: QApplication::qwsEventFilter(QWSEvent*)

    // --- Discovered methods (.symtab) ---
    // 0x001a9c20 (132 B) _ZN17GlobalApplicationC2ERiPPc
    //   GlobalApplication::GlobalApplication(int&, char**);
    // 0x001a9c20 (132 B) _ZN17GlobalApplicationC1ERiPPc
    //   GlobalApplication::GlobalApplication(int&, char**);
    // 0x001a9ca4 (28 B) _ZN17GlobalApplicationD1Ev
    //   GlobalApplication::~GlobalApplication();
    // 0x001a9ca4 (28 B) _ZN17GlobalApplicationD2Ev
    //   GlobalApplication::~GlobalApplication();
    // 0x001a9cc0 (36 B) _ZN17GlobalApplicationD0Ev
    //   GlobalApplication::~GlobalApplication();
    // 0x001a9ce4 (14 B) _ZN17GlobalApplication9onTimeOutEv
    //   GlobalApplication::onTimeOut();
    // 0x001a9cf4 (100 B) _ZN17GlobalApplication6notifyEP7QObjectP6QEvent
    //   GlobalApplication::notify(QObject*, QEvent*);
    // 0x0026e008 (20 B) _ZNK17GlobalApplication10metaObjectEv
    //   GlobalApplication::metaObject() const;
    // 0x0026e01c (10 B) _ZN17GlobalApplication18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GlobalApplication::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026e028 (44 B) _ZN17GlobalApplication11qt_metacastEPKc
    //   GlobalApplication::qt_metacast(char const*);
    // 0x0026e054 (38 B) _ZN17GlobalApplication11qt_metacallEN11QMetaObject4CallEiPPv
    //   GlobalApplication::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_GLOBALAPPLICATION_H
