#include "triangulation.hpp"
#include <gtest/gtest.h>

TEST(TriangulationTest, TooFewPoints) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 1}};
    auto res = geometry::triangulation::DelaunayTriangulation(pts);

    EXPECT_FALSE(res.has_value());
}

TEST(TriangulationTest, AllPointsSame) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {0, 0}, {0, 0}};
    auto res = geometry::triangulation::DelaunayTriangulation(pts);

    EXPECT_FALSE(res.has_value());
}

TEST(TriangulationTest, Collinear) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {1, 0}, {2, 0}};
    auto res = geometry::triangulation::DelaunayTriangulation(pts);

    EXPECT_TRUE(!res.has_value() || res->empty());
}

TEST(TriangulationTest, ThreePointsTriangle) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {10, 0}, {5, 8}};
    auto res = geometry::triangulation::DelaunayTriangulation(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->size(), 1);
}

TEST(TriangulationTest, SimpleSquare) {
    std::vector<geometry::Point2D> pts = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    auto res = geometry::triangulation::DelaunayTriangulation(pts);

    ASSERT_TRUE(res.has_value());
    EXPECT_GE(res->size(), 2);
}

TEST(TriangulationTest, SharesEdge) {
    geometry::triangulation::DelaunayTriangle t1{{0, 0}, {1, 0}, {0, 1}};
    geometry::triangulation::DelaunayTriangle t2{{0, 0}, {1, 0}, {1, 1}};
    geometry::triangulation::DelaunayTriangle t3{{2, 2}, {3, 2}, {2, 3}};

    EXPECT_TRUE(t1.SharesEdge(t2));
    EXPECT_FALSE(t1.SharesEdge(t3));
}

TEST(TriangulationTest, EdgeComparison) {
    geometry::triangulation::Edge e1{{0, 0}, {1, 0}};
    geometry::triangulation::Edge e2{{0, 0}, {1, 0}};
    geometry::triangulation::Edge e3{{0, 0}, {2, 0}};

    EXPECT_TRUE(e1 == e2);
    EXPECT_FALSE(e1 == e3);
    EXPECT_TRUE(e1 < e3);
}

TEST(TriangulationTest, Formatter) {
    geometry::triangulation::DelaunayTriangle t{{0, 0}, {1, 0}, {0, 1}};
    auto s = std::format("{}", t);

    EXPECT_NE(s.find("DelaunayTriangle"), std::string::npos);
}
