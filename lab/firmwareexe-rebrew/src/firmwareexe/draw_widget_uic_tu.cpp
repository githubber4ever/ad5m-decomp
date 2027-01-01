// Draft combining Ui_DrawWidget + DrawWidget (0x00244e4c 0.7312, 0x002462b0 0.9935 d=13)
#include <QtGui/QPainter>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QGraphicsOpacityEffect>
#include <QtGui/QMouseEvent>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <deque>
#include <iostream>
#include <string>
#include <vector>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    uint32_t pair_08[2];
    bool b_10;
    std::string s_1;
};

class Print : public QDialog {
public:
    static Print *instPrint;
    void updateExcludeList(QList<EXCLUDE_OBJECT> list);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Ui_DrawWidget {
public:
    QWidget *widget;
    QPushButton *xDec;
    QPushButton *xInc;
    QPushButton *xLeft;
    QPushButton *xRight;
    QPushButton *yDown;
    QPushButton *yUp;
    QToolButton *close;
    QToolButton *set;

    void setupUi(QDialog *DrawWidget);
    void retranslateUi(QDialog *DrawWidget) {
        DrawWidget->setWindowTitle(QApplication::translate("DrawWidget", "Dialog", 0, QApplication::UnicodeUTF8));
        xDec->setText(QString());
        xInc->setText(QString());
        xLeft->setText(QString());
        xRight->setText(QString());
        yDown->setText(QString());
        yUp->setText(QString());
        close->setText(QString());
        set->setText(QString());
    }
};

class DrawWidget : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static DrawWidget *instDrawWidget;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_DrawWidget *ui;
    float m_scaleX;
    float m_scaleY;
    float m_x;
    float m_y;
    QList<EXCLUDE_OBJECT> m_exclude;
    QMutex m_mutex;

    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
    ~DrawWidget();
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
    void on_set_clicked();
    void on_close_clicked();
    void on_xInc_clicked();
    void on_xDec_clicked();
    void mousePressEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);
};

DrawWidget *DrawWidget::instDrawWidget = 0;

// COPY-ADDR: FIRMWAREEXE 0x00039060
// COPY-SYM: _GLOBAL__sub_I__ZN10DrawWidget14instDrawWidgetE
void _draw_widget_init_anchor() {}

// COPY-ADDR: FIRMWAREEXE 0x00246ea8
// COPY-SYM: _ZN13Ui_DrawWidget7setupUiEP7QDialog
void Ui_DrawWidget::setupUi(QDialog *DrawWidget) {
    if (DrawWidget->objectName().isEmpty())
        DrawWidget->setObjectName(QString::fromUtf8("DrawWidget"));
    DrawWidget->resize(800, 480);
    DrawWidget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E"));
    widget = new QWidget(DrawWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(610, 0, 191, 480));
    xDec = new QPushButton(widget);
    xDec->setObjectName(QString::fromUtf8("xDec"));
    xDec->setGeometry(QRect(92, 20, 84, 124));
    xDec->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/dec.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:pressed{\n"
        "background-image: url(:/res/icon/dump/dec_c.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:released{\n"
        "background-image: url(:/res/icon/dump/dec.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xInc = new QPushButton(widget);
    xInc->setObjectName(QString::fromUtf8("xInc"));
    xInc->setGeometry(QRect(2, 20, 84, 124));
    xInc->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/inc.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:pressed{\n"
        "background-image: url(:/res/icon/dump/inc_c.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:released{\n"
        "background-image: url(:/res/icon/dump/inc.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xLeft = new QPushButton(widget);
    xLeft->setObjectName(QString::fromUtf8("xLeft"));
    xLeft->setGeometry(QRect(0, 220, 60, 60));
    xLeft->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/left.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xRight = new QPushButton(widget);
    xRight->setObjectName(QString::fromUtf8("xRight"));
    xRight->setGeometry(QRect(125, 220, 60, 60));
    xRight->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/right.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    yDown = new QPushButton(widget);
    yDown->setObjectName(QString::fromUtf8("yDown"));
    yDown->setGeometry(QRect(63, 251, 60, 60));
    yDown->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/down.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    yUp = new QPushButton(widget);
    yUp->setObjectName(QString::fromUtf8("yUp"));
    yUp->setGeometry(QRect(63, 189, 60, 60));
    yUp->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/up.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(98, 350, 84, 124));
    close->setStyleSheet(QString::fromUtf8(
        "QToolButton{\n"
        "background-image: url(:/res/icon/dump/back.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:pressed{\n"
        "background-image: url(:/res/icon/dump/back_c.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:released{\n"
        "background-image: url(:/res/icon/dump/back.png);\n"
        "border:none;\n"
        "}"));
    close->setIconSize(QSize(72, 72));
    set = new QToolButton(widget);
    set->setObjectName(QString::fromUtf8("set"));
    set->setGeometry(QRect(-1, 350, 84, 124));
    set->setStyleSheet(QString::fromUtf8(
        "QToolButton{\n"
        "background-image: url(:/res/icon/dump/dump.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:pressed{\n"
        "background-image: url(:/res/icon/dump/dump_c.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:released{\n"
        "background-image: url(:/res/icon/dump/dump.png);\n"
        "border:none;\n"
        "}"));
    set->setIconSize(QSize(72, 72));

    retranslateUi(DrawWidget);

    QMetaObject::connectSlotsByName(DrawWidget);
}

void DrawWidget::on_xLeft_clicked() {
    m_x -= 20.0f;
    this->update();
}

void DrawWidget::on_xRight_clicked() {
    m_x += 20.0f;
    this->update();
}

void DrawWidget::on_yUp_clicked() {
    m_y += 20.0f;
    this->update();
}

void DrawWidget::on_yDown_clicked() {
    m_y -= 20.0f;
    this->update();
}

// COPY-ADDR: FIRMWAREEXE 0x00244534
// COPY-SYM: _ZN10DrawWidget14on_set_clickedEv
void DrawWidget::on_set_clicked() {
    int total = 0;
    int skipped = 0;
    for (int i = 0; i < m_exclude.size(); ++i) {
        if (!m_exclude.at(i).b_10) {
            total++;
            if (m_exclude.at(i).b_04) {
                skipped++;
            }
        }
    }
    if (skipped >= total && total > 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Unable to skip the last model."), ConfirmDialog::tr("Ok"));
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->show();
        }
        return;
    }
    if (Print::instPrint) {
        Print::instPrint->updateExcludeList(m_exclude);
    }
    this->close();
}

// COPY-ADDR: FIRMWAREEXE 0x00244684
// COPY-SYM: _ZN10DrawWidget16on_close_clickedEv
void DrawWidget::on_close_clicked() {
    qCritical() << "../source/dialog/drawWidget.cpp" << __FUNCTION__;
    this->close();
}

// COPY-ADDR: FIRMWAREEXE 0x00244820
// COPY-SYM: _ZN10DrawWidgetD2Ev
DrawWidget::~DrawWidget() {
    qCritical() << "../source/dialog/drawWidget.cpp" << __FUNCTION__;
    instDrawWidget = NULL;
    delete ui;
}

// COPY-ADDR: FIRMWAREEXE 0x002449f4
// COPY-SYM: _ZN10DrawWidget15on_xInc_clickedEv
void DrawWidget::on_xInc_clicked() {
    m_scaleX += 0.5f;
    m_scaleY += 0.5f;
    qDebug() << "../source/dialog/drawWidget.cpp" << __FUNCTION__ << "x/y scale: " << m_scaleX;
    this->update();
}

// COPY-ADDR: FIRMWAREEXE 0x00244c10
// COPY-SYM: _ZN10DrawWidget15on_xDec_clickedEv
void DrawWidget::on_xDec_clicked() {
    m_scaleX -= 0.5f;
    m_scaleY -= 0.5f;
    if (m_scaleX <= 0.5f) {
        m_scaleX = 0.5f;
    }
    if (m_scaleY <= 0.5f) {
        m_scaleY = 0.5f;
    }
    qDebug() << "../source/dialog/drawWidget.cpp" << __FUNCTION__ << "x/y scale: " << m_scaleX;
    this->update();
}

namespace Json {
enum ValueType {
    nullValue, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](int index);
    bool isArray() const;
    unsigned int size() const;
    float asFloat() const;

private:
    alignas(double) uint8_t data[0x18];
};

class Reader {
public:
    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    struct ErrorInfo {
        uint8_t token[0x0c];
        std::string message;
        const char *extra;
    };
    struct Features {
        bool allowComments;
        bool strictRoot;
        bool allowDroppedNullPlaceholders;
        bool allowNumericKeys;
    };
    std::deque<Value *> nodes;
    std::deque<ErrorInfo> errors;
    std::string document;
    const char *begin;
    const char *end;
    const char *current;
    const char *lastValueEnd;
    Value *lastValue;
    std::string commentsBefore;
    Features features;
    bool collectComments;
};
}

struct Vec2d {
    double x;
    double y;
};

bool Point_In_Polygon_2D(double x, double y, const std::vector<Vec2d> &polygon);

void DrawWidget::mousePressEvent(QMouseEvent *event)
{
    qDebug() << " press x/y : " << event->x() << event->y();
    const float x = (event->x() - 400) / m_scaleX - m_x;
    const float y = -((event->y() - 240) / m_scaleY) - m_y;
    qDebug() << " after x/y : " << x << y;

    std::vector<Vec2d> polygon;
    Json::Value root;
    for (int index = 0; index < m_exclude.size(); ++index) {
        polygon.clear();
        bool parsed;
        {
            Json::Reader reader;
            parsed = reader.parse(m_exclude.at(index).s_1, root);
        }
        if (!parsed) {
            qDebug() << __func__ << "warn:: not Json.";
            continue;
        }
        if (!root.isArray()) {
            qDebug() << " is not array";
            continue;
        }
        const int pointCount = static_cast<int>(root.size());
        for (int point = 0; point < pointCount; ++point) {
            polygon.emplace_back(Vec2d{root[point][0].asFloat(), root[point][1].asFloat()});
        }
        if (polygon.empty() || !Point_In_Polygon_2D(x, y, polygon))
            continue;

        qDebug() << "Point is internal : name-> " << QString().fromStdString(m_exclude.at(index).s_0);
        if (m_exclude.at(index).b_10)
            continue;

        EXCLUDE_OBJECT selected = {};
        selected.b_04 = !m_exclude.at(index).b_04;
        selected.pair_08[0] = m_exclude.at(index).pair_08[0];
        selected.pair_08[1] = m_exclude.at(index).pair_08[1];
        selected.s_0 = m_exclude.at(index).s_0;
        selected.b_10 = m_exclude.at(index).b_10;
        selected.s_1 = m_exclude.at(index).s_1;
        m_exclude.removeAt(index);
        m_exclude.insert(index, selected);
        break;
    }

    bool canApply = false;
    for (int index = 0; index < m_exclude.size(); ++index) {
        const EXCLUDE_OBJECT &entry = m_exclude.at(index);
        if (!entry.b_10 && entry.b_04) {
            canApply = true;
            break;
        }
    }
    ui->set->setEnabled(canApply);
    QGraphicsOpacityEffect *opacity = qobject_cast<QGraphicsOpacityEffect *>(ui->set->graphicsEffect());
    if (opacity)
        opacity->setOpacity(canApply ? 1.0f : 0.4f);
    update();
}

DrawWidget::DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_DrawWidget),
    m_exclude(list)
{
    qCritical() << "../source/dialog/drawWidget.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_scaleX = 2.0f;
    m_scaleY = 1.8f;
    m_x = -50.0f;
    m_y = 0.0f;
    ui->set->setEnabled(false);
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->set);
    effect->setOpacity(0.4f);
    ui->set->setGraphicsEffect(effect);
    qDebug() << "m_exclude_list.length : " << m_exclude.length();
    for (int i = 0; i < m_exclude.length(); ++i) {
        qDebug() << "name: " << QString().fromStdString(m_exclude.at(i).s_0);
        qDebug() << "polygon: " << QString().fromStdString(m_exclude.at(i).s_1);
    }
}

void DrawWidget::paintEvent(QPaintEvent *)
{
    qDebug() << "../source/dialog/drawWidget.cpp" << __func__ << "x/y scale: " << m_scaleX << m_scaleY;

    QPainter painter;
    painter.begin(this);
    painter.setViewport(width() / 2, height() / 2, width(), -height());
    painter.scale(m_scaleX, m_scaleY);
    QPointF p(m_x, m_y);
    painter.translate(p);

    Json::Value root;
    for (int index = 0; index < m_exclude.size(); ++index) {
        qDebug() << "Draw========= " << QString().fromStdString(m_exclude.at(index).s_0)
                 << m_exclude.at(index).b_04;
        const EXCLUDE_OBJECT &object = m_exclude.at(index);
        if (object.b_04) {
            if (object.b_10) {
                QColor color(Qt::white);
                painter.setPen(QPen(color));
                color.setNamedColor(QLatin1String("#ED516D"));
                painter.setBrush(QBrush(color, Qt::SolidPattern));
            } else {
                QColor color(Qt::white);
                painter.setPen(QPen(color));
                color.setNamedColor(QLatin1String("#328DFB"));
                painter.setBrush(QBrush(color, Qt::SolidPattern));
            }
        } else {
            painter.setPen(QPen(QColor(Qt::white)));
            painter.setBrush(QBrush(Qt::white, Qt::SolidPattern));
        }

        bool parsed;
        {
            Json::Reader reader;
            parsed = reader.parse(m_exclude.at(index).s_1, root);
        }
        if (!parsed) {
            qWarning() << __func__ << "warn:: not Json.";
            continue;
        }
        if (root.isArray()) {
            const int count = static_cast<int>(root.size());
            QPoint points[count];
            for (int point = 0; point < count; ++point) {
                const int x = static_cast<int>(root[point][0].asFloat());
                const int y = static_cast<int>(root[point][1].asFloat());
                points[point] = QPoint(x, y);
            }
            painter.drawPolygon(points, count);
        } else {
            qDebug() << " is not array";
        }
    }
    painter.end();
}
