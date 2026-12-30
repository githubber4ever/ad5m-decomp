#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdlib>
#include <string>
#include <unistd.h>

namespace WIFINAMESPACE {

static const char *__attribute__((used)) s_rodata_anchor_wsr() { return __func__; }

static bool waitScanResultsEvent(const std::string &iface, int timeoutMs)
{
    QProcess proc;
    QStringList args;
    args << "-i" << QString::fromStdString(iface);
    proc.start("wpa_cli", args);
    if (!proc.waitForStarted(3000)) {
#line 438
        qCritical() << __func__ << __LINE__ << "wpa_cli start failed";
        return false;
    }

    proc.write("scan\n");
    if (!proc.waitForBytesWritten(2000)) {
#line 445
        qCritical() << __func__ << __LINE__ << "write scan failed";
        proc.kill();
        proc.waitForFinished(1000);
        return false;
    }

    QByteArray buf;
    qint64 waited = 0;
    while (waited < timeoutMs) {
        if (proc.waitForReadyRead(200)) {
            buf.append(proc.readAll());
            if (buf.indexOf("CTRL-EVENT-SCAN-RESULTS") != -1) {
#line 458
                qDebug() << __func__ << __LINE__ << "scan results event ok, waited:"
                         << waited << "ms";
                proc.write("quit\n");
                proc.waitForFinished(1000);
                return true;
            }
        }
        waited += 200;
    }

#line 467
    qWarning() << __func__ << __LINE__ << "wait scan results event timeout";
    proc.kill();
    proc.waitForFinished(1000);
    return false;
}

// ADDRESS: FIRMWAREEXE 0x000da798
// SYMBOL: _ZN13WIFINAMESPACEL16runWpaScanRoundsERKSsi.constprop.10
static bool runWpaScanRounds(const std::string &iface, int maxRounds)
{
    bool ok = false;
    for (int round = 0; round < maxRounds; ++round) {
        if (round == 0) {
            std::system(("wpa_cli -i " + iface + " bss_flush 0").c_str());
            sleep(1);
        }
        if (waitScanResultsEvent(iface, 10000)) {
            ok = true;
        } else {
#line 488
            qWarning() << __func__ << __LINE__ << "wait scan event failed, round:" << round;
            if (round < maxRounds - 1)
                sleep(2);
        }
        sleep(1);
    }
    return ok;
}

} // namespace WIFINAMESPACE

// UNPROMOTED-CTX: keep std::operator+(const char*, const std::string&) and
// std::string::append(const char*) out-of-line as in the stock Wifi.cpp TU.
std::string _ctx_str_concat(const std::string &s, const char *prefix, const char *suffix)
{
    std::string r = prefix + s;
    r.append(suffix);
    r.append(suffix);
    return r;
}

bool _ctx_call_runWpaScanRounds(const std::string &iface)
{
    return WIFINAMESPACE::runWpaScanRounds(iface, 2);
}

bool _ctx_call_runWpaScanRounds2(const std::string &iface)
{
    return WIFINAMESPACE::runWpaScanRounds(iface, 2);
}
