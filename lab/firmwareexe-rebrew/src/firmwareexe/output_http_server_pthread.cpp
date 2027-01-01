#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_output_http_server_rodata_anchor() { return __func__; }

struct global_control_camera {
    unsigned char *buf;          // +0x00
    int size;                    // +0x04
    int client_count;            // +0x08
    pthread_mutex_t client_mtx;  // +0x0c (24 bytes -> +0x24)
    pthread_mutex_t db;          // +0x24 (24 bytes -> +0x3c)
    uint32_t pad_3c;             // +0x3c
    pthread_cond_t db_update;    // +0x40 (48 bytes -> +0x70)
    struct timeval timestamp;    // +0x70
};

struct HttpServerInfo {
    pthread_t thread_id;         // +0x00
    int m_socket_fd;             // +0x04
    int running;                 // +0x08
};

struct HttpClientInfo {
    pthread_t thread_id;         // +0x00
    int fd;                      // +0x04
    global_control_camera *pglobal; // +0x08
    int running;                 // +0x0c
};

class OutputHttp {
public:
    HttpServerInfo m_httpserver;      // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;      // +0x0c (16 bytes)
    global_control_camera *m_userBuf; // +0x1c
};

void server_cleanup(void *arg);
void *client_pthread(void *arg);

// Draft for 0x0022db38 (_Z14server_pthreadPv)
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
    if (server_fd == -1) {
        perror("socket");
        outputHttp->m_httpserver.running = 0;
        return NULL;
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt error\n");
        goto err_exit;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        goto err_exit;
    }
    if (listen(server_fd, 1) == -1) {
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
            close(client_fd);
            continue;
        }
        int client_count;
        if (outputHttp->m_httpclient.fd >= 0) {
            client_count = outputHttp->m_userBuf->client_count;
            if (client_count == 0)
                continue;
        } else {
            if (outputHttp->m_httpclient.thread_id != 0)
                outputHttp->m_httpclient.thread_id = 0;
            client_count = outputHttp->m_userBuf->client_count;
            if (client_count == 0)
                goto create_client;
        }
        qCritical() << "../source/videoStreamer/OutputHttp.cpp" << __FUNCTION__ << "client >= 1"
                    << client_count;
        close(client_fd);
        continue;

    create_client:
        outputHttp->m_httpclient.fd = client_fd;
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
        outputHttp->m_httpclient.running = 1;
        if (pthread_create(&outputHttp->m_httpclient.thread_id, &attr, client_pthread, &outputHttp->m_httpclient) != 0) {
            outputHttp->m_httpclient.running = 0;
            outputHttp->m_httpclient.thread_id = 0;
            qCritical() << __FUNCTION__ << 265 << "create client thread error.";
        } else {
            size_t stack_size;
            pthread_attr_getstacksize(&attr, &stack_size);
            pthread_attr_destroy(&attr);
            qDebug() << __FUNCTION__ << 269 << "pthread size: " << (unsigned int)stack_size;
            pthread_detach(outputHttp->m_httpclient.thread_id);
        }
    }

    pthread_cleanup_pop(1);
    return NULL;

err_exit:
    if (server_fd >= 0) {
        close(server_fd);
    }
    outputHttp->m_httpserver.running = 0;
    return NULL;
}
