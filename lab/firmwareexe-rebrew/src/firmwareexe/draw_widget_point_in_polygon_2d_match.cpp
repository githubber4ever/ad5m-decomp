#include <algorithm>
#include <cfloat>
#include <cmath>
#include <vector>

struct Vec2d {
    double x;
    double y;
};

static const double ESP = 1e-6;

bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2)
{
    bool flag = false;
    double d1 = (px1 - px0) * (py2 - py0) - (px2 - px0) * (py1 - py0);
    if ((std::abs(d1) < 1e-6) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0)) {
        flag = true;
    }
    return flag;
}

bool IsIntersect(double px1, double py1, double px2, double py2,
                 double px3, double py3, double px4, double py4)
{
    bool flag = false;
    double d = (px2 - px1) * (py4 - py3) - (py2 - py1) * (px4 - px3);
    if (d != 0) {
        double r = ((py1 - py3) * (px4 - px3) - (px1 - px3) * (py4 - py3)) / d;
        double s = ((py1 - py3) * (px2 - px1) - (px1 - px3) * (py2 - py1)) / d;
        if ((r >= 0) && (r <= 1) && (s >= 0) && (s <= 1)) {
            flag = true;
        }
    }
    return flag;
}

// ADDRESS: FIRMWAREEXE 0x0024403c
// SYMBOL: _Z19Point_In_Polygon_2DddRKSt6vectorI5Vec2dSaIS0_EE
// DEMANGLED: Point_In_Polygon_2D(double, double, std::vector<Vec2d, std::allocator<Vec2d> > const&)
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
