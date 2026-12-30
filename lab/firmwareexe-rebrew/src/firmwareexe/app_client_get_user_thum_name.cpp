#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdint>
#include <string>

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

class AppClient : public QObject {
public:
    void getAppRegInfo(AppRegInfo &info);
    std::string getUserThumName();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_gutn() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001b76a4
// SYMBOL: _ZN9AppClient15getUserThumNameEv
std::string AppClient::getUserThumName()
{
    AppRegInfo info;
    getAppRegInfo(info);
    std::string img;
    try {
        img = info.s24;
    } catch (...) {
        qDebug() << __func__ << "错误：info.UserImage 已损坏！";
        return "";
    }

    if (img.empty()) {
        qDebug() << __func__ << "info.UserImage 为空";
        return "";
    }

    QString url = QString::fromStdString(img);
    url = url.split("/").last();
    qDebug() << "../source/app/appClient.cpp" << __func__ << "最终头像名：" << url;
    return url.toStdString();
}

// Keep std::string::_Rep::_M_dispose out-of-line.
static void __attribute__((used)) _ctx_str_dispose(std::string &a, std::string &b, std::string &c)
{
    std::string t1 = a;
    std::string t2 = b;
    std::string t3 = c;
    t1.clear();
    t2.clear();
    t3.clear();
}
