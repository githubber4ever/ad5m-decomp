#include <QtCore/QDebug>
#include <QtCore/QString>

#include <cstdio>
#include <string>
#include <unistd.h>

namespace WIFINAMESPACE {

// ADDRESS: FIRMWAREEXE 0x000da508
// SYMBOL: _ZN13WIFINAMESPACEL13waitWlanReadyERKSsii.constprop.4
static int waitWlanReady(const std::string &iface, int timeoutMs, int intervalMs)
{
    bool ifaceSeen = false;
    for (int waited = 0; waited < timeoutMs; waited += intervalMs) {
        if (access(("/sys/class/net/" + iface).c_str(), F_OK) == 0) {
            ifaceSeen = true;
            std::string cmd = "wpa_cli -i " + iface + " status 2>/dev/null";
            FILE *fp = popen(cmd.c_str(), "r");
            if (fp != nullptr) {
                char buf[256];
                std::string output;
                while (fgets(buf, sizeof(buf), fp) != nullptr)
                    output += buf;
                pclose(fp);
                if (!output.empty()) {
#line 417
                    qDebug() << __func__ << __LINE__ << "wlan ready, waited:" << waited << "ms";
                    return 0;
                }
            }
        }
        usleep(intervalMs * 1000);
    }
#line 425
    qWarning() << __func__ << __LINE__ << "wlan ready timeout:" << QString::fromStdString(iface)
               << "ifaceSeen:" << ifaceSeen;
    return ifaceSeen ? 2 : 1;
}

// Keep .constprop.63 specialization and __func__ off .rodata+0.
static const char *__attribute__((used)) s_rodata_anchor_wwr() { return __func__; }

} // namespace WIFINAMESPACE

int _ctx_call_waitWlanReady(const std::string &iface)
{
    return WIFINAMESPACE::waitWlanReady(iface, 10000, 1000);
}
