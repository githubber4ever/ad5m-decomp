#include <QtCore/QDebug>
#include <QtCore/QString>

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

static const char *__attribute__((used)) s_get_13th_rodata_anchor() { return __func__; }

class Print {
public:
    std::string trim(const std::string &text);
    std::string removeCommentPrefix(const std::string &line);
    double get13thPointFromFile(const std::string &path);
};

// Draft for 0x0013ce6c (_ZN5Print20get13thPointFromFileERKSs)
double Print::get13thPointFromFile(const std::string &path)
{
    std::vector<std::string> lines;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        qDebug() << __func__ << "not open file: " << QString::fromStdString(path);
        return std::numeric_limits<double>::quiet_NaN();
    }

    std::string line;
    while (std::getline(file, line))
        lines.push_back(line);
    file.close();

    std::vector<double> points;
    bool inMesh = false;
    bool inPoints = false;
    for (const std::string &raw : lines) {
        const std::string trimmed = trim(raw);
        qDebug() << __func__ << "trimmedLine:" << QString::fromStdString(trimmed);
        if (trimmed.empty())
            continue;

        std::string text = removeCommentPrefix(trimmed);
        qDebug() << __func__ << "trimmedLine:" << QString::fromStdString(text);
        if (text == "[bed_mesh MESH_DATA]") {
            qDebug() << __func__ << "find bed_mesh ok:";
            inMesh = true;
            continue;
        }
        if (!inMesh)
            continue;
        if (!text.empty() && text.front() == '[' && text.back() == ']') {
            qDebug() << __func__ << "exit bed_mesh:";
            break;
        }
        if (text.substr(0, 6) == "points") {
            std::cout << "找到 points 字段" << std::endl;
            qDebug() << __func__ << "find points:";
            const std::string::size_type colon = text.find(':');
            if (colon != std::string::npos) {
                std::string values = trim(text.substr(colon + 1));
                for (char &ch : values) {
                    if (ch == ',')
                        ch = ' ';
                }
                std::istringstream stream(values);
                double value;
                while (stream >> value) {
                    points.push_back(value);
                    qDebug() << __func__ << "val:" << value;
                }
            }
            inPoints = true;
        } else if (inPoints) {
            std::string values = removeCommentPrefix(trimmed);
            for (char &ch : values) {
                if (ch == ',')
                    ch = ' ';
            }
            std::istringstream stream(values);
            double value;
            while (stream >> value)
                points.push_back(value);
            if (text.substr(0, 7) == "x_count" || text.substr(0, 7) == "y_count") {
                qDebug() << __func__ << "points end";
                inPoints = false;
            }
        }
    }
    qDebug() << __func__ << "getLevel13thPoint points nums:" << points.size();
    return points.size() >= 13 ? points[12] : std::numeric_limits<double>::quiet_NaN();
}
