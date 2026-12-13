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

namespace ffsdk {

class FileHandle {
public:
    int m_fd;
    bool m_autoClose;
    FileHandle(int fd, bool autoClose);
    ~FileHandle();
    void setAutoClose(bool autoClose);
};

class Utils {
public:
    static bool isThreadExists(pthread_t tid);
    static int createThread(pthread_t *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
};

class NetworkServer {
public:
    uint8_t pad0[0x24];
    int m_fd;
    uint8_t pad1[0x2c - 0x28];
    std::vector<pthread_t> m_threads;

    size_t maxConnection();
};

struct ReceiveThreadParam {
    int fd;
    NetworkServer *server;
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

        std::vector<pthread_t>::iterator it = server->m_threads.begin();
        while (it != server->m_threads.end()) {
            if (Utils::isThreadExists(*it)) {
                ++it;
            } else {
                pthread_join(*it, &retval);
                it = server->m_threads.erase(it);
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
            if (server->m_threads.size() < server->maxConnection()) {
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
                    server->m_threads.push_back(tid);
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
