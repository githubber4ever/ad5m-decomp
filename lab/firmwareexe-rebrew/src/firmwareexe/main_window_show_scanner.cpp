#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <iostream>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) s_show_scanner_rodata_anchor() { return __func__; }

class Scanner : public QDialog {
public:
    static Scanner *instScanner;
    char pad[0x4c - sizeof(QDialog)];
    Scanner(QString dev, QWidget *parent = 0);
};

class MainWindow : public QMainWindow {
public:
    void showScanner();
};

// ADDRESS: FIRMWAREEXE 0x00056de8
// SYMBOL: _ZN10MainWindow11showScannerEv
void MainWindow::showScanner() {
    constexpr size_t readSize = 20;
    constexpr size_t commandSize = 64;
    QString eventPath;
    for (int i = 1; i < 8; ++i) {
        char buffer[readSize + commandSize];
        // The read terminator can reuse the first command byte after popen.
        char *cmd = buffer + readSize;
        sprintf(cmd, "cat /sys/class/input/event%d/device/name", i);
        FILE *fp = popen(cmd, "r");
        if (__builtin_expect(fp == nullptr, 0)) {
            qWarning() << "../source/mainWindow.cpp" << __FUNCTION__ << "popen file error";
            continue;
        }
        char *buf = buffer;
        memset(buf, 0, readSize);
        while (!feof(fp)) {
            size_t n = fread(buf, 1, readSize, fp);
            if (ferror(fp)) {
                std::cout << "fread error: " << strerror(errno) << std::endl;
            }
            buf[n] = '\0';
        }
        pclose(fp);
        qDebug() << "input device name:" << QString(buf).trimmed();
        {
            const QString deviceName(buf);
            if (!deviceName.contains(QString("Barcode Reader")) &&
                !deviceName.contains(QString("HID"))) {
                continue;
            }
            eventPath = "/dev/input/event" + QString("%1").number(i);
        }
        Scanner::instScanner = new Scanner(eventPath, 0);
        Scanner::instScanner->QDialog::exec();
        break;
    }
    QTimer::singleShot(10, this, "1firstMainShow()");
}
