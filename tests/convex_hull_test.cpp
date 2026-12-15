#include "convex_hull.hpp"
#include <gtest/gtest.h>

#include <cmath>

namespace {

bool AllPointsInsideOrOnHull(const std::vector<geometry::Point2D> &hull, const std::vector<geometry::Point2D> &points) {
    if (hull.size() < 3)
        return false;
    for (const auto &p : points) {
        bool inside = true;
        for (size_t i = 0; i < hull.size(); ++i) {
            const geometry::Point2D &a = hull[i];
            const geometry::Point2D &b = hull[(i + 1) % hull.size()];
            double cross = (b - a).Cross(p - a);
            if (cross < -1e-9) {
                inside = false;
                break;
            }
        }
        if (!inside)
            return false;
    }
    return true;
}

bool IsConvex(const std::vector<geometry::Point2D> &hull) {
    if (hull.size() < 3)
        return false;
    for (size_t i = 0; i < hull.size(); ++i) {
        const geometry::Point2D &a = hull[i];
        const geometry::Point2D &b = hull[(i + 1) % hull.size()];
        const geometry::Point2D &c = hull[(i + 2) % hull.size()];
        double cross = (b - a).Cross(c - b);
        if (cross < -1e-9)
            return false;
    }
    return true;
}

}  // namespace

TEST(ConvexHullTest, SquareWithInnerPoint) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0.5, 0.5}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->size(), 4);
    EXPECT_TRUE(IsConvex(*res));
    EXPECT_TRUE(AllPointsInsideOrOnHull(*res, pts));
}

TEST(ConvexHullTest, EmptyPoints) {
    std::vector<geometry::Point2D> pts;
    auto res = geometry::convex_hull::GrahamScan(pts);

    EXPECT_FALSE(res.has_value());
}

TEST(ConvexHullTest, TooFewPoints) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 1}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    EXPECT_FALSE(res.has_value());
}

TEST(ConvexHullTest, CollinearPoints) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 0}, {2, 0}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    if (res.has_value()) {
        EXPECT_LE(res->size(), 3);
    }
}

TEST(ConvexHullTest, AllPointsSame) {
    std::vector<geometry::Point2D> pts = {{1, 1}, {1, 1}, {1, 1}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    if (res.has_value()) {
        EXPECT_LE(res->size(), 1);
    }
}

TEST(ConvexHullTest, Triangle) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {4, 0}, {0, 3}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->size(), 3);
    EXPECT_TRUE(IsConvex(*res));
    EXPECT_TRUE(AllPointsInsideOrOnHull(*res, pts));
}

TEST(ConvexHullTest, ManyPointsOnCircle) {
    std::vector<geometry::Point2D> pts;
    const int N = 20;
    for (int i = 0; i < N; ++i) {
        double angle = 2 * std::numbers::pi * i / N;
        pts.emplace_back(std::cos(angle), std::sin(angle));
    }
    auto res = geometry::convex_hull::GrahamScan(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->size(), static_cast<size_t>(N));
    EXPECT_TRUE(IsConvex(*res));
}

TEST(ConvexHullTest, PointsWithDuplicates) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 0}, {1, 0}};
    auto res = geometry::convex_hull::GrahamScan(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->size(), 4);
    EXPECT_TRUE(IsConvex(*res));
}

TEST(ConvexHullTest, CrossProductSign) {
    geometry::Point2D a{0, 0}, b{1, 0}, c{0, 1};

    EXPECT_NEAR(geometry::convex_hull::CrossProduct(a, b, c), -1.0, 1e-9);
    EXPECT_NEAR(geometry::convex_hull::CrossProduct(a, c, b), 1.0, 1e-9);
    EXPECT_NEAR(geometry::convex_hull::CrossProduct(c, b, a), 1.0, 1e-9);
}
