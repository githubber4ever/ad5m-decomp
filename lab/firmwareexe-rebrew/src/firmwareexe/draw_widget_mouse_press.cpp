// Draft for 0x00244e4c (_ZN10DrawWidget15mousePressEventEP11QMouseEvent)
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtGui/QDialog>
#include <QtGui/QGraphicsOpacityEffect>
#include <QtGui/QMouseEvent>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    uint32_t pair_08[2];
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
        if (root.isArray()) {
            const int pointCount = static_cast<int>(root.size());
            for (int point = 0; point < pointCount; ++point) {
                polygon.emplace_back(Vec2d{root[point][0].asFloat(), root[point][1].asFloat()});
            }
            if (Point_In_Polygon_2D(x, y, polygon)) {
                qDebug() << "Point is internal : name-> " << QString().fromStdString(m_exclude.at(index).s_0);
                if (!m_exclude.at(index).b_10) {
                    EXCLUDE_OBJECT selected;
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
            }
        } else {
            qDebug() << " is not array";
        }
    }

    bool canApply = false;
    for (int index = 0; index < m_exclude.size(); ++index) {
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
