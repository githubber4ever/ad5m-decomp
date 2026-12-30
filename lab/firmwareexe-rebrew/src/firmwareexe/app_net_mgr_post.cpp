#include <QtCore/QDebug>
#include <QtCore/QString>

#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include <vector>

extern "C" {
enum CURLcode {
    CURLE_OK = 0,
    CURLE_OUT_OF_MEMORY = 27
};
typedef void CURL;
struct curl_slist;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_slist_free_all(struct curl_slist *list);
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
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);

private:
    long m_timeout;
};

// Keep __FUNCTION__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_post() { return __func__; }

// Draft for 0x001d4ba0 _ZN17AppNetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
// ADDRESS: FIRMWAREEXE 0x001d4ba0
// SYMBOL: _ZN17AppNetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
int AppNetworkManager::post(const std::string &url, const std::vector<std::string> &headers,
                            const std::string &body, std::string &response)
{
    int ret = 0;
    for (int i = 0; i < 2; ++i) {
        CurlResponseBuf buf;
        buf.data = nullptr;
        buf.len = 0;
        CURL *curl = curl_easy_init();
        if (!curl) {
            qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__
                        << "curl_easy_init failed";
            return ret;
        }
        struct curl_slist *headerList = nullptr;
        for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it)
            headerList = curl_slist_append(headerList, it->c_str());
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 10002, url.c_str());
        if (headerList)
            curl_easy_setopt(curl, 10023, headerList);
        if (m_timeout > 0)
            curl_easy_setopt(curl, 13, m_timeout);
        curl_easy_setopt(curl, 20011, write_func_common);
        curl_easy_setopt(curl, 10015, body.c_str());
        curl_easy_setopt(curl, 60, static_cast<long long>(body.size()));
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
            qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__
                        << "curl_easy_perform error: " << res;
        }
        if (buf.data)
            free(buf.data);
        if (headerList)
            curl_slist_free_all(headerList);
        if (curl)
            curl_easy_cleanup(curl);
        if (ret != 27)
            break;
        usleep(200000);
        qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__ << " curl url : "
                    << QString().fromStdString(url);
        qCritical() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__
                    << " curl error code : " << ret << "  times: " << i;
    }
    return ret;
}
