#include "queries.hpp"
#include <gtest/gtest.h>

TEST(QueriesTest, DistanceToLine) {
    geometry::Line l{{0, 0}, {10, 0}};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(l, {5, 3}), 3.0, 1e-9);
}

TEST(QueriesTest, DistanceToLineOutsideSegment) {
    geometry::Line l{{0, 0}, {1, 0}};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(l, {5, 0}), 4.0, 1e-9);
}

TEST(QueriesTest, DistanceToDegenerateLine) {
    geometry::Line l{{2, 2}, {2, 2}};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(l, {2, 5}), 3.0, 1e-9);
}

TEST(QueriesTest, DistanceToCircle) {
    geometry::Circle c{{0, 0}, 5.0};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(c, {10, 0}), 5.0, 1e-9);
    EXPECT_NEAR(geometry::queries::DistanceToPoint(c, {0, 0}), 0.0, 1e-9);
}

TEST(QueriesTest, DistanceToTriangle) {
    geometry::Triangle t{{0, 0}, {4, 0}, {0, 3}};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(t, {2, 1}), 0.4, 1e-9);
}

TEST(QueriesTest, DistanceToRectangle) {
    geometry::Rectangle r{{0, 0}, 4, 3};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(r, {2, 5}), 2.0, 1e-9);
}

TEST(QueriesTest, DistanceToRegularPolygon) {
    geometry::RegularPolygon p{{0, 0}, 1.0, 4};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(p, {2, 0}), 1.0, 1e-9);
}

TEST(QueriesTest, DistanceToPolygon) {
    geometry::Polygon poly{{{0, 0}, {4, 0}, {4, 3}, {0, 3}}};

    EXPECT_NEAR(geometry::queries::DistanceToPoint(poly, {2, 5}), 2.0, 1e-9);
}

TEST(QueriesTest, GetBoundBoxAndHeight) {
    geometry::Circle c{{0, 0}, 2.0};
    auto bb = geometry::queries::GetBoundBox(c);

    EXPECT_DOUBLE_EQ(bb.min_x, -2.0);
    EXPECT_DOUBLE_EQ(bb.max_x, 2.0);
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(c), 2.0);
}

TEST(QueriesTest, GetBoundBoxAndHeightForAllTypes) {
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(geometry::Line{{0, 0}, {0, 5}}), 5.0);
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(geometry::Triangle{{0, 0}, {1, 0}, {0, 5}}), 5.0);
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(geometry::Rectangle{{0, 0}, 4, 3}), 3.0);
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(geometry::RegularPolygon{{0, 0}, 1.0, 4}), 1.0);
    EXPECT_DOUBLE_EQ(geometry::queries::GetHeight(geometry::Polygon{{{0, 0}, {4, 0}, {4, 3}, {0, 3}}}), 3.0);
}

TEST(QueriesTest, BoundingBoxesOverlap) {
    geometry::Circle c1{{0, 0}, 2.0};
    geometry::Circle c2{{3, 0}, 2.0};
    geometry::Circle c3{{10, 0}, 1.0};

    EXPECT_TRUE(geometry::queries::BoundingBoxesOverlap(c1, c2));
    EXPECT_FALSE(geometry::queries::BoundingBoxesOverlap(c1, c3));
}

TEST(QueriesTest, DistanceBetweenShapes) {
    geometry::Circle c1{{0, 0}, 1.0};
    geometry::Circle c2{{5, 0}, 1.0};
    auto d = geometry::queries::DistanceBetweenShapes(c1, c2);

    ASSERT_TRUE(d.has_value());
    EXPECT_NEAR(*d, 3.0, 1e-9);

    geometry::Line l1{{0, 0}, {1, 0}};
    geometry::Line l2{{3, 0}, {4, 0}};
    auto d2 = geometry::queries::DistanceBetweenShapes(l1, l2);

    ASSERT_TRUE(d2.has_value());
    EXPECT_NEAR(*d2, 2.0, 1e-9);
}

TEST(QueriesTest, DistanceBetweenShapesIntersecting) {
    geometry::Circle c1{{0, 0}, 5.0};
    geometry::Circle c2{{1, 0}, 1.0};
    auto d = geometry::queries::DistanceBetweenShapes(c1, c2);

    ASSERT_TRUE(d.has_value());
    EXPECT_DOUBLE_EQ(*d, 0.0);
}

TEST(QueriesTest, DistanceBetweenUnsupported) {
    geometry::Circle c{{0, 0}, 1.0};
    geometry::Line l{{0, 0}, {1, 0}};
    auto d = geometry::queries::DistanceBetweenShapes(c, l);

    EXPECT_FALSE(d.has_value());
}
