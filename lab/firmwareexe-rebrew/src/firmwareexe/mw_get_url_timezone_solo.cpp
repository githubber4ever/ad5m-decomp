#include <stddef.h>
#include <stdint.h>
#include <cstdlib>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QMainWindow>

extern "C" {
typedef void CURL;
typedef int CURLcode;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

static size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    if (!userp) {
        return 0;
    }
    static_cast<std::string *>(userp)->append(static_cast<char *>(contents), realsize);
    return realsize;
}

// Context helper so GCC 4.9.4 outlines std::string::_Rep::_M_dispose into .part.*
static void _h102_s08_force_str_dispose(std::string &a, const std::string &b) {
    a = a + b;
}
const void *_use_h102_s08_str_ctx() { return (const void *)&_h102_s08_force_str_dispose; }

class MainWindow : public QMainWindow {
public:
    QString getLatestVersionNumber(QString &dirPath);
    std::string getUrlTimezone();
    bool setSystemTimezone(const std::string &tz);
};

// UNPROMOTED: FIRMWAREEXE 0x00048ba4
// UNPROMOTED_SYMBOL: _ZN10MainWindow22getLatestVersionNumberER7QString
QString MainWindow::getLatestVersionNumber(QString &dirPath) {
    QString latest("1.0.0");
    QDir dir(dirPath);
    if (!dir.exists()) {
        return latest;
    }
    QDir::Filters filters = QDir::Dirs | QDir::NoDotAndDotDot;
    dir.setFilter(filters);
    QStringList list = dir.entryList(QDir::NoFilter, QDir::NoSort);
    int count = list.size();
    for (int i = 0; i < count; ++i) {
        QString name = list.at(i);
        if (name.count(".") == 2) {
            int latestNum = latest.section(".", 0, 0).toInt() * 100
                          + latest.section(".", 1, 1).toInt() * 10
                          + latest.section(".", 2, 2).toInt();
            int fileNum = name.section(".", 0, 0).toInt() * 100
                        + name.section(".", 1, 1).toInt() * 10
                        + name.section(".", 2, 2).toInt();
            if (fileNum > latestNum) {
                latest = name;
            }
        }
    }
    return latest;
}

static const char *__attribute__((used)) s_rodata_anchor_tz() { return __func__; }

// UNPROMOTED: FIRMWAREEXE 0x0004e6f0
// UNPROMOTED_SYMBOL: _ZN10MainWindow14getUrlTimezoneEv
std::string MainWindow::getUrlTimezone() {
    CURL *curl = curl_easy_init();
    if (!curl) {
#line 1947
        qDebug() << __FUNCTION__ << __LINE__ << "curl_easy_init failed";
        return "";
    }

    std::string response;
    curl_easy_setopt(curl, 10002, "https://ipinfo.io/timezone");
    curl_easy_setopt(curl, 13, 5L);
    curl_easy_setopt(curl, 78, 3L);
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 20011, timezoneWriteCb);
    curl_easy_setopt(curl, 10001, &response);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != 0) {
#line 1963
        qDebug() << __FUNCTION__ << __LINE__ << "request ipinfo failed, res:" << (int)res;
        return "";
    }

    while (!response.empty() &&
           (response[response.size() - 1] == '\n' ||
            response[response.size() - 1] == '\r' ||
            response[response.size() - 1] == ' ')) {
        response.erase(response.size() - 1, 1);
    }

    if (response.empty()) {
        return "";
    }

    for (size_t i = 0; i < response.size(); ++i) {
        char c = response[i];
        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '/' || c == '_' || c == '-')) {
#line 1980
            qDebug() << __FUNCTION__ << __LINE__ << "invalid timezone:" << QString::fromStdString(response);
            return "";
        }
    }

#line 1985
    qDebug() << __FUNCTION__ << __LINE__ << "detected timezone:" << QString::fromStdString(response);
    return response;
}

// CTX-ADDR: FIRMWAREEXE 0x0004ea40
// CTX-SYM: _ZN10MainWindow17setSystemTimezoneERKSs
bool MainWindow::setSystemTimezone(const std::string &tz) {
    if (tz.empty()) {
        return false;
    }

    std::string zonePath = "/usr/share/zoneinfo/" + tz;
    if (!QFile::exists(QString::fromStdString(zonePath))) {
#line 2003
        qDebug() << __func__ << __LINE__ << "zoneinfo not exist:" << QString::fromStdString(zonePath);
        return false;
    }

    std::string cmd = "ln -sf " + zonePath + " /etc/localtime";
    int ret = system(cmd.c_str());
    if (ret != 0) {
#line 2011
        qDebug() << __func__ << __LINE__ << "set timezone failed, ret:" << ret;
        return false;
    }

    setenv("TZ", tz.c_str(), 1);
    tzset();
#line 2019
    qDebug() << __func__ << __LINE__ << "timezone set success:" << QString::fromStdString(tz);
    return true;
}
