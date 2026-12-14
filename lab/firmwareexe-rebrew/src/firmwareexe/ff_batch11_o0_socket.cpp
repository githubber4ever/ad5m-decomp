#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <vector>
#include <string>
// TU boundary (consolidation review): single function already
// TU-clean. Verified in firmwareExe .symtab (nm -S):
// NetworkServer cluster 0x278f58..0x279fac -- ctor 0x278f58,
// D1/D0 0x279028/0x279074, start 0x2790c4, stop 0x27917c,
// receiveThread 0x2795dc (0x56a B), socketThread 0x279b48
// (0x3d0 B), vector<pthread_t> weak cluster 0x279f18+ (W, 0x1a B).
// All one original NetworkServer.cpp TU (-O0); socketThread here
// is VA-contiguous with receiveThread (ff_batch10_o0_sdk.cpp,
// -O0). Merging there needs `rebrew source rehome` to rebind its
// file= entry in rebrew-functions.toml and aligning cflags
// (-ffunction-sections here vs none there). The toml and the
// sibling TU are outside this lane's writable scope, and scope
// forbids creating a new class-owned file, so no move is made
// here; single anchored function is already TU-clean and no
// in-file split/merge applies. Never merge with -O2 Qt TUs.
// TU layout: NetworkServer.cpp (-O0 ffsdk TU, single socketThread
// 0x00279b48, 976B).
// Attribution: socketThread is first-party ffsdk function row (toml
// kind bound to this file), never a library row. The vector<
// pthread_t> weak cluster at 0x279f18+ (C1/C2 0x279f18, D1/D2
// 0x279f34, size 0x279f6c, ix 0x279f8c, begin 0x279ff0, clear
// 0x279fac; nm -S verified) has no toml row and is not bound here:
// libstdc++ library row by symbol, left for `rebrew match-lib
// --archive <libstdc++.a> --apply` (dry-run flags only _Sp_counted/
// ctype matches, not this vector cluster). Do not match-lib
// 0x279b48.


namespace ffsdk {

class FileHandle {
public:
    int m_fd;        // +0x00 (ffsdk_file_handle.cpp canonical)
    bool m_autoClose; // +0x04
    FileHandle(int fd, bool autoClose);
    ~FileHandle();
    void setAutoClose(bool autoClose);
};

class Utils {
public:
    // Canonical pthread_t spelling (ff_batch10_o0_sdk.cpp Utils):
    // pthread_t is unsigned long on ARM32, so mangling is m =
    // _ZN5ffsdk5Utils14isThreadExistsEm @0x27b62c,
    // _ZN5ffsdk5Utils12createThreadEPmPFPvS2_ES2_j @0x27ba64 (identical).
    static bool isThreadExists(pthread_t tid);
    static int createThread(pthread_t *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
};

class Mutex;

class CommServer {
public:
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };
    // Canonical CommListener layout per ff_batch8_ffsdk2.cpp /
    // ff_batch9_o0_sdk.cpp (forward-declared pointer only here).
    class CommListener;
    // Canonical head (CommServer ctor 0x2724f0 stores 0/+4, new Mutex/+8,
    // 0/+0xc; ff_batch9_o0_sdk2.cpp/ff_batch10_o0_sdk.cpp): vptr +0x00..
    CommMode m_mode;          // +0x04 (ctor 0x2724f0 str 0,[this,#4])
    Mutex *m_mutex;           // +0x08 (ctor new Mutex str [this,#8])
    CommListener *m_listener; // +0x0c (ctor str 0,[this,#12]; sizeof == 0x10)
    CommServer();
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
};

class NetworkServer : public CommServer {
public:
    // Canonical layout (ff_batch10_o0_sdk.cpp NetworkServer): CommServer
    // base 0x10B, then m_flag at +0x10 (implicit padding to +0x14).
    bool m_flag;                    // +0x10
    int m_bufSize;                  // +0x14
    std::string m_ip;               // +0x18
    unsigned int m_port;            // +0x1c
    int m_backlog;                  // +0x20
    int m_fd;                       // +0x24
    pthread_t m_thread;             // +0x28
    std::vector<pthread_t> m_conns; // +0x2c

    // _ZTVN5ffsdk13NetworkServerE @0x60b830 (24B .rodata .symtab):
    // [offset0, _ZTI@0x60b848, D1@0x279029, D0@0x279075,
    //  start@0x2790c5, stop@0x27917d]; _ZTVN5ffsdk10CommServerE
    // @0x60aac0 (24B) has start/stop pure (__cxa_pure_virtual).
    // virtual ~NetworkServer() required or start/stop shift from
    // slots 4/5 to 2/3 (cf. ff_batch10_o0_sdk.cpp/ff_batch8_ffsdk2.cpp).
    virtual ~NetworkServer();
    virtual int start();
    virtual int stop();
    // int (not unsigned int): canonical definition ffsdk.cpp
    // (_ZN5ffsdk13NetworkServer13maxConnectionEv @0x2790ac, 22B,
    // returns m_backlog at +0x20) and ff_batch8_ffsdk2.cpp; the
    // unsigned spelling conflicted across TUs. Return type is not
    // mangled; comparison vs vector::size() (unsigned) at
    // 0x279dcc emits unsigned ite cc either way -- verified by
    // rebrew test on this TU.
    int maxConnection();
    // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808, .bss sec26,
    // 1024B OBJECT (.symtab); canonical per ff_batch8_ffsdk2.cpp/
    // ffsdk.cpp (uint32_t). Decl-only here (definition in ffsdk.cpp);
    // omitted decl made this TU's NetworkServer layout diverge.
    static uint32_t crcTable[256];
};

// Canonical ffsdk::ReceiveThreadParam (ff_batch10_o0_sdk.cpp receiveThread
// 0x002795dc copies fd +0x00, server +0x04; socketThread below stores both).
struct ReceiveThreadParam {
    int fd;                 // +0x00
    NetworkServer *server;  // +0x04
};

void *receiveThread(void *param);
void *socketThread(void *param);

} // namespace ffsdk

// ADDRESS: FIRMWAREEXE 0x00279b48
// SYMBOL: _ZN5ffsdk12socketThreadEPv
void *ffsdk::socketThread(void *param)
{
    NetworkServer *server = static_cast<NetworkServer *>(param);
    if (!server) {
        __assert_fail("server", "src/NetworkServer.cpp", 321, __PRETTY_FUNCTION__);
    }
    int ret = 0;
    struct timeval tv;
    void *retval;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(struct sockaddr_in);
    fd_set fds;

    while (true) {
        FD_ZERO(&fds);
        FD_SET(server->m_fd, &fds);
        tv.tv_sec = 30;
        tv.tv_usec = 0;

        std::vector<pthread_t>::iterator it = server->m_conns.begin();
        while (it != server->m_conns.end()) {
            if (Utils::isThreadExists(*it)) {
                ++it;
            } else {
                pthread_join(*it, &retval);
                server->m_conns.erase(it);
            }
        }

        ret = select(server->m_fd + 1, &fds, NULL, NULL, &tv);
        if (ret < 0) {
            fprintf(stderr, "src/NetworkServer.cpp[%d]: socketThread: select fail, %s\n",
                    351, strerror(errno));
            continue;
        } else if (ret == 0) {
            continue;
        }
        if (FD_ISSET(server->m_fd, &fds)) {
            int clientFd = accept(server->m_fd, reinterpret_cast<struct sockaddr *>(&addr), &addrlen);
            if (clientFd <= 0) {
                fprintf(stderr, "src/NetworkServer.cpp[%d]: socketThread: accept error, %s\n",
                        361, strerror(errno));
                continue;
            }

            FileHandle fh(clientFd, true);
            if (server->m_conns.size() < server->maxConnection()) {
                ReceiveThreadParam *p = new ReceiveThreadParam();
                p->fd = clientFd;
                p->server = server;
                pthread_t tid;
                if ((ret = Utils::createThread(&tid, receiveThread, p, 0x100000)) != 0) {
                    fprintf(stderr, "src/NetworkServer.cpp[%d]: socketThread: create thread fail, %i\n",
                            372, ret);
                    char msg[] = "create working thread fail, goodbye";
                    send(clientFd, msg, strlen(msg), 0);
                    delete p;
                } else {
                    server->m_conns.push_back(tid);
                }
            } else {
                fprintf(stderr, "src/NetworkServer.cpp[%d]: socketThread: max connection arrived, exit\n",
                        381);
                char msg[] = "max connection arrived, goodbye";
                send(clientFd, msg, strlen(msg), 0);
            }
            fh.setAutoClose(false);
        }
    }
}
