// Draft for 0x000a7c60 _Z20deleteLevelPrintDatav (3,128 B)
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

int deleteLevelPrintData() {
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
                if (!list.at(i).contains("[")) {
                    hasOnlySaveConfig = true;
                } else {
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
    return 0;
}
