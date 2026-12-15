#pragma once
#include "geometry.hpp"
#include <algorithm>
#include <limits>
#include <optional>
#include <variant>

namespace geometry::queries {

template <class... Ts>
struct Multilambda : Ts... {
    using Ts::operator()...;
};

struct DistanceVisitor {
    Point2D point;

    explicit DistanceVisitor(const Point2D &p) noexcept : point(p) {}

    [[nodiscard]] double operator()(const Line &line) const noexcept {
        Point2D line_vec = line.end - line.start;
        Point2D point_vec = point - line.start;

        double line_length_sq = line_vec.Dot(line_vec);
        if (line_length_sq == 0) {
            return point.DistanceTo(line.start);
        }

        double t = std::clamp(point_vec.Dot(line_vec) / line_length_sq, 0.0, 1.0);
        Point2D projection = line.start + line_vec * t;

        return point.DistanceTo(projection);
    }

    [[nodiscard]] double operator()(const Triangle &triangle) const noexcept {
        auto vertices = triangle.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const Rectangle &rect) const noexcept {
        auto vertices = rect.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const RegularPolygon &polygon) const noexcept {
        auto vertices = polygon.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const Circle &circle) const noexcept {
        double center_distance = point.DistanceTo(circle.center_p);
        return std::max(0.0, center_distance - circle.radius);
    }

    [[nodiscard]] double operator()(const Polygon &polygon) const noexcept {
        double min_distance = std::numeric_limits<double>::max();
        for (const auto &p : polygon.Vertices()) {
            min_distance = std::min(min_distance, point.DistanceTo(p));
        }
        return min_distance;
    }
};

struct PointToShapeDistanceVisitor {
    Point2D point;

    explicit PointToShapeDistanceVisitor(const Point2D &p) noexcept : point(p) {}

    [[nodiscard]] double operator()(const Line &line) const noexcept {
        Point2D line_vec = line.end - line.start;
        Point2D point_vec = point - line.start;

        double line_length_sq = line_vec.Dot(line_vec);
        if (line_length_sq == 0) {
            return point.DistanceTo(line.start);
        }

        double t = std::clamp(point_vec.Dot(line_vec) / line_length_sq, 0.0, 1.0);
        Point2D projection = line.start + line_vec * t;

        return point.DistanceTo(projection);
    }

    [[nodiscard]] double operator()(const Triangle &triangle) const noexcept {
        auto vertices = triangle.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const Rectangle &rect) const noexcept {
        auto vertices = rect.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const RegularPolygon &polygon) const noexcept {
        auto vertices = polygon.Vertices();
        double min_distance = std::numeric_limits<double>::max();

        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }

        return min_distance;
    }

    [[nodiscard]] double operator()(const Circle &circle) const noexcept {
        double center_distance = point.DistanceTo(circle.center_p);
        return std::max(0.0, center_distance - circle.radius);
    }

    [[nodiscard]] double operator()(const Polygon &polygon) const noexcept {
        auto vertices = polygon.Vertices();
        if (vertices.empty())
            return std::numeric_limits<double>::max();

        double min_distance = std::numeric_limits<double>::max();
        for (size_t i = 0; i < vertices.size(); ++i) {
            Line edge{vertices[i], vertices[(i + 1) % vertices.size()]};
            min_distance = std::min(min_distance, (*this)(edge));
        }
        return min_distance;
    }
};

struct PointInShapeVisitor {
    Point2D point;

    explicit PointInShapeVisitor(const Point2D &p) noexcept : point(p) {}

    [[nodiscard]] bool operator()(const Line &line) const noexcept {
        Point2D line_vec = line.end - line.start;
        Point2D point_vec = point - line.start;

        double cross = point_vec.Cross(line_vec);
        if (std::abs(cross) > 1e-10) {
            return false;
        }

        double dot = point_vec.Dot(line_vec);
        double line_length_sq = line_vec.Dot(line_vec);

        return dot >= 0 && dot <= line_length_sq;
    }

    [[nodiscard]] bool operator()(const Triangle &triangle) const noexcept {
        Point2D a = triangle.a;
        Point2D b = triangle.b;
        Point2D c = triangle.c;

        double sign1 = (point - a).Cross(b - a);
        double sign2 = (point - b).Cross(c - b);
        double sign3 = (point - c).Cross(a - c);

        bool has_neg = (sign1 < 0) || (sign2 < 0) || (sign3 < 0);
        bool has_pos = (sign1 > 0) || (sign2 > 0) || (sign3 > 0);

        return !(has_neg && has_pos);
    }

    [[nodiscard]] bool operator()(const Rectangle &rect) const noexcept {
        return point.x >= rect.bottom_left.x && point.x <= rect.bottom_left.x + rect.width &&
               point.y >= rect.bottom_left.y && point.y <= rect.bottom_left.y + rect.height;
    }

    [[nodiscard]] bool operator()(const RegularPolygon &polygon) const noexcept {
        std::vector<Point2D> vertices = polygon.Vertices();
        return point_in_polygon_ray_casting(point, vertices);
    }

    [[nodiscard]] bool operator()(const Circle &circle) const noexcept {
        return point.DistanceTo(circle.center_p) <= circle.radius;
    }

private:
    [[nodiscard]] bool point_in_polygon_ray_casting(const Point2D &p,
                                                    const std::vector<Point2D> &vertices) const noexcept {
        int intersections = 0;
        size_t n = vertices.size();

        for (size_t i = 0; i < n; ++i) {
            Point2D v1 = vertices[i];
            Point2D v2 = vertices[(i + 1) % n];

            if (((v1.y > p.y) != (v2.y > p.y)) && (p.x < (v2.x - v1.x) * (p.y - v1.y) / (v2.y - v1.y) + v1.x)) {
                intersections++;
            }
        }

        return (intersections % 2) == 1;
    }
};

struct ShapeToShapeDistanceVisitor {
    [[nodiscard]] std::optional<double> operator()(const Circle &c1, const Circle &c2) const noexcept {
        double centerDistance = c1.center_p.DistanceTo(c2.center_p);
        return std::max(0.0, centerDistance - c1.radius - c2.radius);
    }

    [[nodiscard]] std::optional<double> operator()(const Line &l1, const Line &l2) const noexcept {
        std::vector<double> distances = {queries::DistanceVisitor{l1.start}(l2), queries::DistanceVisitor{l1.end}(l2),
                                         queries::DistanceVisitor{l2.start}(l1), queries::DistanceVisitor{l2.end}(l1)};
        return *std::ranges::min_element(distances);
    }

    template <typename T, typename U>
    [[nodiscard]] std::optional<double> operator()(const T &, const U &) const noexcept {
        return std::nullopt;
    }
};

[[nodiscard]] inline double DistanceToPoint(const Shape &shape, const Point2D &point) noexcept {
    return std::visit(PointToShapeDistanceVisitor{point}, shape);
}

[[nodiscard]] inline BoundingBox GetBoundBox(const Shape &shape) noexcept {
    return std::visit([](auto &&s) noexcept { return s.BoundBox(); }, shape);
}

[[nodiscard]] inline double GetHeight(const Shape &shape) noexcept {
    return std::visit([](auto &&s) noexcept { return s.Height(); }, shape);
}

[[nodiscard]] inline bool BoundingBoxesOverlap(const Shape &shape1, const Shape &shape2) noexcept {
    return GetBoundBox(shape1).Overlaps(GetBoundBox(shape2));
}

[[nodiscard]] inline std::optional<double> DistanceBetweenShapes(const Shape &shape1, const Shape &shape2) noexcept {
    return std::visit(ShapeToShapeDistanceVisitor{}, shape1, shape2);
}

}  // namespace geometry::queries
