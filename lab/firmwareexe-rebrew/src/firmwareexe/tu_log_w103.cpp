#include <stdlib.h>
#include <unistd.h>

#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_logcopy_w95_rodata_anchor() { return __func__; }

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class AppClient {
public:
    void deleteLogFile(QString path);
    bool logFileUpload(QString path);
};

// ADDRESS: FIRMWAREEXE 0x001d01c0
// SYMBOL: _ZL19pthreadCopyLogfilesPv
static void *__attribute__((used)) pthreadCopyLogfiles(void *arg) {
    AppClient *appClient = (AppClient *)arg;
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineName = "Adventurer5MPro";
    QString zipFile = "/data/" + machineName + "-" + sn + "-log.zip";
    appClient->deleteLogFile(zipFile);
    QString cmd = "zip -r -P'FFP0286&*%root' /data/" + machineName + "-" + sn + "-log.zip /data/logFiles/*.log";
    int ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qDebug() << __FUNCTION__ << " \xE5\x8E\x8B\xE7\xBC\xA9\xE5\x91\xBD\xE4\xBB\xA4\xE6\x89\xA7\xE8\xA1\x8C\xE7\xBB\x93\xE6\x9E\x9C ret: " << ret;
    sync();
    sleep(1);
    appClient->logFileUpload("/data/" + machineName + "-" + sn + "-log.zip");
    return NULL;
}

#ifdef S27_STR_PAD
extern void _s27_sink(const std::string &);
void _s27_str_pad_0(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
#if S27_STR_PAD >= 2
void _s27_str_pad_1(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
#endif
#if S27_STR_PAD >= 4
void _s27_str_pad_2(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
void _s27_str_pad_3(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
#endif
#if S27_STR_PAD >= 8
void _s27_str_pad_4(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
void _s27_str_pad_5(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
void _s27_str_pad_6(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
void _s27_str_pad_7(const char *s) { std::string a(s), b(s), c(s), d(s); _s27_sink(a); _s27_sink(b); _s27_sink(c); _s27_sink(d); }
#endif
#endif
