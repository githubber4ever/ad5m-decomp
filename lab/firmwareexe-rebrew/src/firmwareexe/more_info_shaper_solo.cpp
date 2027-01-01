// Draft for 0x00091e3c (_ZN8MoreInfo19showInputShaperInfoE7QString)

#include <QtCore/QDebug>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLineEdit>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>

static const char *__attribute__((used)) s_rodata_anchor_mis()
{
    return __func__;
}

namespace Ui {
class MoreInfo {
public:
    char reserved[0x1e4];
    QTextEdit *shaperTextEdit;
    QToolButton *startY;
    QToolButton *setX;
    QToolButton *setY;
    QLineEdit *xLineEdit;
    QLineEdit *yLineEdit;
};
} // namespace Ui

class MoreInfo : public QDialog {
    Ui::MoreInfo *ui;

public:
    void showInputShaperInfo(QString info);
};

void MoreInfo::showInputShaperInfo(QString info)
{
    qDebug() << __func__ << info;
    ui->shaperTextEdit->append(info);
    if (info.indexOf("Recommended", 0, Qt::CaseInsensitive) == -1) {
        return;
    }

    const QStringList fields = info.split(',', QString::KeepEmptyParts, Qt::CaseSensitive);
    if (fields.size() >= 2) {
        QString type = fields.at(0).trimmed();
        type = type.mid(type.indexOf('=') + 1, type.length()).trimmed();
        qDebug() << "type: " << type;

        QString frequency = fields.at(1).trimmed();
        frequency = frequency.mid(frequency.indexOf('=') + 1, frequency.length())
                        .replace("Hz", "").trimmed();
        qDebug() << "Hz: " << frequency;

        if (info.indexOf("shaper_type_y") != -1) {
            const QString command = "SHAPER_FREQ_Y=" + frequency + " SHAPER_TYPE_Y=" + type;
            ui->yLineEdit->setText(command);
        }
        if (info.indexOf("shaper_type_x") != -1) {
            const QString command = "SHAPER_FREQ_X=" + frequency + " SHAPER_TYPE_X=" + type;
            ui->xLineEdit->setText(command);
        }
    } else {
        ui->shaperTextEdit->append("Recommended ERROR");
    }
}
