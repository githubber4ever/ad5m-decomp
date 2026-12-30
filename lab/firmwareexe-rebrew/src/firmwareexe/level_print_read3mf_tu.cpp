// Clean-room TU push copy for 0x000a7c60, 0x000a8898, 0x000a91c4 (0 tags)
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

int savePrinterCfg() {
    QString src = "/opt/config/printer.base.cfg";
    QString dst = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(src);
    QFile dstFile(dst);
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    if (QFile::copy(src, dst)) {
        QStringList lines;
        QString line;
        dstFile.open(QIODevice::ReadOnly);
        while (!dstFile.atEnd()) {
            line = dstFile.readLine();
            line.indexOf("#AutoCalibration");
            lines.append(line);
        }
        sync();
        dstFile.close();
    }
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    sync();
    return 0;
}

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

    QStringList lines;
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

    if (levelFile.open(QIODevice::ReadWrite)) {
        while (!levelFile.atEnd()) {
            line = levelFile.readLine();
            lines.append(line);
        }
        sync();
        levelFile.close();

        if (printerOpened) {
            tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
            for (int i = 0; i < lines.size(); ++i) {
                tmpFile.write(lines.at(i).toStdString().c_str());
                qDebug() << __FUNCTION__ << " data: " << lines.at(i);
            }
            sync();
            tmpFile.close();
            sync();

            if (printerFile.exists()) {
                printerFile.remove();
                sync();
            }

            for (int i = 0; i < 5; ++i) {
                bool ret = QFile::rename(tmpPath, printerPath);
                qDebug() << "rename ret: " << ret;
                sync();
                sleep(1);
                if (ret) {
                    break;
                }
            }
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000a91c4
// SYMBOL: _Z13read3mfConfig7QStringR4QMapIi8MFConfigE
int read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap) {
    configMap.clear();
    MFConfig cfg;
    QFile file(filePath);
    QString line;
    QString gcodeFile;
    QString thumbnailFile;
    if (file.open(QIODevice::ReadOnly)) {
        bool inPlate = false;
        int index = 0;
        while (!file.atEnd()) {
            line = file.readLine().trimmed();
            if (line.contains("<plate>")) {
                inPlate = true;
                continue;
            }
            if (line.contains("</plate>")) {
                inPlate = false;
                configMap.insert((const int)index, cfg);
                ++index;
                continue;
            }
            if (inPlate) {
                if (line.contains("key=\"plater_id\"")) {
                    int start = line.indexOf("value=") + 7;
                    QString s = line.mid(start, line.length() - start - 3);
                    cfg.platerId = s.toInt();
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
    }
    file.close();
    for (int i = 0; i < configMap.size(); ++i) {
        MFConfig info = configMap.value(i);
        qDebug() << " plater_id:" << info.platerId;
        qDebug() << " gcode_file:" << info.gcodeFile;
        qDebug() << " thumbnail_file:" << info.thumbnailFile;
        qDebug() << "\n";
    }
    return 0;
}

void resetInitialAngle() {
    QString srcPath = "/opt/config/printer.base.cfg";
    QString tmpPath = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(srcPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    if (QFile::copy(srcPath, tmpPath)) {
        QStringList lines;
        QString line;
        tmpFile.open(QIODevice::ReadOnly);
        bool modified = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("initial_angle:90")) {
                lines.append("initial_angle:115\n");
                modified = true;
            } else {
                lines.append(line);
            }
        }
        sync();
        tmpFile.close();

        if (modified) {
            tmpFile.open(QIODevice::WriteOnly | QIODevice::Truncate);
            for (int i = 0; i < lines.size(); ++i) {
                tmpFile.write(lines.at(i).toStdString().c_str());
            }
            sync();
            tmpFile.close();
            sync();
            if (srcFile.exists()) {
                srcFile.remove();
                sync();
            }
            int retry = 5;
            while (retry > 0) {
                bool ret = QFile::rename(tmpPath, srcPath);
                qDebug() << "rename ret: " << ret;
                sync();
                sleep(1);
                if (ret) {
                    break;
                }
                retry--;
            }
        }
    }
    sync();
}
