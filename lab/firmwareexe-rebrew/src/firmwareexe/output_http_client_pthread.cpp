#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_output_http_client_rodata_anchor() { return __func__; }

struct global_control_camera {
    unsigned char *buf;          // +0x00
    int size;                    // +0x04
    unsigned int client_count;   // +0x08
    pthread_mutex_t client_mtx;  // +0x0c (24 bytes -> +0x24)
    pthread_mutex_t db;          // +0x24 (24 bytes -> +0x3c)
    uint32_t pad_3c;             // +0x3c
    pthread_cond_t db_update;    // +0x40 (48 bytes -> +0x70)
    struct timeval timestamp;    // +0x70 (tv_sec +0x70, tv_usec +0x74)
};

struct HttpClientInfo {
    pthread_t thread_id;             // +0x00
    int fd;                          // +0x04
    global_control_camera *pglobal;  // +0x08
    int running;                     // +0x0c
};

struct ClientCleanupArg {
    HttpClientInfo *client;
    global_control_camera *pglobal;
    bool *locked;
};

void client_cleanup(void *arg);
int write_with_timeout(int fd, const void *buf, size_t count, int timeout_sec);

// ADDRESS: FIRMWAREEXE 0x0022ea7c
// SYMBOL: _Z14client_pthreadPv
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
