#include <QtCore/QDebug>
#include <QtCore/QString>

#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>

extern "C" {
enum CURLcode {
    CURLE_OK = 0,
    CURLE_OUT_OF_MEMORY = 27
};
typedef void CURL;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
int curl_global_init(long flags);
void curl_global_cleanup(void);
}

struct CurlResponseBuf {
    char *data;
    size_t len;
    size_t cap;
};

class AppNetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    int get(const std::string &url, std::string &response);

private:
    long m_timeout;
};

// Keep __FUNCTION__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_get1() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001d3cc0
// SYMBOL: _ZN17AppNetworkManager3getERKSsRSs
int AppNetworkManager::get(const std::string &url, std::string &response)
{
    int ret = 0;
    for (int i = 0; i < 2; ++i) {
        CurlResponseBuf buf;
        buf.data = nullptr;
        buf.len = 0;
        CURL *curl = curl_easy_init();
        if (!curl)
            return ret;
        if (m_timeout > 0)
            curl_easy_setopt(curl, 13, m_timeout);
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 80, 1L);
        curl_easy_setopt(curl, 20011, write_func_common);
        curl_easy_setopt(curl, 10001, &buf);
        CURLcode res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            if (buf.len == 0) {
                response = "";
                ret = 0;
            } else {
                buf.data[buf.len] = '\0';
                response = buf.data;
            }
        } else if (res == CURLE_OUT_OF_MEMORY) {
            curl_global_cleanup();
            curl_global_init(3);
            response = "";
            ret = res;
        } else {
            response = "";
            ret = res;
        }
        if (buf.data)
            free(buf.data);
        if (curl)
            curl_easy_cleanup(curl);
        if (ret != 27)
            break;
        usleep(100000);
        qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__ << " curl url : "
                    << QString().fromStdString(url);
        qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__
                    << " curl error code : " << ret << "  times: " << i;
    }
    return ret;
}
