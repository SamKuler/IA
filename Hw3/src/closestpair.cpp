#include "closestpair.h"
#include <cmath>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace algo
{
    std::pair<Point, Point> closetPairBruteForce(const std::vector<Point> &points)
    {
        if (points.size() < 2)
        {
            throw std::invalid_argument("The number of points must be greater than or equal to 2");
            return {};
        }
        std::pair<Point, Point> result;
        double minDistance = std::numeric_limits<double>::max();
        for (size_t i = 0; i < points.size(); i++)
        {
            for (size_t j = i + 1; j < points.size(); j++)
            {
                double d = distance(points[i], points[j]);
                if (d < minDistance)
                {
                    minDistance = d;
                    result = {points[i], points[j]};
                }
            }
        }
        return result;
    }

    // Actual Interval is [begin, end)
    static std::pair<Point, Point> closetPairDivideAndConquer(const std::vector<Point> &points, size_t begin, size_t end)
    {
        if (end - begin <= 3)
        {
            return closetPairBruteForce(std::vector<Point>(points.begin() + begin, points.begin() + end));
        }
        size_t mid = (begin + end) / 2;
        auto left = closetPairDivideAndConquer(points, begin, mid);
        auto right = closetPairDivideAndConquer(points, mid, end);
        double d = std::min(distance(left.first, left.second), distance(right.first, right.second));
        std::pair<Point, Point> result = d == distance(left.first, left.second) ? left : right;
        std::vector<Point> cross;
        for (size_t i = begin; i < end; i++)
        {
            if (std::abs(points[i].x - points[mid].x) < d)
            {
                cross.push_back(points[i]);
            }
        }
        std::sort(cross.begin(), cross.end(), [](const Point &a, const Point &b)
                  { return a.y < b.y; });
        for (size_t i = 0; i < cross.size(); i++)
        {
            for (size_t j = i + 1; j < cross.size() && cross[j].y - cross[i].y < d; j++) // Optimization due to the fact that the points are sorted by y
            {
                double d2 = distance(cross[i], cross[j]);
                if (d2 < d)
                {
                    d = d2;
                    result = {cross[i], cross[j]};
                }
            }
        }
        return result;
    }

    std::pair<Point, Point> closetPairDivideAndConquer(const std::vector<Point> &points)
    {
        if (points.size() < 2)
        {
            throw std::invalid_argument("The number of points must be greater than or equal to 2");
            return {};
        }
        std::vector<Point> sortedPoints = points;
        std::sort(sortedPoints.begin(), sortedPoints.end(), [](const Point &a, const Point &b)
                  { return a.x < b.x; });
        return closetPairDivideAndConquer(sortedPoints, 0, sortedPoints.size());
    }
} // namespace algo
