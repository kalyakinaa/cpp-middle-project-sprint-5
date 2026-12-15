#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>
#include <stdexcept>
#include <variant>

namespace geometry::intersections {

class IntersectionVisitor {
public:
    static constexpr double EPS = 1e-10;

    [[nodiscard]] std::optional<Point2D> operator()(const Line &l1, const Line &l2) const noexcept {
        Point2D p = l1.start, r = l1.end - l1.start;
        Point2D q = l2.start, s = l2.end - l2.start;
        double rxs = r.Cross(s);
        Point2D qp = q - p;
        if (std::abs(rxs) < EPS)
            return std::nullopt;
        double t = qp.Cross(s) / rxs;
        double u = qp.Cross(r) / rxs;
        if (t >= 0 && t <= 1 && u >= 0 && u <= 1)
            return p + r * t;
        return std::nullopt;
    }

    [[nodiscard]] std::optional<Point2D> operator()(const Line &line, const Circle &circle) const noexcept {
        Point2D d = line.end - line.start;
        Point2D f = line.start - circle.center_p;
        double a = d.Dot(d);
        if (a < EPS)
            return std::nullopt;
        double b = 2 * f.Dot(d);
        double c = f.Dot(f) - circle.radius * circle.radius;
        double disc = b * b - 4 * a * c;
        if (disc < 0)
            return std::nullopt;
        disc = std::sqrt(disc);
        double t1 = (-b - disc) / (2 * a);
        double t2 = (-b + disc) / (2 * a);
        if (t1 >= 0 && t1 <= 1)
            return line.start + d * t1;
        if (t2 >= 0 && t2 <= 1)
            return line.start + d * t2;
        return std::nullopt;
    }

    [[nodiscard]] std::optional<Point2D> operator()(const Circle &circle, const Line &line) const noexcept {
        return (*this)(line, circle);
    }

    [[nodiscard]] std::optional<Point2D> operator()(const Circle &c1, const Circle &c2) const noexcept {
        double dist = c1.center_p.DistanceTo(c2.center_p);
        if (dist > c1.radius + c2.radius || dist < std::abs(c1.radius - c2.radius) || dist < EPS)
            return std::nullopt;
        double a = (c1.radius * c1.radius - c2.radius * c2.radius + dist * dist) / (2 * dist);
        double h = std::sqrt(std::max(0.0, c1.radius * c1.radius - a * a));
        Point2D dir = (c2.center_p - c1.center_p) / dist;
        Point2D p2 = c1.center_p + dir * a;
        return p2 + Point2D{-dir.y * h, dir.x * h};
    }

    template <typename T, typename U>
    [[nodiscard]] std::optional<Point2D> operator()(const T &, const U &) const {
        throw std::logic_error("Intersection not supported for these shape types.");
    }
};

[[nodiscard]] inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections
