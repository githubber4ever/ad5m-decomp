// Draft for 0x000d7e78 (_ZN13WIFINAMESPACE4Wifi10getCountryEv)

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdio>
#include <sstream>
#include <stdint.h>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor_gc()
{
    return __func__;
}

namespace WIFINAMESPACE {

class Wifi : public QObject {
public:
    std::string m_08; // +0x08
    std::string m_0c; // +0x0c

    static int exec_cmd_get_output(const std::string &cmd, std::string &output);
    std::string getCountry();
};

} // namespace WIFINAMESPACE

std::string WIFINAMESPACE::Wifi::getCountry()
{
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s get country", m_0c.c_str());
    std::string output;
    if (exec_cmd_get_output(cmd, output) != 0) {
        return "";
    }
    std::string line;
    std::istringstream iss(output);
    if (std::getline(iss, line, '\n')) {
        while (!line.empty() && (line[line.size() - 1] == '\n' || line[line.size() - 1] == '\r')) {
            line.erase(line.size() - 1, 1);
        }
    }
    if (line.empty() || line == "FAIL") {
        return "";
    }
    qDebug() << __FUNCTION__ << 1140 << "country:" << QString::fromStdString(line);
    return line;
}
