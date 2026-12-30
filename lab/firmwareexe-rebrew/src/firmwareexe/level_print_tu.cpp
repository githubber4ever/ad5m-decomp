// Combined TU draft for 0x000a7c60, 0x000a8898, 0x000a91c4 (8,694 B total)
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QString>
#include <QtCore/QStringList>

extern template void QList<QString>::clear();

static const char *__attribute__((used)) s_level_print_rodata_anchor() { return __func__; }

struct MFConfig {
    int platerId;          // +0x00
    QString gcodeFile;     // +0x04
    QString thumbnailFile; // +0x08
};

// ADDRESS: FIRMWAREEXE 0x000a7c60
// SYMBOL: _Z20deleteLevelPrintDatav
void deleteLevelPrintData() {
    QString cfgPath = "/opt/config/printer.cfg";
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";
    QFile cfgFile(cfgPath);
    QFile tmpFile(tmpPath);
    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }
    if (QFile::copy(cfgPath, tmpPath)) {
        QStringList list;
        QString line;
        tmpFile.open(QIODevice::ReadWrite);
        bool isBedMesh = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("[bed_mesh default]")) {
                isBedMesh = true;
                continue;
            }
            if (isBedMesh) {
                if (line.contains("[")) {
                    isBedMesh = false;
                    list.append(line);
                }
            } else {
                list.append(line);
            }
        }
        sync();
        tmpFile.close();
        QString lastLine = list.at(list.length() - 1).trimmed();
        qDebug() << __func__ << "removeAt(list.length() - 1)" << lastLine;
        if (lastLine == "#*#") {
            list.removeAt(list.length() - 1);
        }
        bool hasOnlySaveConfig = false;
        for (int i = 0; i < list.size(); i++) {
            if (list.at(i).contains("SAVE_CONFIG")) {
                hasOnlySaveConfig = true;
            }
            if (hasOnlySaveConfig) {
                if (list.at(i).contains("[")) {
                    hasOnlySaveConfig = false;
                    break;
                }
            }
        }
        if (hasOnlySaveConfig) {
            QStringList tmpList;
            for (int i = 0; i < list.size(); i++) {
                if (list.at(i).contains("SAVE_CONFIG")) {
                    break;
                }
                tmpList.append(list.at(i));
            }
            list.clear();
            for (int i = 0; i < tmpList.size(); i++) {
                list.append(tmpList.at(i));
            }
        }
        tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
        for (int i = 0; i < list.size(); i++) {
            qDebug() << __func__ << list.at(i);
            tmpFile.write(list.at(i).toStdString().c_str());
        }
        sync();
        tmpFile.close();
        sync();
        if (cfgFile.exists()) {
            cfgFile.remove();
            sync();
        }
        for (int i = 0; i < 5; i++) {
            bool ret = QFile::rename(tmpPath, cfgPath);
            qDebug() << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
        }
    }
    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }
}

// Draft for 0x000a8898 _Z17addLevelPrintDatav (2,348 B)
void addLevelPrintData() {
    QString printerPath = "/opt/config/printer.cfg";
    QString levelPath = "/opt/config/levelPrint.cfg";
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";

    QFile printerFile(printerPath);
    QFile levelFile(levelPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    QList<QString> lines;
    QString line;
    bool hasSaveConfig = false;
    bool printerOpened = printerFile.open(QIODevice::ReadWrite);
    if (printerOpened) {
        while (!printerFile.atEnd()) {
            line = printerFile.readLine();
            lines.append(line);
            if (line.contains("SAVE_CONFIG")) {
                hasSaveConfig = true;
            }
        }
        sync();
        printerFile.close();
    }
    if (!hasSaveConfig) {
        lines.append("#\n");
        lines.append("#*# <---------------------- SAVE_CONFIG ---------------------->\n");
        lines.append("#*# DO NOT EDIT THIS BLOCK OR BELOW. The contents are auto-generated.\n");
    }

    if (!levelFile.open(QIODevice::ReadWrite)) {
        return;
    }
    while (!levelFile.atEnd()) {
        line = levelFile.readLine();
        lines.append(line);
    }
    sync();
    levelFile.close();

    if (printerOpened) {
        if (!tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate)) {
            return;
        }
        for (int i = 0; i < lines.size(); ++i) {
            const std::string bytes = lines[i].toStdString();
            if (tmpFile.write(bytes.data(), bytes.size()) != static_cast<qint64>(bytes.size())) {
                return;
            }
            qDebug() << __FUNCTION__ << " data: " << lines[i];
        }
        sync();
        tmpFile.close();
        sync();

        if (printerFile.exists()) {
            printerFile.remove();
            sync();
        }

        int retry = 5;
        while (retry > 0) {
            bool ret = QFile::rename(tmpPath, printerPath);
            qDebug() << __FUNCTION__ << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
            retry--;
        }
    }
}

// Draft for 0x000a91c4 _Z13read3mfConfig7QStringR4QMapIi8MFConfigE (3,218 B)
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
