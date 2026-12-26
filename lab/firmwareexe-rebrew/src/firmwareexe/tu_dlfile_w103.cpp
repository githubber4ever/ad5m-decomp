#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>

typedef void CURL;
typedef int CURLcode;
typedef int CURLoption;
typedef int64_t curl_off_t;

struct curl_httppost;

extern "C" {
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
CURLcode curl_easy_setopt(CURL *curl, CURLoption option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_global_cleanup(void);
CURLcode curl_global_init(long flags);
int curl_formadd(struct curl_httppost **httppost, struct curl_httppost **last_post, ...);
}

enum {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_NOPROGRESS = 43,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_CONNECTTIMEOUT = 78,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_PROGRESSDATA = 10057,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLOPT_PROGRESSFUNCTION = 20056,
    CURLOPT_RESUME_FROM_LARGE = 30116,
};

#define CURLE_OK 0

typedef int (*ProgressCallback)(void *, double, double, double, double);

class DownLoadFile {
public:
    DownLoadFile(long timeout, long connectTime);
    ~DownLoadFile();
    void abortDownloadFile(bool abort);
    static size_t write_func_file(void *ptr, size_t size, size_t nmemb, void *stream);
    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    long getTimeout();
    int setTimeout(long timeout);
    long getConnectTime();
    int setConnectTime(long timeout);
    int downloadSaveToStr(const char *url, char *out);
    int postFormData(
        const std::string &key, const std::string &bucket, const std::string &acl,
        const std::string &alg, const std::string &cred, const std::string &date,
        const std::string &policy, const std::string &sig,
        std::string url, std::string filePath, char *outBuf);
    int downloadSaveToFile(const std::string &url, const std::string &savePath, ProgressCallback cb, void *userdata);

private:
    long m_timeout;               // +0x00
    long m_connectTime;           // +0x04
    pthread_mutex_t m_timeoutMux; // +0x08
    pthread_mutex_t m_connectMux; // +0x20
    pthread_mutex_t m_abortMux;   // +0x38
    bool m_abort;                 // +0x50
};

// ADDRESS: FIRMWAREEXE 0x0016c7a4
// SYMBOL: _ZN12DownLoadFile18downloadSaveToFileERKSsS1_PFiPvddddES2_
int DownLoadFile::downloadSaveToFile(const std::string &url, const std::string &savePath, ProgressCallback cb, void *userdata)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    std::string partPath = savePath + ".part";

    int ret = -1;
    CURL *curl = NULL;
    int retries = 50;
    FILE *fp = fopen(partPath.c_str(), "ab");
    if (fp) {
        while (retries > 0) {
            curl_off_t pos = ftell(fp);
            if (pos < 0) { curl = NULL; ret = -1; break; }
            curl = curl_easy_init();
            if (!curl) { ret = -1; break; }
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            if (m_timeout > 0) curl_easy_setopt(curl, CURLOPT_TIMEOUT, m_timeout);
            if (m_connectTime > 0) curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, m_connectTime);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_func_file);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
            if (cb != NULL) {
                curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
                curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, cb);
                curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, userdata);
            }
            curl_easy_setopt(curl, CURLOPT_RESUME_FROM_LARGE, pos);
            CURLcode res = curl_easy_perform(curl);
            if (res == CURLE_OK) { ret = 0; break; }
            printf("download failed: %d, will try again\n", res);
            curl_easy_cleanup(curl);
            curl = NULL;
            sleep(1);
            if (m_abort) { ret = -1; break; }
            --retries;
        }
        fclose(fp);
        if (curl) curl_easy_cleanup(curl);
    }
    if (ret == 0) {
        unlink(savePath.c_str());
        rename(partPath.c_str(), savePath.c_str());
        return 0;
    }
    unlink(partPath.c_str());
    return ret;
}

// CONTEXT-ONLY
size_t DownLoadFile::write_func_file(void *ptr, size_t size, size_t nmemb, void *stream)
{
    size_t len = size * nmemb;
    size_t written = fwrite(ptr, 1, len, (FILE *)stream);
    if (written < len) {
        qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__ << "save download file failed.";
        return (size_t)-1;
    }
    return len;
}

// CONTEXT-ONLY
void DownLoadFile::abortDownloadFile(bool abort)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__ << abort;
    pthread_mutex_lock(&m_abortMux);
    m_abort = abort;
    pthread_mutex_unlock(&m_abortMux);
}

// CONTEXT-ONLY
DownLoadFile::DownLoadFile(long timeout, long connectTime)
    : m_timeout(timeout), m_connectTime(connectTime), m_abort(false)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    pthread_mutex_init(&m_timeoutMux, NULL);
    pthread_mutex_init(&m_connectMux, NULL);
    pthread_mutex_init(&m_abortMux, NULL);
}

// CONTEXT-ONLY
DownLoadFile::~DownLoadFile()
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_timeoutMux);
    pthread_mutex_destroy(&m_connectMux);
    pthread_mutex_destroy(&m_abortMux);
}

// CONTEXT-ONLY
int DownLoadFile::postFormData(
    const std::string &key, const std::string &bucket, const std::string &acl,
    const std::string &alg, const std::string &cred, const std::string &date,
    const std::string &policy, const std::string &sig,
    std::string url, std::string filePath, char *outBuf)
{
    struct curl_httppost *post = 0;
    struct curl_httppost *last = 0;
    int ret = -1;
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_formadd(&post, &last, 1, "key", 5, key.c_str(), 17);
        curl_formadd(&post, &last, 1, "bucket", 5, bucket.c_str(), 17);
        curl_formadd(&post, &last, 1, "acl", 5, acl.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Algorithm", 5, alg.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Credential", 5, cred.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Date", 5, date.c_str(), 17);
        curl_formadd(&post, &last, 1, "Policy", 5, policy.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Signature", 5, sig.c_str(), 17);
        curl_formadd(&post, &last, 1, "file", 10, filePath.c_str(), 14, "image/jpeg", 17);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 10024, post);
        curl_easy_setopt(curl, 13, 20L);
        curl_easy_setopt(curl, 78, 5L);
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        if (outBuf) {
            curl_easy_setopt(curl, 20011, write_func_buf);
            curl_easy_setopt(curl, 10001, outBuf);
        }
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// CONTEXT-ONLY
int DownLoadFile::downloadSaveToStr(const char *url, char *out)
{
    int ret = -1;
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, 10002, url);
        if (m_connectTime > 0) {
            curl_easy_setopt(curl, 78, m_connectTime);
        }
        curl_easy_setopt(curl, 64, 0);
        curl_easy_setopt(curl, 81, 0);
        curl_easy_setopt(curl, 20011, write_func_buf);
        curl_easy_setopt(curl, 10001, out);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// CONTEXT-ONLY
int DownLoadFile::setConnectTime(long timeout)
{
    pthread_mutex_lock(&m_connectMux);
    m_connectTime = timeout;
    pthread_mutex_unlock(&m_connectMux);
    return 0;
}

// CONTEXT-ONLY
long DownLoadFile::getConnectTime()
{
    pthread_mutex_lock(&m_connectMux);
    long v = m_connectTime;
    pthread_mutex_unlock(&m_connectMux);
    return v;
}

// CONTEXT-ONLY
int DownLoadFile::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_timeoutMux);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_timeoutMux);
    return 0;
}

// CONTEXT-ONLY
long DownLoadFile::getTimeout()
{
    pthread_mutex_lock(&m_timeoutMux);
    long v = m_timeout;
    pthread_mutex_unlock(&m_timeoutMux);
    return v;
}

// CONTEXT-ONLY
size_t DownLoadFile::write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    memcpy(userdata, ptr, total);
    return total;
}
