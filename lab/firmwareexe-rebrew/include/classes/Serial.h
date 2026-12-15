#ifndef REBREW_SCAFFOLD_SERIAL_H
#define REBREW_SCAFFOLD_SERIAL_H

#include <stddef.h>
#include <sys/types.h>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <string>
#include <termios.h>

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
    // _ZN6Serial25staticMetaObjectExtraDataE @0x003d7bb8, 8B OBJECT
    // GLOBAL HIDDEN .rodata = {0, qt_static_metacall @0x00268cc9}
    // (nm --print-size; Qt 4.8.6 moc extra-data block, paired with
    // SMO @0x003d7ae8 16B). Real type per Qt 4.8.6 qobjectdefs.h
    // is QMetaObjectExtraData {objects*, static_metacall} (8B
    // ARM32; cf. ff_batch9_moc03.cpp FlashConfig precedent) --
    // the former `void *const[2]` spelling misstated the type.
    // Decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Verified layout (canonical ff_batch10_serial_qtlog.cpp Serial):
    // QObject head vptr@+0x00/d_ptr@+0x04; m_fd@+0x08; strings
    // m_dev/m_s2/m_s3@+0x0c/+0x10/+0x14 (ctor params _ZN6SerialC1E
    // @0xb2dc8); termios pair +0x18/+0x54 (60B each); m_buf@+0x90
    // counters +0x94..+0x9c (recv @0xb41f0); fd_set pair +0xa0/+0xa4
    // (recvLine @0xb3844, init 5/0); m_shutDown@+0xa8 (setShutDown
    // bool @0xb2ea4); sizeof 0xac.
    int m_fd;                      // +0x08
    std::string m_dev;             // +0x0c
    std::string m_s2;              // +0x10
    std::string m_s3;              // +0x14
    struct termios m_oldTermios;   // +0x18 (60B)
    struct termios m_newTermios;   // +0x54 (60B)
    char *m_buf;                   // +0x90
    int m_bufSize;                 // +0x94 (ctor init 4096)
    int m_bufPos;                  // +0x98 (recv consumed offset)
    int m_bufLen;                  // +0x9c (recv buffered length)
    int m_fdSet0;                  // +0xa0 (fd_set word 0, init 5)
    int m_fdSet1;                  // +0xa4 (fd_set word 1)
    int m_shutDown;                // +0xa8
    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
    // _ZN6Serial4openEPKci @0xb3568 (440B): static overload (no
    // `this`; r0=path -> r8, canonical ff_batch10_serial_qtlog.cpp).
    static int open(const char *path, int flags);
    int open();
    int close();
    static int close(int fd);
    int reopen();
    void tcflush();
    void setShutDown(bool flag);
    std::string errmsg();
    // Static ::read/::write wrappers _ZN6Serial4readEiPvj @0xb31e8 /
    // _ZN6Serial5writeEiPKvj @0xb33a8 (canonical
    // ff_batch10_serial_qtlog.cpp: static ssize_t, EINTR retry);
    // former non-static int spelling misstated both.
    static ssize_t read(int fd, void *buf, size_t count);
    static ssize_t write(int fd, const void *buf, size_t count);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x00268cc8 (124B)
    int recvLine(char *buf, int len);
    void dataReceivedScan(std::string &s);
    void send(const std::string &s);
    void recv(std::string &s, bool flag);
    void recvWaitOk(std::string &s);
    void sig_bedMesh(QString _t1); // sole Qt4 signal (slot 0 count 1)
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
// ILP32-only pins (LP64 hosts widen pointers/termios; cf. SetFanDialog.h).
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char serial_assert_qobject_head[(sizeof(QObject) == 8) ? 1 : -1];
typedef char serial_assert_fd[( __builtin_offsetof(Serial, m_fd) == 0x08) ? 1 : -1];
typedef char serial_assert_fdset0[( __builtin_offsetof(Serial, m_fdSet0) == 0xa0) ? 1 : -1];
typedef char serial_assert_shutdown[( __builtin_offsetof(Serial, m_shutDown) == 0xa8) ? 1 : -1];
typedef char serial_assert_size[(sizeof(Serial) == 0xac) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_SERIAL_H
