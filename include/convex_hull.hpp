#pragma once
#include "geometry.hpp"
#include <expected>
#include <span>
#include <vector>

namespace geometry::convex_hull {

[[nodiscard]] constexpr double CrossProduct(Point2D p1, Point2D middle, Point2D p2) noexcept;

class StackForGrahamScan {
public:
    void Push(const Point2D &p) { s.push_back(p); }
    void Pop() noexcept { s.pop_back(); }

    [[nodiscard]] size_t Size() const noexcept { return s.size(); }
    [[nodiscard]] Point2D Top() const noexcept { return s.back(); }
    [[nodiscard]] Point2D NextToTop() const noexcept { return *std::prev(s.end(), 2); }

    [[nodiscard]] std::vector<Point2D> &&Extract() & noexcept { return std::move(s); }

private:
    std::vector<Point2D> s;
};

[[nodiscard]] std::expected<std::vector<Point2D>, std::string> GrahamScan(std::span<Point2D> points) noexcept;

}  // namespace geometry::convex_hull
