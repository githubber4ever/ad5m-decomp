#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <list>
#include <pthread.h>
#include <sstream>
#include <stdint.h>
#include <string>
#include <unistd.h>
#include <vector>

extern QString strToUtf_8(const QString &str);

// Forward decls for curl (avoid requiring curl headers)
typedef void CURL;
typedef int CURLcode;
struct curl_slist;
extern "C" {
CURL *curl_easy_init();
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
void curl_global_cleanup();
CURLcode curl_global_init(long flags);
}

static size_t video_write_cb(void *contents, size_t size, size_t nmemb, void *userp) {
    (void)contents; (void)size; (void)nmemb; (void)userp;
    return 0;
}

class Tool {
public:
    static QString strToUtf_8(const QString &str);
};

// ADDRESS: FIRMWAREEXE 0x0015bb94
// SYMBOL: _ZN4Tool10strToUtf_8ERK7QString
QString Tool::strToUtf_8(const QString &str) {
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    char *p = buf;
    int i = 0;
    while (i < str.size()) {
        if (str.at(i) == '\\') {
            QString hex = str.mid(i + 2, 2);
            *p = hex.toUShort(0, 16);
            i += 4;
        } else {
            *p = str.at(i).toLatin1();
            ++i;
        }
        ++p;
    }
    return QString(buf);
}

class VideoNetwork {
public:
    long m_timeout;
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
};

struct VideoMemStruct {
    char *memory;
    size_t size;
};

// UNPROMOTED: FIRMWAREEXE 0x0020f948
// UNPROMOTED_SYMBOL: _ZN12VideoNetwork3getERKSsRKSt6vectorISsSaISsEERSs
int VideoNetwork::get(const std::string &url, const std::vector<std::string> &headers, std::string &response) {
    int ret = 0;
    VideoMemStruct chunk;
    chunk.memory = 0;
    chunk.size = 0;
    CURL *curl = curl_easy_init();
    if (curl) {
        struct curl_slist *slist = 0;
        for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it) {
            slist = curl_slist_append(slist, it->c_str());
        }
        if (slist) {
            curl_easy_setopt(curl, 10023, slist);
        }
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 64, 0);
        curl_easy_setopt(curl, 81, 0);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 80, 1);
        curl_easy_setopt(curl, 20011, video_write_cb);
        curl_easy_setopt(curl, 10001, &chunk);
        CURLcode res = curl_easy_perform(curl);
        if (res == 0) {
            if (chunk.size == 0) {
                response = "";
            } else {
                chunk.memory[chunk.size] = '\0';
                response = chunk.memory;
            }
        } else if (res == 27) {
            curl_global_cleanup();
            curl_global_init(3);
            response = "";
            ret = -1;
        } else {
            response = "";
            ret = -1;
        }
        if (chunk.memory) {
            free(chunk.memory);
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};

static bool __attribute__((noinline)) isCountryKeyLine(const std::string &line)
{
    return line.find("country=") == 0;
}

class Wifi : public QObject {
    Q_OBJECT
public:
    std::string m_08;
    std::string m_0c;
    bool m_wifiStaRunning;
    bool m_wifiApRunning;
    bool m_dhcpTimeout;
    bool m_13;
    pthread_t m_wifiThread;
    int m_18;
    bool m_1c;
    QString m_20;
    QString m_24;
    QList<wifi_ap_t> m_savedList;
    QTimer *m_wifiTimer;
    QMutex m_mutex;
    std::list<wifi_ap_t> m_scanResult;
    QMutex m_3c;
    QMutex m_40;
    bool m_44;
    bool m_45;
    bool m_46;

    void HotPointManager();
    int exec_cmd_get_output(const std::string &cmd, std::string &output);

    int removeSsid(QString ssid);
    std::string getConfigCountry();
};

} // namespace WIFINAMESPACE

// UNPROMOTED: FIRMWAREEXE 0x000d9308
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString
int WIFINAMESPACE::Wifi::removeSsid(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after hotPointManager";
    for (int i = 0; i < m_savedList.size(); ++i) {
        QString cur = QString::fromStdString(m_savedList.at(i).ssid);
        qDebug() << __FUNCTION__ << cur << " will remove: " << ssid << " utf8: " << strToUtf_8(cur);
        if (cur == ssid) {
            char cmd[128];
            snprintf(cmd, 128, "wpa_cli disable_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, 128, "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            strcpy(cmd, "wpa_cli save_config\n");
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            break;
        }
    }
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after for";
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x000d393c
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi16getConfigCountryEv
std::string WIFINAMESPACE::Wifi::getConfigCountry()
{
    std::ifstream ifs("/etc/wpa_supplicant.conf");
    if (!ifs.is_open()) {
        return "";
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1, 1);
        }
        if (isCountryKeyLine(line)) {
            size_t pos = line.find("country=");
            std::string val = line.substr(pos + 8);
            while (!val.empty() && (val[val.size() - 1] == ' ' || val[val.size() - 1] == '\t')) {
                val.erase(val.size() - 1, 1);
            }
            return val;
        }
    }
    return "";
}
