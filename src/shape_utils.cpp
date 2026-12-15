#include "shape_utils.hpp"
#include "queries.hpp"
#include <algorithm>
#include <charconv>
#include <functional>
#include <ranges>

namespace geometry::utils {

[[nodiscard]] std::vector<std::string_view> SplitIntoWords(std::string_view s) {
    std::vector<std::string_view> words;
    size_t start = 0;
    size_t end = 0;

    while (start < s.size()) {
        while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
            ++start;
        if (start >= s.size())
            break;
        end = start;
        while (end < s.size() && !std::isspace(static_cast<unsigned char>(s[end])))
            ++end;
        words.push_back(s.substr(start, end - start));
        start = end;
    }
    return words;
}

[[nodiscard]] std::optional<double> ParseDouble(std::string_view s) noexcept {
    double value = 0.0;
    auto result = std::from_chars(s.data(), s.data() + s.size(), value);
    if (result.ec == std::errc{} && result.ptr == s.data() + s.size()) {
        return value;
    }
    return std::nullopt;
}

[[nodiscard]] std::optional<std::vector<double>> ParseDoubles(std::string_view s) {
    if (s.empty())
        return std::nullopt;
    auto tokens = SplitIntoWords(s);
    if (tokens.empty())
        return std::nullopt;

    std::vector<double> result;
    result.reserve(tokens.size());

    for (auto token : tokens) {
        auto num = ParseDouble(token);
        if (!num.has_value()) {
            return std::nullopt;
        }
        result.push_back(*num);
    }
    return result;
}

[[nodiscard]] std::optional<std::vector<double>> RequireSize(const std::vector<double> &v, size_t expected) {
    return (v.size() == expected) ? std::make_optional(v) : std::nullopt;
}

[[nodiscard]] std::optional<double> RequirePositive(double x) noexcept {
    return (x > 0) ? std::make_optional(x) : std::nullopt;
}

[[nodiscard]] std::optional<int> RequireIntegerAtLeast(double d, int min_value) noexcept {
    int i = static_cast<int>(d);
    if (static_cast<double>(i) == d && i >= min_value) {
        return i;
    }
    return std::nullopt;
}

[[nodiscard]] std::optional<Shape> MakeCircle(const std::vector<double> &v) {
    return RequireSize(v, 3).and_then([](auto &&vec) -> std::optional<Shape> {
        if (vec[2] <= 0)
            return std::nullopt;
        return std::optional<Shape>{Shape{Circle{{vec[0], vec[1]}, vec[2]}}};
    });
}

[[nodiscard]] std::optional<Shape> MakeLine(const std::vector<double> &v) {
    return RequireSize(v, 4).transform(
        [](auto &&vec) -> Shape { return Shape{Line{{vec[0], vec[1]}, {vec[2], vec[3]}}}; });
}

[[nodiscard]] std::optional<Shape> MakeTriangle(const std::vector<double> &v) {
    return RequireSize(v, 6).transform(
        [](auto &&vec) -> Shape { return Shape{Triangle{{vec[0], vec[1]}, {vec[2], vec[3]}, {vec[4], vec[5]}}}; });
}

[[nodiscard]] std::optional<Shape> MakeRectangle(const std::vector<double> &v) {
    return RequireSize(v, 4).and_then([](auto &&vec) -> std::optional<Shape> {
        if (vec[2] <= 0 || vec[3] <= 0)
            return std::nullopt;
        return std::optional<Shape>{Shape{Rectangle{{vec[0], vec[1]}, vec[2], vec[3]}}};
    });
}

[[nodiscard]] std::optional<Shape> MakePolygon(const std::vector<double> &v) {
    return RequireSize(v, 4).and_then([](auto &&vec) -> std::optional<Shape> {
        if (vec[2] <= 0)
            return std::nullopt;
        int sides = static_cast<int>(vec[3]);
        if (sides != vec[3] || sides < 3)
            return std::nullopt;
        return std::optional<Shape>{Shape{RegularPolygon{{vec[0], vec[1]}, vec[2], sides}}};
    });
}

[[nodiscard]] std::optional<Shape> ParseSingleShape(std::string_view token) {
    auto parts = SplitIntoWords(token);
    if (parts.empty())
        return std::nullopt;

    std::string_view type = parts[0];
    std::string param_str;
    for (auto i : std::views::iota(1u, parts.size())) {
        if (!param_str.empty())
            param_str += ' ';
        param_str += std::string(parts[i]);
    }

    auto get_maker =
        [](std::string_view t) -> std::optional<std::function<std::optional<Shape>(const std::vector<double> &)>> {
        if (t == "circle")
            return MakeCircle;
        if (t == "line")
            return MakeLine;
        if (t == "triangle")
            return MakeTriangle;
        if (t == "rectangle")
            return MakeRectangle;
        if (t == "polygon")
            return MakePolygon;
        return std::nullopt;
    };

    return get_maker(type).and_then([&](auto maker) { return ParseDoubles(param_str).and_then(maker); });
}

[[nodiscard]] std::vector<Shape> ParseShapes(std::string_view input) {
    std::vector<Shape> result;

    size_t start = 0;
    size_t end = 0;
    while (start < input.size()) {
        end = input.find(';', start);
        if (end == std::string_view::npos)
            end = input.size();

        std::string_view token = input.substr(start, end - start);
        while (!token.empty() && std::isspace(static_cast<unsigned char>(token.front())))
            token.remove_prefix(1);
        while (!token.empty() && std::isspace(static_cast<unsigned char>(token.back())))
            token.remove_suffix(1);

        if (!token.empty()) {
            auto shape_opt = ParseSingleShape(token);
            if (shape_opt.has_value()) {
                result.push_back(*shape_opt);
            }
        }

        start = end + 1;
    }

    return result;
}

[[nodiscard]] std::vector<std::pair<Shape, Shape>> FindAllCollisions(std::span<const Shape> shapes) {
    std::vector<std::pair<Shape, Shape>> collisions;
    if (shapes.size() < 2)
        return collisions;

    auto indices = std::views::iota(0u, shapes.size());
    for (auto [i, j] : std::views::cartesian_product(indices, indices)) {
        if (i < j && queries::BoundingBoxesOverlap(shapes[i], shapes[j])) {
            collisions.emplace_back(shapes[i], shapes[j]);
        }
    }
    return collisions;
}

[[nodiscard]] std::optional<size_t> FindHighestShape(std::span<const Shape> shapes) noexcept {
    if (shapes.empty())
        return std::nullopt;
    auto it = std::ranges::max_element(shapes, {}, [](const Shape &s) noexcept { return queries::GetHeight(s); });
    return static_cast<size_t>(std::distance(shapes.begin(), it));
}

}  // namespace geometry::utils
