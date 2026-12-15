#include "visualization.hpp"
#include "geometry.hpp"

#include <matplot/matplot.h>

namespace geometry::visualization {

template <class... Ts>
struct Multilambda : Ts... {
    using Ts::operator()...;
};
auto DrawConfig() {
    using namespace geometry;
    using namespace matplot;

    // Disable gnuplot warnings
    auto f = figure(false);
    f->backend()->run_command("unset warnings");
    f->ioff();
    f->size(900, 900);

    hold(on);     // Multiple plots mode
    axis(equal);  // Squre view
    grid(on);     // Enable grid by default
    return f;
}

void Draw(std::span<geometry::Shape> shapes) {
    using namespace geometry;
    using namespace matplot;
    const auto &fh = DrawConfig();
    for (const auto &[index, shape] : std::ranges::views::enumerate(shapes)) {
        std::visit(
            [&](auto &&s) {
                const auto lines = s.Lines();
                auto plt = plot(lines.x, lines.y);
                plt->line_width(2);
                using T = std::decay_t<decltype(s)>;
                if constexpr (std::is_same_v<T, Line>)
                    plt->color("yellow");
                else if constexpr (std::is_same_v<T, Triangle>)
                    plt->color("blue");
                else if constexpr (std::is_same_v<T, Rectangle>)
                    plt->color("green");
                else if constexpr (std::is_same_v<T, RegularPolygon>)
                    plt->color("magenta");
                else if constexpr (std::is_same_v<T, Circle>)
                    plt->color("red");
                else if constexpr (std::is_same_v<T, Polygon>)
                    plt->color("cyan");
            },
            shape);

        const auto center = std::visit([](auto &&s) { return s.Center(); }, shape);
        auto t = text(center.x, center.y, std::to_string(index));
        t->font_size(14);
        t->color("black");
    }
    // fh->show();

    fh->save("shapes_plot.png");
}

void Draw(std::span<const geometry::triangulation::DelaunayTriangle> triangles) {
    using namespace geometry;
    using namespace matplot;

    const auto &fh = DrawConfig();

    for (const auto &[index, d_triangle] : std::ranges::views::enumerate(triangles)) {
        const geometry::Triangle tri{d_triangle.a, d_triangle.b, d_triangle.c};
        const auto lines = tri.Lines();
        plot(lines.x, lines.y)->line_width(2).color("cyan");

        // Add triangle number
        const auto center = tri.Center();
        auto t = text(center.x, center.y, std::to_string(index));
        t->font_size(14);
        t->color("black");
    }

    // Display plot
    // fh->show();

    fh->save("triangles_plot.png");
}

}  // namespace geometry::visualization
