// Draft for 0x0024403c (_Z19Point_In_Polygon_2DddRKSt6vectorI5Vec2dSaIS0_EE)
#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

struct Vec2d {
    double x;
    double y;
};

static inline bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2) {
    bool flag = false;
    const double dx1 = px1 - px0;
    const double dy2 = py2 - py0;
    const double dx2 = px2 - px0;
    const double dy1 = py1 - py0;
    const double d1 = dx1 * dy2 - dx2 * dy1;
    if ((fabs(d1) < 1e-6) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0)) {
        flag = true;
    }
    return flag;
}

static inline bool intersectsRay(double x, double y, double rayEnd, double x1, double y1, double x2, double y2)
{
    const double edgeX = x2 - x1;
    const double edgeY = y2 - y1;
    const double rayY = y - y;
    const double rayX = rayEnd - x;
    const double determinant = edgeX * rayY - edgeY * rayX;
    if (determinant == 0)
        return false;

    const double yOffset = y1 - y;
    const double xOffset = x1 - x;
    const double r = (yOffset * rayX - xOffset * rayY) / determinant;
    if (!(r >= 0 && r <= 1))
        return false;

    const double s = (yOffset * edgeX - edgeY * xOffset) / determinant;
    return s >= 0 && s <= 1;
}

bool Point_In_Polygon_2D(double x, double y, const std::vector<Vec2d> &POL) {
    const size_t vertexCount = POL.size();
    double linePoint2x = std::numeric_limits<double>::max();
    if (vertexCount) {
        auto p = POL.begin();
        do {
            if (linePoint2x > p->x)
                linePoint2x = p->x;
            ++p;
        } while (p != POL.end());
        linePoint2x -= 10.0;
    }
    int count = 0;
    for (size_t i = 0; i < POL.size() - 1; ++i) {
        double cx1 = POL[i].x, cy1 = POL[i].y;
        double cx2 = POL[i + 1].x, cy2 = POL[i + 1].y;
        if (IsPointOnLine(x, y, cx1, cy1, cx2, cy2)) return true;
        if (fabs(cy2 - cy1) < 1e-6) continue;
        if (IsPointOnLine(cx1, cy1, x, y, linePoint2x, y)) {
            if (cy1 > cy2) count++;
        } else if (IsPointOnLine(cx2, cy2, x, y, linePoint2x, y)) {
            if (cy1 < cy2) count++;
        } else if (intersectsRay(x, y, linePoint2x, cx1, cy1, cx2, cy2)) {
            count++;
        }
    }
    return (count & 1) != 0;
}
