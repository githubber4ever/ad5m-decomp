#ifndef REBREW_SCAFFOLD_SERIAL_H
#define REBREW_SCAFFOLD_SERIAL_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d7b74) & vtable (_ZTV @ 0x003d7b80)
class Serial : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7ae8, super=QObject)
public:
    // _ZN6Serial16staticMetaObjectE @0x003d7ae8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QObject16staticMetaObjectE
    // @0x006a14b8, stringdata _ZL25qt_meta_stringdata_Serial
    // @0x003d7af8 (34B), data _ZL19qt_meta_data_Serial
    // @0x003d7b1c (80B: rev6, methodCount 1 = 1 signal + 0 slots),
    // extradata _ZN6Serial25staticMetaObjectExtraDataE @0x003d7bb8 (8B)}.
    // Declared-only here (scaffold header, no definition). No
    // _ZN6Serial...inst... singleton exists in .symtab (none claimed).
    static const QMetaObject staticMetaObject;
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_bedMesh(QString)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268cb4: Serial::metaObject() const
    // slot[ 1] @ 0x00268d64: Serial::qt_metacast(char const*)
    // slot[ 2] @ 0x00268d90: Serial::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000b30c8: Serial::~Serial()
    // slot[ 4] @ 0x000b31d4: Serial::~Serial()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x000b2dc8 (220 B) _ZN6SerialC2ERKSsS1_S1_
    //   Serial::Serial(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000b2dc8 (220 B) _ZN6SerialC1ERKSsS1_S1_
    //   Serial::Serial(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000b2ea4 (6 B) _ZN6Serial11setShutDownEb
    //   Serial::setShutDown(bool);
    // 0x000b2eac (8 B) _ZN6Serial7tcflushEv
    //   Serial::tcflush();
    // 0x000b2eb4 (26 B) _ZN6Serial6errmsgEv
    //   Serial::errmsg();
    // 0x000b2ed0 (432 B) _ZN6Serial5closeEi
    //   Serial::close(int);
    // 0x000b3080 (72 B) _ZN6Serial5closeEv
    //   Serial::close();
    // 0x000b30c8 (268 B) _ZN6SerialD2Ev
    //   Serial::~Serial();
    // 0x000b30c8 (268 B) _ZN6SerialD1Ev
    //   Serial::~Serial();
    // 0x000b31d4 (18 B) _ZN6SerialD0Ev
    //   Serial::~Serial();
    // 0x000b31e8 (448 B) _ZN6Serial4readEiPvj
    //   Serial::read(int, void*, unsigned int);
    // 0x000b33a8 (448 B) _ZN6Serial5writeEiPKvj
    //   Serial::write(int, void const*, unsigned int);
    // 0x000b3568 (440 B) _ZN6Serial4openEPKci
    //   Serial::open(char const*, int);
    // 0x000b3720 (270 B) _ZN6Serial4openEv
    //   Serial::open();
    // 0x000b3830 (18 B) _ZN6Serial6reopenEv
    //   Serial::reopen();
    // 0x000b3844 (668 B) _ZN6Serial8recvLineEPci
    //   Serial::recvLine(char*, int);
    // 0x000b3ae0 (468 B) _ZN6Serial16dataReceivedScanERSs
    //   Serial::dataReceivedScan(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000b3cb4 (1340 B) _ZN6Serial4sendERKSs
    //   Serial::send(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000b41f0 (3242 B) _ZN6Serial4recvERSsb
    //   Serial::recv(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool);
    // 0x000b4e9c (1006 B) _ZN6Serial10recvWaitOkERSs
    //   Serial::recvWaitOk(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00268cb4 (20 B) _ZNK6Serial10metaObjectEv
    //   Serial::metaObject() const;
    // 0x00268cc8 (124 B) _ZN6Serial18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Serial::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00268d44 (30 B) _ZN6Serial11sig_bedMeshE7QString
    //   Serial::sig_bedMesh(QString);
    // 0x00268d64 (44 B) _ZN6Serial11qt_metacastEPKc
    //   Serial::qt_metacast(char const*);
    // 0x00268d90 (44 B) _ZN6Serial11qt_metacallEN11QMetaObject4CallEiPPv
    //   Serial::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_SERIAL_H
