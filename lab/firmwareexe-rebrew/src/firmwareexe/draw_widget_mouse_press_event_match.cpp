// Draft for 0x00244e4c (_ZN10DrawWidget15mousePressEventEP11QMouseEvent)
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
static const QString ICON_PATH = ":/res/icon/";
#include <iostream>
namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}
#include <QtGui/QDialog>
#include <QtGui/QGraphicsOpacityEffect>
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    struct Pair { int x, y; Pair() : x(0), y(0) {} } pair_08;
    bool b_10;
    std::string s_1;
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
};

class DrawWidget : public QDialog {
    Ui_DrawWidget *ui;
    float m_scaleX;
    float m_scaleY;
    float m_x;
    float m_y;
    QList<EXCLUDE_OBJECT> m_exclude;

protected:
    void mousePressEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);
};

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

static const double ESP = 1e-6;

static bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2)
{
    double d1 = (px1 - px0) * (py2 - py0) - (px2 - px0) * (py1 - py0);
    return (std::fabs(d1) < ESP) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0);
}

static bool IsIntersect(double px1, double py1, double px2, double py2,
                        double px3, double py3, double px4, double py4)
{
    double d = (px2 - px1) * (py4 - py3) - (py2 - py1) * (px4 - px3);
    if (d != 0) {
        double r = ((py1 - py3) * (px4 - px3) - (px1 - px3) * (py4 - py3)) / d;
        double s = ((py1 - py3) * (px2 - px1) - (px1 - px3) * (py2 - py1)) / d;
        if ((r >= 0) && (r <= 1) && (s >= 0) && (s <= 1)) {
            return true;
        }
    }
    return false;
}

bool Point_In_Polygon_2D(double x, double y, const std::vector<Vec2d> &POL)
{
    bool isInside = false;
    int count = 0;

    double minX = DBL_MAX;
    for (unsigned int i = 0; i < POL.size(); i++) {
        minX = std::min(minX, POL[i].x);
    }

    double px = x;
    double py = y;
    double linePoint1x = x;
    double linePoint1y = y;
    double linePoint2x = minX - 10;
    double linePoint2y = y;

    for (unsigned int i = 0; i < POL.size() - 1; i++) {
        double cx1 = POL[i].x;
        double cy1 = POL[i].y;
        double cx2 = POL[i + 1].x;
        double cy2 = POL[i + 1].y;
        if (IsPointOnLine(px, py, cx1, cy1, cx2, cy2)) {
            return true;
        }
        if (std::fabs(cy2 - cy1) < ESP) {
            continue;
        }
        if (IsPointOnLine(cx1, cy1, linePoint1x, linePoint1y, linePoint2x, linePoint2y)) {
            if (cy1 > cy2)
                count++;
        } else if (IsPointOnLine(cx2, cy2, linePoint1x, linePoint1y, linePoint2x, linePoint2y)) {
            if (cy2 > cy1)
                count++;
        } else if (IsIntersect(cx1, cy1, cx2, cy2, linePoint1x, linePoint1y, linePoint2x, linePoint2y)) {
            count++;
        }
    }
    if (count % 2 == 1) {
        isInside = true;
    }
    return isInside;
}

// ADDRESS: FIRMWAREEXE 0x00244e4c
// SYMBOL: _ZN10DrawWidget15mousePressEventEP11QMouseEvent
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
        if (!Json::Reader().parse(m_exclude.at(index).s_1, root)) {
            qWarning() << __func__ << "warn:: not Json.";
            continue;
        }
        if (root.isArray()) {
            const int pointCount = static_cast<int>(root.size());
            for (int point = 0; point < pointCount; ++point) {
                double px = root[point][0].asFloat();
                double py = root[point][1].asFloat();
                polygon.push_back(Vec2d{px, py});
            }
            if (!Point_In_Polygon_2D(x, y, polygon))
                continue;
    
            qDebug() << "Point is internal : name-> " << QString().fromStdString(m_exclude.at(index).s_0);
            if (m_exclude.at(index).b_10)
                continue;
    
            bool b04 = m_exclude.at(index).b_04;
            EXCLUDE_OBJECT selected;
            selected.b_04 = !b04;
            selected.pair_08 = m_exclude.at(index).pair_08;
            selected.s_0 = m_exclude.at(index).s_0;
            selected.b_10 = m_exclude.at(index).b_10;
            selected.s_1 = m_exclude.at(index).s_1;
            m_exclude.removeAt(index);
            m_exclude.insert(index, selected);
            break;
        } else {
            qDebug() << " is not array";
        }
    }

    bool canApply = false;
    for (int index = 0; index < m_exclude.size(); ++index) {
        const EXCLUDE_OBJECT &entry = m_exclude.at(index);
        if (!m_exclude.at(index).b_10 && m_exclude.at(index).b_04) {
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

static __attribute__((used)) void _detach_ctx(QList<EXCLUDE_OBJECT> &list) { list.detach(); }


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

        if (!Json::Reader().parse(m_exclude.at(index).s_1, root)) {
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
