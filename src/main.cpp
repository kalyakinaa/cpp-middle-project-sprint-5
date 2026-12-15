#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <format>
#include <print>
#include <ranges>

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const geometry::Shape &shape, std::span<const geometry::Shape> others) {
    std::println("\n=== Intersections ===");

    auto shape_it =
        std::find_if(others.begin(), others.end(), [&shape](const geometry::Shape &s) { return &s == &shape; });
    auto shape_index = (shape_it != others.end()) ? std::distance(others.begin(), shape_it) : SIZE_MAX;

    auto supported =
        others | views::enumerate | views::filter([shape_index](const auto &pair) {
            const auto &[index, s] = pair;
            return index != static_cast<size_t>(shape_index) &&
                   (std::holds_alternative<geometry::Line>(s) || std::holds_alternative<geometry::Circle>(s));
        });

    for (const auto &[index, other] : supported) {
        std::string message = geometry::intersections::GetIntersectPoint(shape, other)
                                  .transform([&](const geometry::Point2D &p) {
                                      return std::format("Пересечение найдено в точке {} между фигурами #{} и #{}", p,
                                                         shape_index, index);
                                  })
                                  .value_or(std::format("Фигуры #{} и #{} не пересекаются", shape_index, index));
        std::println("{}", message);
    }
}

void PrintDistancesFromPointToShapes(geometry::Point2D p, std::span<const geometry::Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    for (const auto &[index, shape] : views::enumerate(shapes | views::take(5))) {
        double dist = geometry::queries::DistanceToPoint(shape, p);
        std::println("Расстояние от точки {} до фигуры #{} равно {:.2f}", p, index, dist);
    }
}

void PerformShapeAnalysis(std::span<const geometry::Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    auto collisions = geometry::utils::FindAllCollisions(shapes);
    std::println("Коллизий: {}", collisions.size());

    if (auto highest = geometry::utils::FindHighestShape(shapes)) {
        std::println("Самая высокая фигура: #{} (высота {:.2f})", *highest,
                     geometry::queries::GetHeight(shapes[*highest]));
    }

    auto indices = views::iota(0u, shapes.size());
    for (auto [i, j] : views::cartesian_product(indices, indices)) {
        if (i >= j)
            continue;
        if (auto dist = geometry::queries::DistanceBetweenShapes(shapes[i], shapes[j])) {
            std::println("Расстояние между фигурами #{} и #{}: {:.2f}", i, j, *dist);
            break;
        }
    }
}

void PerformExtraShapeAnalysis(std::span<const geometry::Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    auto high = shapes |
                views::filter([](const geometry::Shape &s) { return geometry::queries::GetHeight(s) > 50.0; }) |
                views::take(3);
    for (const auto &[index, shape] : views::enumerate(high)) {
        std::println("Высокая фигура #{}: высота {:.2f}", index, geometry::queries::GetHeight(shape));
    }

    if (!shapes.empty()) {
        auto min_it =
            rng::min_element(shapes, {}, [](const geometry::Shape &s) { return geometry::queries::GetHeight(s); });
        auto max_it =
            rng::max_element(shapes, {}, [](const geometry::Shape &s) { return geometry::queries::GetHeight(s); });
        std::println("Мин. высота: {:.2f}, Макс. высота: {:.2f}", geometry::queries::GetHeight(*min_it),
                     geometry::queries::GetHeight(*max_it));
    }
}

int main() {
    std::vector<geometry::Shape> shapes =
        geometry::utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 "
                                     "0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());

    for (const auto &[i, shape] : views::enumerate(shapes)) {
        std::println("Shape #{}: height = {:.2f}", i, geometry::queries::GetHeight(shape));
    }

    PrintAllIntersections(shapes[0], shapes);

    PrintDistancesFromPointToShapes(geometry::Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    geometry::visualization::Draw(shapes);

    std::vector<geometry::Point2D> points;
    for (const auto &shape : shapes) {
        std::visit(
            [&points](auto &&s) {
                auto v = s.Vertices();
                points.insert(points.end(), v.begin(), v.end());
            },
            shape);
    }

    auto hull_result = geometry::convex_hull::GrahamScan(points);
    if (hull_result) {
        shapes.emplace_back(geometry::Polygon{*hull_result});
        geometry::visualization::Draw(shapes);
    } else {
        std::println("Ошибка выпуклой оболочки: {}", hull_result.error());
    }

    std::vector<geometry::Point2D> tri_points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};
    auto tri_result = geometry::triangulation::DelaunayTriangulation(tri_points);
    if (tri_result) {
        geometry::visualization::Draw(*tri_result);
    } else {
        std::println("Ошибка триангуляции: {}", tri_result.error());
    }

    return 0;
}
