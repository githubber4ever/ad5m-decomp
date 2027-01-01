#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtGui/QDialog>
#include <QtGui/QPainter>

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    uint32_t pair_08[2];
    bool b_10;
    uint8_t reserved_11[3];
    std::string s_1;
};

class Ui_DrawWidget;

class DrawWidget : public QDialog {
    Ui_DrawWidget *ui;
    float m_scaleX;
    float m_scaleY;
    float m_x;
    float m_y;
    QList<EXCLUDE_OBJECT> m_exclude;

protected:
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

void DrawWidget::paintEvent(QPaintEvent *)
{
    qDebug() << "../source/dialog/drawWidget.cpp" << __func__ << "x/y scale: " << m_scaleX << m_scaleY;

    QPainter painter;
    painter.begin(this);
    const int viewWidth = width();
    const int viewHeight = height();
    painter.setViewport(QRect(viewWidth / 2, viewHeight / 2, viewWidth, -viewHeight));
    painter.scale(m_scaleX, m_scaleY);
    painter.translate(QPointF(m_x, m_y));

    Json::Value root;
    for (int index = 0; index < m_exclude.size(); ++index) {
        qDebug() << "Draw========= " << QString().fromStdString(m_exclude.at(index).s_0)
                 << m_exclude.at(index).b_04;
        const EXCLUDE_OBJECT &object = m_exclude.at(index);
        if (object.b_04) {
            if (object.b_10) {
                QColor color(Qt::white);
                painter.setPen(QPen(color));
                color.setNamedColor(QString::fromLatin1("#ED516D"));
                painter.setBrush(QBrush(color, Qt::SolidPattern));
            } else {
                QColor color(Qt::white);
                painter.setPen(QPen(color));
                color.setNamedColor(QString::fromLatin1("#328DFB"));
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
        if (!root.isArray()) {
            qDebug() << " is not array";
            continue;
        }
        const int count = static_cast<int>(root.size());
        std::vector<QPoint> points(count);
        for (int point = 0; point < count; ++point) {
            const int x = static_cast<int>(root[point][0].asFloat());
            const int y = static_cast<int>(root[point][1].asFloat());
            points[point] = QPoint(x, y);
        }
        painter.drawPolygon(points.data(), count);
    }
    painter.end();
}
