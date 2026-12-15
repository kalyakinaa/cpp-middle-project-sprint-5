#include "intersections.hpp"
#include <gtest/gtest.h>

TEST(IntersectionTest, LineLine) {
    geometry::Line a{{0, 0}, {4, 4}};
    geometry::Line b{{0, 4}, {4, 0}};
    auto p = geometry::intersections::GetIntersectPoint(a, b);

    ASSERT_TRUE(p.has_value());
    EXPECT_NEAR(p->x, 2.0, 1e-9);
    EXPECT_NEAR(p->y, 2.0, 1e-9);
}

TEST(IntersectionTest, LineLineNoIntersect) {
    geometry::Line a{{0, 0}, {1, 1}};
    geometry::Line b{{2, 2}, {3, 3}};
    auto p = geometry::intersections::GetIntersectPoint(a, b);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, LineCircle) {
    geometry::Line l{{-2, 0}, {2, 0}};
    geometry::Circle c{{0, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(l, c);

    ASSERT_TRUE(p.has_value());
    EXPECT_NEAR(p->x, -1.0, 1e-9);
    EXPECT_NEAR(p->y, 0.0, 1e-9);
}

TEST(IntersectionTest, CircleLineSymmetry) {
    geometry::Line l{{-2, 0}, {2, 0}};
    geometry::Circle c{{0, 0}, 1.0};
    auto p1 = geometry::intersections::GetIntersectPoint(l, c);
    auto p2 = geometry::intersections::GetIntersectPoint(c, l);

    ASSERT_TRUE(p1.has_value());
    ASSERT_TRUE(p2.has_value());
    EXPECT_NEAR(p1->x, p2->x, 1e-9);
    EXPECT_NEAR(p1->y, p2->y, 1e-9);
}

TEST(IntersectionTest, CircleCircle) {
    geometry::Circle c1{{0, 0}, 2.0};
    geometry::Circle c2{{3, 0}, 2.0};
    auto p = geometry::intersections::GetIntersectPoint(c1, c2);

    ASSERT_TRUE(p.has_value());
    EXPECT_NEAR(p->x, 1.5, 1e-9);
}

TEST(IntersectionTest, CircleCircleNoIntersect) {
    geometry::Circle c1{{0, 0}, 1.0};
    geometry::Circle c2{{10, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(c1, c2);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, UnsupportedThrows) {
    geometry::Line l{{0, 0}, {1, 1}};
    geometry::Triangle t{{0, 0}, {1, 0}, {0, 1}};

    EXPECT_THROW(geometry::intersections::GetIntersectPoint(l, t), std::logic_error);
}

TEST(IntersectionTest, LineLineOutsideSegments) {
    geometry::Line a{{0, 0}, {1, 1}};
    geometry::Line b{{2, 0}, {3, 1}};
    auto p = geometry::intersections::GetIntersectPoint(a, b);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, LineCircleNoIntersect) {
    geometry::Line l{{-2, 2}, {2, 2}};
    geometry::Circle c{{0, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(l, c);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, LineCircleDegenerateLine) {
    geometry::Line l{{0, 0}, {0, 0}};
    geometry::Circle c{{0, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(l, c);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, CircleCircleNested) {
    geometry::Circle c1{{0, 0}, 5.0};
    geometry::Circle c2{{0, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(c1, c2);

    EXPECT_FALSE(p.has_value());
}

TEST(IntersectionTest, CircleCircleTouching) {
    geometry::Circle c1{{0, 0}, 1.0};
    geometry::Circle c2{{2, 0}, 1.0};
    auto p = geometry::intersections::GetIntersectPoint(c1, c2);

    ASSERT_TRUE(p.has_value());
    EXPECT_NEAR(p->x, 1.0, 1e-9);
    EXPECT_NEAR(p->y, 0.0, 1e-9);
}
