#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QMap>
#include <QtCore/QString>

struct MFConfig {
    int platerId;
    QString gcodeFile;
    QString thumbnailFile;
};

static const char *__attribute__((used)) s_rodata_anchor_r3c() { return __func__; }

// Draft for 0x000a91c4 (_Z13read3mfConfig7QStringR4QMapIi8MFConfigE)
void read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap) {
    configMap.clear();
    MFConfig cfg;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    bool inPlate = false;
    QString line;
    QString gcodeFile;
    QString thumbnailFile;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        if (line.contains("<plate>")) {
            inPlate = true;
            continue;
        }
        if (inPlate) {
            if (line.contains("</plate>")) {
                inPlate = false;
                configMap.insert(cfg.platerId, cfg);
                qDebug() << " plater_id:" << cfg.platerId;
                qDebug() << " gcode_file:" << cfg.gcodeFile;
                qDebug() << " thumbnail_file:" << cfg.thumbnailFile;
                qDebug() << "\n";
            } else if (line.contains("key=\"plater_id\"")) {
                int start = line.indexOf("value=") + 7;
                cfg.platerId = line.mid(start, line.length() - start - 3).toInt();
            } else if (line.contains("key=\"gcode_file\"")) {
                int start = line.indexOf("value=") + 7;
                gcodeFile = line.mid(start, line.length() - start - 3);
                cfg.gcodeFile = gcodeFile;
            } else if (line.contains("key=\"thumbnail_file\"")) {
                int start = line.indexOf("value=") + 7;
                thumbnailFile = line.mid(start, line.length() - start - 3);
                cfg.thumbnailFile = thumbnailFile;
            }
        }
    }
    file.close();
}
