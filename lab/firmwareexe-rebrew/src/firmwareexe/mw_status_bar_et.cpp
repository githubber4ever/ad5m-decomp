#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QIcon>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) s_rodata_anchor_sb() { return __func__; }

enum MainWindowBarType {
    Bar_Usb = 0,
    Bar_Wifi = 1,
    Bar_Eth = 2,
    Bar_Hotspot = 3,
    Bar_FlashCloud = 4,
    Bar_PrinterOS = 5,
    Bar_PolarCloud = 6,
    Bar_Camera = 7
};

struct MainWindowBar {
    int type;
    MainWindowBar(int t = 0) : type(t) {}
    bool operator==(const MainWindowBar &other) const { return type == other.type; }
};

extern QString ICON_PATH;

struct PrinterInfo {
    std::string field_00;   // +0x00
    std::string field_04;   // +0x04
    std::string pid;        // +0x08
    std::string sub_pid;    // +0x0c
    std::string sn;         // +0x10
    uint8_t pad14[0x28 - 0x14];
    std::string fw_ver;     // +0x28
    std::string field_2c;   // +0x2c
    int field_30;           // +0x30
};

class CameraRun {
public:
    uint8_t data[0x8];
    bool m_isCameraOpen;    // +0x08 (MainWindow +0x208)
    ~CameraRun();
};

class SerialObject {
public:
    float getNozzleRightRealTemp();
    float getBedRealTemp();
};

class Ui_MainWindow {
public:
    uint8_t pad00[0x60];
    QAbstractButton *label_bar0;     // +0x60
    QAbstractButton *label_bed;      // +0x64
    QAbstractButton *label_extruder; // +0x68
    QAbstractButton *label_bar1;     // +0x6c
    QAbstractButton *label_bar2;     // +0x70
    QAbstractButton *label_bar3;     // +0x74
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;

    SerialObject *m_serial;                // +0x14
    uint8_t pad18[0x100 - 0x18];
    PrinterInfo m_printerInfo;             // +0x100..+0x134
    uint8_t pad134[0x198 - 0x134];
    Ui_MainWindow *ui;                     // +0x198
    uint8_t pad19c[0x1a9 - 0x19c];
    bool m_b_1a9;                          // +0x1a9
    uint8_t pad1aa[0x1b4 - 0x1aa];
    int m_networkType;                     // +0x1b4
    uint8_t pad1b8[0x200 - 0x1b8];
    CameraRun m_cameraRun;                 // +0x200
    uint8_t pad209[0x2bc - 0x209];
    QList<MainWindowBar> m_bars;           // +0x2bc
    QAbstractButton *m_barLabels[4];       // +0x2c0..+0x2d0

    QString getMainNetworkIp();
    int getNetworkType() const { return m_networkType; }
    bool getWifiNoNetStatus();
    void updateStatusBarInfo();
};

// Draft for 0x00056670 (_ZN10MainWindow19updateStatusBarInfoEv)
extern template QList<MainWindowBar>::~QList();
extern template void QList<MainWindowBar>::append(const MainWindowBar &);

void MainWindow::updateStatusBarInfo() {
    m_bars.clear();
    int nozzleTemp = MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp();
    int bedTemp = MainWindow::instMainWindow->m_serial->getBedRealTemp();

    if (nozzleTemp > 50) {
        ui->label_extruder->setIcon(QIcon(ICON_PATH + "main/extruder_red.png"));
    } else {
        ui->label_extruder->setIcon(QIcon(ICON_PATH + "main/extruder_green.png"));
    }

    if (bedTemp > 50) {
        ui->label_bed->setIcon(QIcon(ICON_PATH + "main/bed_red.png"));
    } else {
        ui->label_bed->setIcon(QIcon(ICON_PATH + "main/bed_green.png"));
    }

    if (m_b_1a9) {
        if (!m_bars.contains(MainWindowBar(Bar_Usb))) {
            m_bars.append(MainWindowBar(Bar_Usb));
        }
    }

    if (!getMainNetworkIp().isEmpty()) {
        if (getNetworkType() == 1) {
            if (!m_bars.contains(MainWindowBar(Bar_Wifi))) {
                m_bars.append(MainWindowBar(Bar_Wifi));
            }
        } else if (getNetworkType() == 2) {
            if (!m_bars.contains(MainWindowBar(Bar_Eth))) {
                m_bars.append(MainWindowBar(Bar_Eth));
            }
        } else if (getNetworkType() == 3) {
            if (!m_bars.contains(MainWindowBar(Bar_Hotspot))) {
                m_bars.append(MainWindowBar(Bar_Hotspot));
            }
        }
    }

    if (m_printerInfo.field_30 == 1) {
        if (!m_bars.contains(MainWindowBar(Bar_FlashCloud))) {
            m_bars.append(MainWindowBar(Bar_FlashCloud));
        }
    } else if (m_printerInfo.field_30 == 2) {
        if (!m_bars.contains(MainWindowBar(Bar_PrinterOS))) {
            m_bars.append(MainWindowBar(Bar_PrinterOS));
        }
    } else if (m_printerInfo.field_30 == 3) {
        if (!m_bars.contains(MainWindowBar(Bar_PolarCloud))) {
            m_bars.append(MainWindowBar(Bar_PolarCloud));
        }
    }

    if (m_cameraRun.m_isCameraOpen) {
        if (!m_bars.contains(MainWindowBar(Bar_Camera))) {
            m_bars.append(MainWindowBar(Bar_Camera));
        }
    }

    ui->label_bar0->setVisible(false);
    ui->label_bar1->setVisible(false);
    ui->label_bar2->setVisible(false);
    ui->label_bar3->setVisible(false);

    for (int i = 0; i < m_bars.size(); ++i) {
        switch (m_bars.at(i).type) {
        case Bar_Usb:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/usb.png"));
            break;
        case Bar_Wifi:
            if (getWifiNoNetStatus()) {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "network/no_net.png"));
            } else {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/wifi.png"));
            }
            break;
        case Bar_Eth:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/eth.png"));
            break;
        case Bar_Hotspot:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/hotspot.png"));
            break;
        case Bar_FlashCloud:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/flashcloud.png"));
            break;
        case Bar_PrinterOS:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/printeros.png"));
            break;
        case Bar_PolarCloud:
            qDebug() << __func__ << "polarcloud.png";
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/polarcloud.png"));
            break;
        case Bar_Camera:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/camera.png"));
            break;
        default:
            break;
        }
        m_barLabels[i]->setVisible(true);
    }
}
