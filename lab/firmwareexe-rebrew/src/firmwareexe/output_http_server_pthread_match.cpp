#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_output_http_complete_rodata_anchor() { return __func__; }

struct global_control_camera {
    unsigned char *buf;          // +0x00
    int size;                    // +0x04
    unsigned int client_count;   // +0x08
    pthread_mutex_t client_mtx;  // +0x0c (24 bytes -> +0x24)
    pthread_mutex_t db;          // +0x24 (24 bytes -> +0x3c)
    uint32_t pad_3c;             // +0x3c
    pthread_cond_t db_update;    // +0x40 (48 bytes -> +0x70)
    struct timeval timestamp;    // +0x70
};

struct HttpServerInfo {
    pthread_t thread_id;         // +0x00
    int m_socket_fd;             // +0x04
    volatile int running;        // +0x08
};

struct HttpClientInfo {
    pthread_t thread_id;             // +0x00
    int fd;                          // +0x04
    global_control_camera *pglobal;  // +0x08
    volatile int running;            // +0x0c
};

struct ClientCleanupArg {
    HttpClientInfo *client;
    global_control_camera *pglobal;
    bool *locked;
};

class OutputHttp {
public:
    OutputHttp(global_control_camera *pglobal);
    ~OutputHttp();

    global_control_camera *getUserBufferInfo();
    HttpClientInfo *getHttPrivateData();
    int startHttpServerPthread();
    void clearStreamerClient();
    int stopHttpServerPthread();

    HttpServerInfo m_httpserver;        // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;        // +0x0c (16 bytes)
    global_control_camera *m_userBuf;   // +0x1c
};

void *server_pthread(void *arg);
void *client_pthread(void *arg);

// COPY-ADDR: 0x0022be2c
global_control_camera *OutputHttp::getUserBufferInfo() {
    return m_userBuf;
}

// COPY-ADDR: 0x0022be30
HttpClientInfo *OutputHttp::getHttPrivateData() {
    return &m_httpclient;
}

// COPY-ADDR: 0x0022be34
void server_early_exit(OutputHttp *outputHttp, int server_fd) {
    if (server_fd >= 0) {
        close(server_fd);
    }
    if (outputHttp) {
        outputHttp->m_httpserver.running = 0;
    }
}

// COPY-ADDR: 0x0022be48
OutputHttp::OutputHttp(global_control_camera *pglobal) {
    qCritical() << "../source/videoStreamer/OutputHttp.cpp" << "OutputHttp";
    memset(this, 0, sizeof(OutputHttp));
    m_userBuf = pglobal;
    m_httpclient.pglobal = pglobal;
    m_httpclient.fd = -1;
}

// COPY-ADDR: 0x0022bff0
void server_cleanup(void *arg) {
    if (!arg)
        return;
    HttpServerInfo *server = (HttpServerInfo *)arg;
    qCritical() << __FUNCTION__ << 153 << " m_httpserver.m_socket_fd: " << server->m_socket_fd;
    server->running = 0;
    if (server->m_socket_fd >= 0) {
        close(server->m_socket_fd);
        server->m_socket_fd = -1;
    }
}

// COPY-ADDR: 0x0022c1f8
void client_cleanup(void *arg) {
    if (!arg)
        return;
    ClientCleanupArg *ctx = (ClientCleanupArg *)arg;
    if (ctx->locked && ctx->pglobal && *ctx->locked) {
        pthread_mutex_unlock(&ctx->pglobal->db);
        *ctx->locked = false;
    }
    if (!ctx->client)
        return;
    qCritical() << __FUNCTION__ << 299 << "client fd:" << ctx->client->fd;
    if (ctx->client->fd >= 0) {
        close(ctx->client->fd);
        ctx->client->fd = -1;
    }
    ctx->client->running = 0;
}

// COPY-ADDR: 0x0022c428
int write_with_timeout(int fd, const void *buf, size_t count, int timeout_sec) {
    fd_set write_fds;
    struct timeval tv;
    FD_ZERO(&write_fds);
    FD_SET(fd, &write_fds);
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;

    int ret = select(fd + 1, NULL, &write_fds, NULL, &tv);
    if (ret > 0) {
        ssize_t written = write(fd, buf, count);
        if (written < 0) {
            qCritical() << "write_with_timeout Send failed ";
        }
        return written;
    }
    qCritical() << "write_with_timeout Send time out ";
    return -1;
}

// COPY-ADDR: 0x0022c704
int OutputHttp::startHttpServerPthread() {
    qCritical() << __FUNCTION__ << 55;
    if (m_httpserver.thread_id == 0) {
        pthread_attr_t attr;
        size_t stack_size;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
        m_httpserver.running = 1;
        if (pthread_create(&m_httpserver.thread_id, &attr, server_pthread, this) != 0) {
            pthread_attr_destroy(&attr);
            m_httpserver.running = 0;
            qCritical() << __FUNCTION__ << 68 << "create camera image thread error.";
            return -1;
        }
        pthread_attr_getstacksize(&attr, &stack_size);
        pthread_attr_destroy(&attr);
        qDebug() << __FUNCTION__ << 73 << "pthread size: " << stack_size;
        pthread_detach(m_httpserver.thread_id);
    }
    return 0;
}

// COPY-ADDR: 0x0022cbe8
void OutputHttp::clearStreamerClient() {
    qCritical() << __FUNCTION__ << 312;
    global_control_camera *pglobal = m_userBuf;
    qCritical() << __FUNCTION__ << 318 << "m_http_client_fd: " << m_httpclient.fd;
    if (m_httpclient.thread_id != 0 && m_httpclient.running) {
        pthread_cancel(m_httpclient.thread_id);
        for (int i = 0; i < 20 && m_httpclient.running; i++) {
            usleep(50000);
        }
        if (m_httpclient.running) {
            qCritical() << __FUNCTION__ << 325 << "client thread still alive, pid:" << m_httpclient.thread_id;
        }
        m_httpclient.thread_id = 0;
    }
    if (m_httpclient.fd > 0) {
        close(m_httpclient.fd);
    }
    m_httpclient.fd = -1;
    if (pglobal) {
        pthread_mutex_lock(&pglobal->client_mtx);
        pglobal->client_count = 0;
        pthread_mutex_unlock(&pglobal->client_mtx);
    }
}

// COPY-ADDR: 0x0022d0ec
int OutputHttp::stopHttpServerPthread() {
    qCritical() << __FUNCTION__ << 82;
    global_control_camera *camera = m_userBuf;

    if (m_httpserver.thread_id) {
        if (m_httpserver.running) {
            pthread_cancel(m_httpserver.thread_id);
            for (int remaining = 20; remaining && m_httpserver.running; --remaining) {
                usleep(50000);
            }
            if (m_httpserver.running) {
                qCritical() << __FUNCTION__ << 94 << "server thread still alive, pid:"
                            << m_httpserver.thread_id;
            }
        }
        m_httpserver.thread_id = 0;
    }
    if (m_httpserver.m_socket_fd > 0) {
        qCritical() << __FUNCTION__ << 101 << "m_httpserver: " << m_httpserver.m_socket_fd;
        close(m_httpserver.m_socket_fd);
    }
    m_httpserver.m_socket_fd = -1;

    if (m_httpclient.thread_id && m_httpclient.running) {
        pthread_cancel(m_httpclient.thread_id);
        for (int remaining = 20; remaining && m_httpclient.running; --remaining) {
            usleep(50000);
        }
        if (m_httpclient.running) {
            qCritical() << __FUNCTION__ << 117 << "client thread still alive, pid:"
                        << m_httpclient.thread_id;
        }
        m_httpclient.thread_id = 0;
    }
    if (m_httpclient.fd > 0) {
        qCritical() << __FUNCTION__ << 123 << "m_http_client_fd: " << m_httpclient.fd;
        close(m_httpclient.fd);
    }
    m_httpclient.fd = -1;

    if (camera) {
        pthread_mutex_lock(&camera->client_mtx);
        camera->client_count = 0;
        pthread_mutex_unlock(&camera->client_mtx);
    }
    return 0;
}

// COPY-ADDR: 0x0022d9e8
OutputHttp::~OutputHttp() {
    qCritical() << __FUNCTION__ << 47;
    stopHttpServerPthread();
}

// COPY-ADDR: 0x0022db38
// ADDRESS: FIRMWAREEXE 0x0022db38
// SYMBOL: _Z14server_pthreadPv
void *server_pthread(void *arg) {
    OutputHttp *outputHttp = (OutputHttp *)arg;
    if (outputHttp == NULL) {
        qCritical() << __FUNCTION__ << 176 << "outputHttp is nullptr";
        return NULL;
    }

    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    int opt = 1;
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    qDebug() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__;

    int server_fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (server_fd != -1) {
        if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
            perror("setsockopt error\n");
            if (server_fd >= 0) close(server_fd);
            outputHttp->m_httpserver.running = 0;
            return NULL;
        }
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(8080);
        if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("bind");
            if (server_fd >= 0) close(server_fd);
            outputHttp->m_httpserver.running = 0;
            return NULL;
        }
        if (__builtin_expect(listen(server_fd, 1) == -1, 0)) {
            perror("listen");
            goto err_exit;
        }
        outputHttp->m_httpserver.m_socket_fd = server_fd;
        pthread_cleanup_push(server_cleanup, &outputHttp->m_httpserver);

        while (1) {
            int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
            if (client_fd == -1) {
                qCritical() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__ << "accept error";
                continue;
            }
            memset(buffer, 0, sizeof(buffer));
            int read_len = read(client_fd, buffer, sizeof(buffer));
            if (read_len <= 0) {
                close(client_fd);
                qCritical() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__ << "read accept error";
                continue;
            }
            if (strstr(buffer, "GET /?action=stream") == NULL) {
                qCritical() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__
                            << "format accept error:" << QString(buffer);
                continue;
            }
            if (outputHttp->m_httpclient.fd < 0) {
                if (outputHttp->m_httpclient.thread_id != 0)
                    outputHttp->m_httpclient.thread_id = 0;
            }
            if (outputHttp->m_userBuf->client_count >= 1) {
                qCritical() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__ << "client >= 1"
                            << client_fd;
                close(client_fd);
                continue;
            }
            if (__builtin_expect(outputHttp->m_httpclient.fd >= 0, 1))
                continue;
            outputHttp->m_httpclient.fd = client_fd;
            pthread_attr_t attr;
            pthread_attr_init(&attr);
            pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
            outputHttp->m_httpclient.running = 1;
            if (pthread_create(&outputHttp->m_httpclient.thread_id, &attr, client_pthread, &outputHttp->m_httpclient) != 0) {
                outputHttp->m_httpclient.running = 0;
                outputHttp->m_httpclient.thread_id = 0;
                qCritical() << __FUNCTION__ << 265 << "create client thread error.";
            }
            size_t stack_size;
            pthread_attr_getstacksize(&attr, &stack_size);
            pthread_attr_destroy(&attr);
            qDebug() << __FUNCTION__ << 269 << "pthread size: " << (unsigned int)stack_size;
            pthread_detach(outputHttp->m_httpclient.thread_id);
        }

        pthread_cleanup_pop(1);
        return NULL;
    } else {
        perror("socket");
        outputHttp->m_httpserver.running = 0;
        return NULL;
    }
err_exit:
    if (server_fd >= 0) close(server_fd);
    outputHttp->m_httpserver.running = 0;
    return NULL;
}

// COPY-ADDR: 0x0022ea7c
void *client_pthread(void *arg) {
    HttpClientInfo *client = (HttpClientInfo *)arg;
    if (client == NULL) {
        qCritical() << __FUNCTION__ << 365 << "httpclient is nullptr";
        return NULL;
    }
    global_control_camera *pglobal = client->pglobal;
    if (pglobal == NULL) {
        qCritical() << __FUNCTION__ << 370 << "global_control is nullptr";
        if (client->fd >= 0) {
            close(client->fd);
            client->fd = -1;
        }
        client->running = 0;
        return NULL;
    }

    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    qCritical() << __FUNCTION__ << 381;

    pthread_mutex_lock(&pglobal->client_mtx);
    pglobal->client_count++;
    pthread_mutex_unlock(&pglobal->client_mtx);

    qCritical() << __FUNCTION__ << 391 << "preparing header";

    strcpy(buffer,
           "HTTP/1.0 200 OK\r\n"
           "Access-Control-Allow-Origin: *\r\n"
           "Connection: close\r\n"
           "Server: MJPG-Streamer/0.2\r\n"
           "Cache-Control: no-store, no-cache, must-revalidate, pre-check=0, post-check=0, max-age=0\r\n"
           "Pragma: no-cache\r\n"
           "Expires: Mon, 3 Jan 2000 12:34:56 GMT\r\n"
           "Content-Type: multipart/x-mixed-replace;boundary=boundarydonotcross\r\n\r\n"
           "--boundarydonotcross\r\n");
    if (write(client->fd, buffer, strlen(buffer)) < 0) {
        perror("send header");
        if (client->fd >= 0) {
            close(client->fd);
            client->fd = -1;
        }
        client->running = 0;
        pthread_mutex_lock(&pglobal->client_mtx);
        pglobal->client_count--;
        pthread_mutex_unlock(&pglobal->client_mtx);
        return NULL;
    }

    bool locked = false;
    ClientCleanupArg cleanup_arg;
    cleanup_arg.client = client;
    cleanup_arg.pglobal = pglobal;
    cleanup_arg.locked = &locked;

    pthread_cleanup_push(client_cleanup, &cleanup_arg);

    qCritical() << __FUNCTION__ << 421 << "sending stream now. number:" << pglobal->client_count;

    while (1) {
        pthread_testcancel();
        pthread_mutex_lock(&pglobal->db);
        locked = true;
        pthread_cond_wait(&pglobal->db_update, &pglobal->db);
        int frame_size = pglobal->size;
        unsigned char *frame = pglobal->buf;
        sprintf(buffer,
                "Content-Type: image/jpeg\r\nContent-Length: %d\r\nX-Timestamp: %d.%06d\r\n\r\n",
                frame_size, (int)pglobal->timestamp.tv_sec, (int)pglobal->timestamp.tv_usec);
        if (write_with_timeout(client->fd, buffer, strlen(buffer), 5) < 0) {
            perror("write");
            break;
        }
        if (write_with_timeout(client->fd, frame, frame_size, 5) < 0) {
            perror("write");
            break;
        }
        strcpy(buffer, "\r\n--boundarydonotcross\r\n");
        if (write_with_timeout(client->fd, buffer, strlen(buffer), 5) < 0) {
            perror("write");
            break;
        }
        pthread_mutex_unlock(&pglobal->db);
        locked = false;
        usleep(1000);
    }

    pthread_mutex_lock(&pglobal->client_mtx);
    pglobal->client_count--;
    pthread_mutex_unlock(&pglobal->client_mtx);

    pthread_cleanup_pop(1);

    qCritical() << __FUNCTION__ << 469 << "client_pthread stop. number:" << pglobal->client_count;
    return NULL;
}
