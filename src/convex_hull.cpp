#include "convex_hull.hpp"
#include <algorithm>
#include <cmath>
#include <expected>
#include <vector>

namespace geometry::convex_hull {

[[nodiscard]] constexpr double CrossProduct(Point2D p1, Point2D middle, Point2D p2) noexcept {
    auto new_p1 = p1 - middle;
    auto new_p2 = p2 - middle;
    return new_p1.Cross(new_p2);
}

[[nodiscard]] std::expected<std::vector<Point2D>, std::string> GrahamScan(std::span<Point2D> points) noexcept {
    if (points.size() < 3) {
        return std::unexpected("At least three points are required for convex hull.");
    }

    try {
        std::vector<Point2D> pts(points.begin(), points.end());

        std::sort(pts.begin(), pts.end());
        pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
        if (pts.size() < 3) {
            return std::unexpected("Not enough unique points for convex hull.");
        }

        auto it = std::min_element(pts.begin(), pts.end());
        std::iter_swap(it, pts.begin());
        auto &smallest = pts[0];

        std::sort(pts.begin() + 1, pts.end(), [&smallest](const Point2D &p1, const Point2D &p2) {
            static const auto precision = 1e-10;

            double cross = CrossProduct(p1, smallest, p2);
            if (std::abs(cross) < precision) {
                return smallest.DistanceTo(p1) < smallest.DistanceTo(p2);
            }
            return cross > 0;
        });

        StackForGrahamScan hull;
        for (const auto &new_p : pts) {
            while (hull.Size() > 1 && CrossProduct(hull.NextToTop(), hull.Top(), new_p) > 0.0) {
                hull.Pop();
            }
            hull.Push(new_p);
        }

        return hull.Extract();
    } catch (...) {
        return std::unexpected("Unexpected error during Graham scan.");
    }
}

}  // namespace geometry::convex_hull
