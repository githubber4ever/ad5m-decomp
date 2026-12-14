#ifndef REBREW_SCAFFOLD_CLIENTAPI_H
#define REBREW_SCAFFOLD_CLIENTAPI_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003ddedc) & vtable (_ZTV @ 0x003ddee8)
class ClientAPI : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dde48, super=QObject)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_bedMesh(QString)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026c168: ClientAPI::metaObject() const
    // slot[ 1] @ 0x0026c218: ClientAPI::qt_metacast(char const*)
    // slot[ 2] @ 0x0026c244: ClientAPI::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00150914: ClientAPI::~ClientAPI()
    // slot[ 4] @ 0x00150980: ClientAPI::~ClientAPI()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x001508a8 (108 B) _ZN9ClientAPIC2Ev
    //   ClientAPI::ClientAPI();
    // 0x001508a8 (108 B) _ZN9ClientAPIC1Ev
    //   ClientAPI::ClientAPI();
    // 0x00150914 (108 B) _ZN9ClientAPID2Ev
    //   ClientAPI::~ClientAPI();
    // 0x00150914 (108 B) _ZN9ClientAPID1Ev
    //   ClientAPI::~ClientAPI();
    // 0x00150980 (18 B) _ZN9ClientAPID0Ev
    //   ClientAPI::~ClientAPI();
    // 0x00150994 (36 B) _ZN9ClientAPI11clientCloseEv
    //   ClientAPI::clientClose();
    // 0x001509b8 (28 B) _ZN9ClientAPI10clientSendESs
    //   ClientAPI::clientSend(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001509d4 (452 B) _ZN9ClientAPI9startReadEiPvj
    //   ClientAPI::startRead(int, void*, unsigned int);
    // 0x00150b98 (448 B) _ZN9ClientAPI10startWriteEiPKvj
    //   ClientAPI::startWrite(int, void const*, unsigned int);
    // 0x00150d58 (516 B) _ZN9ClientAPI9startOpenEv
    //   ClientAPI::startOpen();
    // 0x00150f5c (2980 B) _ZN9ClientAPI10clientRecvERSsibi
    //   ClientAPI::clientRecv(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, int, bool, int);
    // 0x00151b00 (2740 B) _ZN9ClientAPI14clientRecvSyncERSs
    //   ClientAPI::clientRecvSync(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x001525b4 (1872 B) _ZN9ClientAPI10clientOpenEv
    //   ClientAPI::clientOpen();
    // 0x0026c168 (20 B) _ZNK9ClientAPI10metaObjectEv
    //   ClientAPI::metaObject() const;
    // 0x0026c17c (124 B) _ZN9ClientAPI18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ClientAPI::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026c1f8 (30 B) _ZN9ClientAPI11sig_bedMeshE7QString
    //   ClientAPI::sig_bedMesh(QString);
    // 0x0026c218 (44 B) _ZN9ClientAPI11qt_metacastEPKc
    //   ClientAPI::qt_metacast(char const*);
    // 0x0026c244 (44 B) _ZN9ClientAPI11qt_metacallEN11QMetaObject4CallEiPPv
    //   ClientAPI::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_CLIENTAPI_H
