#pragma once

#include <vector>
#include <utility>
#include <cmath>

namespace algo
{
    struct Point
    {
        double x, y;
        bool operator==(const Point &p) const
        {
            return x == p.x && y == p.y;
        }
    };
    inline double distance(const Point &a, const Point &b)
    {
        return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
    }
    extern std::pair<Point, Point> closetPairBruteForce(const std::vector<Point> &points);
    extern std::pair<Point, Point> closetPairDivideAndConquer(const std::vector<Point> &points);

} // namespace algo