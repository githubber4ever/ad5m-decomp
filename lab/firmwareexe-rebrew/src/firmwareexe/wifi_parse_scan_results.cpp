#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QStringList>
#include <list>
#include <string>

QString strToUtf_8(const QString &text);

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};

struct compare_dbm {
    bool operator()(const wifi_ap_t &a, const wifi_ap_t &b) const {
        return a.quality > b.quality;
    }
};

class Wifi : public QObject {
    std::string m_08;
    std::string m_interfaceName;

public:
    int wpaScanResults(std::list<wifi_ap_t> &results);
    static int exec_cmd_get_output(const std::string &cmd, std::string &output);
    void parseScanResults(const QString &output, std::list<wifi_ap_t> &results);
};

// Draft for 0x000d4a6c. Stock copies id from an uninitialized stack slot.
void Wifi::parseScanResults(const QString &output, std::list<wifi_ap_t> &results)
{
    results.clear();
    if (output.isEmpty()) {
        qWarning() << __func__ << 600 << "scan_results empty";
        return;
    }

    const QStringList lines = output.split(QChar('\n'));
    for (auto entry = lines.constBegin(); entry != lines.constEnd(); ++entry) {
        QString line = *entry;
        if (line.endsWith(QChar('\r')))
            line.chop(1);

        const QString trimmed = line.trimmed();
        if (trimmed.isEmpty() || trimmed.startsWith(">") || trimmed.startsWith("<"))
            continue;
        if (trimmed.startsWith("bssid / frequency"))
            continue;

        const int flagsStart = line.indexOf(QChar('['));
        if (flagsStart <= 0)
            continue;

        const QString prefix = line.left(flagsStart).trimmed();
        const QStringList fields = prefix.split(QRegExp("\\s+"));
        if (fields.size() < 3)
            continue;

        const int dbm = fields.at(2).toInt();
        QRegExp flagsPattern("(\\[[^\\]]*\\])+");
        const int flagsLength = flagsPattern.indexIn(line, flagsStart) == flagsStart
            ? flagsPattern.matchedLength() : 0;
        const QString flags = line.mid(flagsStart, flagsLength);
        QString ssid = line.mid(flagsStart + flagsLength);
        if (ssid.startsWith(QChar('\t')))
            ssid = ssid.mid(1);

        if (ssid.trimmed().isEmpty() || ssid.contains("\\x00"))
            continue;

        wifi_ap_t ap;
        ap.id = 0;
        ap.ssid = strToUtf_8(ssid).toStdString();
        ap.quality = static_cast<int>(static_cast<unsigned>(dbm) + 100u);
        if (ap.quality < 0)
            ap.quality = 0;
        else if (ap.quality > 100)
            ap.quality = 100;
        if (flags.contains("EAP") || flags.contains("802.1X"))
            ap.s_1.assign("802.1X", 6);
        else if (flags.contains("WPA2"))
            ap.s_1.assign("WPA2", 4);
        else if (flags.contains("WPA"))
            ap.s_1 = "WPA";
        else
            ap.s_1 = "none";

        qDebug() << __func__ << 677 << "SSid:" << QString::fromStdString(ap.ssid)
                 << " quality:" << ap.quality << " auth:" << QString::fromStdString(ap.s_1);
        results.push_back(ap);
    }

    results.sort(compare_dbm());
    std::list<wifi_ap_t> unique;
    for (const wifi_ap_t &ap : results) {
        auto existing = unique.begin();
        for (; existing != unique.end(); ++existing) {
            if (existing->ssid == ap.ssid)
                break;
        }
        if (__builtin_expect(existing == unique.end(), true))
            unique.push_back(ap);
    }
    results.assign(unique.begin(), unique.end());
}
} // namespace WIFINAMESPACE
