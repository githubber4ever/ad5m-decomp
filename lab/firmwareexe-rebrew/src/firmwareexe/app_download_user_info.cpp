#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    ~AppRegInfo();
};

class AppNetworkManager {
public:
    int download(const std::string &url, const std::string &path,
                 int (*progress)(void *, double, double, double, double), void *user);
};

class AppClient : public QObject {
public:
    uint8_t pad08[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_net; // +0x3f4

    int getAppRegInfo(AppRegInfo &info);
    void sig_DownloadUserFail();
    void sig_DownloadUserSuccess();
};

static const char *__attribute__((used)) s_rodata_anchor_duit() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001b7d34
// SYMBOL: _Z22downloadUserInfoThreadPv
void *downloadUserInfoThread(void *arg)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << "start";
    AppClient *client = static_cast<AppClient *>(arg);
    AppRegInfo info;
    client->getAppRegInfo(info);
    QString fileName = QString().fromStdString(info.s24);
    fileName = fileName.split("/").last();
    if (fileName.isEmpty()) {
        client->sig_DownloadUserFail();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " fail";
        return nullptr;
    }
    std::string savePath = QString("/root/").toStdString() + fileName.toStdString();
    std::string tmpPath = savePath + ".tmp";
    int ret = client->m_net->download(info.s24, tmpPath, nullptr, client);
    if (ret < 0 || std::rename(tmpPath.c_str(), savePath.c_str()) != 0) {
        std::string cmd = "rm -f " + tmpPath;
        std::system(cmd.c_str());
        client->sig_DownloadUserFail();
        qDebug() << __func__ << 1232 << " fail, ret: " << ret;
    } else {
        client->sig_DownloadUserSuccess();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " success";
    }
    return nullptr;
}

static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static std::string __attribute__((used)) _ctx_spl_0(const char *a, const std::string &b) { return a + b; }
static std::string __attribute__((used)) _ctx_spl_1(const char *a, const std::string &b) { return a + b; }
