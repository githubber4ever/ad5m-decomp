#include <stdint.h>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

namespace Ui {
class ShowCameraPicture {
public:
    QToolButton *back;
};
}

class ShowCameraPicture : public QDialog {
public:
    bool m_bCopying;
    uint8_t pad_15[0x18 - sizeof(QDialog) - 1];
    QList<QString> m_selectedList;
    uint8_t pad_pair[0x04];
    Ui::ShowCameraPicture *ui;
    uint8_t pad_vec[0x0c];
    int m_mode;
    QString m_curPath;
    QToolButton *m_picBtns[4];
    QCheckBox *m_checkBoxes[4];
    void *m_labels[4];
    int m_field68;
    int m_page;
    int m_field70;
    int m_totalSize;
    int m_copiedSize;
    bool m_bSelectMode;
    bool m_bSelectAll;

    void getDiskFileList(QString path, bool isSort);
    void on_back_clicked();
};

static const char *__attribute__((used)) s_rodata_anchor_scpb() { return __func__; }

// Draft for 0x00172168 (_ZN17ShowCameraPicture15on_back_clickedEv)
void ShowCameraPicture::on_back_clicked() {
    m_bSelectAll = false;
    if (m_bSelectMode) {
        if (m_selectedList.isEmpty()) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setVisible(false);
            }
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setChecked(false);
            }
            this->update();
            return;
        }
        if (m_curPath == "/data/camera/jpeg" || m_curPath.contains("/data/camera/video")) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setVisible(false);
            }
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setChecked(false);
            }
            this->update();
            return;
        }
    }
    if (m_curPath == "/data/camera/jpeg" || m_curPath == "/data/camera/video") {
        ui->back->setVisible(false);
        return;
    }
    QDir dir(m_curPath);
    dir.cdUp();
    m_curPath = dir.absolutePath();
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << " search path: " << m_curPath;
    getDiskFileList(m_curPath, true);
    if (m_curPath == "/data/camera/jpeg" || m_curPath == "/data/camera/video") {
        ui->back->setVisible(false);
    }
}
