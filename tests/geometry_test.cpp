#include "geometry.hpp"
#include <format>
#include <gtest/gtest.h>

TEST(GeometryTest, Point2DTest) {
    geometry::Point2D a{1.0, 2.0};
    geometry::Point2D b{3.0, 4.0};

    EXPECT_EQ(a.x, 1.0);
    EXPECT_EQ(a.y, 2.0);

    auto sum = a + b;

    EXPECT_DOUBLE_EQ(sum.x, 4.0);
    EXPECT_DOUBLE_EQ(sum.y, 6.0);

    auto diff = b - a;

    EXPECT_DOUBLE_EQ(diff.x, 2.0);
    EXPECT_DOUBLE_EQ(diff.y, 2.0);

    auto scaled = a * 2.0;

    EXPECT_DOUBLE_EQ(scaled.x, 2.0);
    EXPECT_DOUBLE_EQ(scaled.y, 4.0);

    auto divided = b / 2.0;

    EXPECT_DOUBLE_EQ(divided.x, 1.5);
    EXPECT_DOUBLE_EQ(divided.y, 2.0);

    EXPECT_DOUBLE_EQ(a.Dot(b), 11.0);
    EXPECT_DOUBLE_EQ(a.Cross(b), -2.0);
    EXPECT_NEAR(a.Length(), std::sqrt(5.0), 1e-9);
    EXPECT_NEAR(a.DistanceTo(b), std::sqrt(8.0), 1e-9);

    auto n = a.Normalize();

    EXPECT_NEAR(n.Length(), 1.0, 1e-9);

    geometry::Point2D zero{0, 0};
    auto zn = zero.Normalize();

    EXPECT_DOUBLE_EQ(zn.x, 0.0);
    EXPECT_DOUBLE_EQ(zn.y, 0.0);

    EXPECT_TRUE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_TRUE((a == geometry::Point2D{1.0, 2.0}));
}

TEST(GeometryTest, Lines2DDynTest) {
    geometry::Lines2DDyn lines;
    lines.Reserve(4);
    lines.PushBack(geometry::Point2D{1.0, 2.0});
    lines.PushBack(3.0, 4.0);
    lines.PushBack(5.0, 6.0);

    EXPECT_EQ(lines.x.size(), 3);
    EXPECT_EQ(lines.y.size(), 3);
    EXPECT_DOUBLE_EQ(lines.Front().x, 1.0);
    EXPECT_DOUBLE_EQ(lines.Front().y, 2.0);
}

TEST(GeometryTest, BoundingBoxTest) {
    geometry::BoundingBox a{0, 0, 10, 10};
    geometry::BoundingBox b{5, 5, 15, 15};
    geometry::BoundingBox c{20, 20, 30, 30};

    EXPECT_TRUE(a.Overlaps(b));
    EXPECT_FALSE(a.Overlaps(c));
    EXPECT_DOUBLE_EQ(a.Width(), 10.0);
    EXPECT_DOUBLE_EQ(a.Height(), 10.0);

    auto center = a.Center();

    EXPECT_DOUBLE_EQ(center.x, 5.0);
    EXPECT_DOUBLE_EQ(center.y, 5.0);
}

TEST(GeometryTest, LineTest) {
    geometry::Line l{{0, 0}, {3, 4}};

    EXPECT_NEAR(l.Length(), 5.0, 1e-9);

    auto dir = l.Direction();

    EXPECT_NEAR(dir.x, 0.6, 1e-9);
    EXPECT_NEAR(dir.y, 0.8, 1e-9);

    auto bb = l.BoundBox();

    EXPECT_DOUBLE_EQ(bb.min_x, 0.0);
    EXPECT_DOUBLE_EQ(bb.max_x, 3.0);
    EXPECT_DOUBLE_EQ(bb.min_y, 0.0);
    EXPECT_DOUBLE_EQ(bb.max_y, 4.0);

    EXPECT_DOUBLE_EQ(l.Height(), 4.0);

    auto c = l.Center();

    EXPECT_DOUBLE_EQ(c.x, 1.5);
    EXPECT_DOUBLE_EQ(c.y, 2.0);

    auto v = l.Vertices();

    EXPECT_EQ(v.size(), 2);

    auto lines = l.Lines();

    EXPECT_EQ(lines.x.size(), 2);
}

TEST(GeometryTest, TriangleTest) {
    geometry::Triangle t{{0, 0}, {4, 0}, {0, 3}};

    EXPECT_NEAR(t.Area(), 6.0, 1e-9);

    auto bb = t.BoundBox();

    EXPECT_DOUBLE_EQ(bb.min_x, 0.0);
    EXPECT_DOUBLE_EQ(bb.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bb.min_y, 0.0);
    EXPECT_DOUBLE_EQ(bb.max_y, 3.0);

    EXPECT_DOUBLE_EQ(t.Height(), 3.0);

    auto c = t.Center();

    EXPECT_NEAR(c.x, 4.0 / 3.0, 1e-9);
    EXPECT_NEAR(c.y, 1.0, 1e-9);

    auto v = t.Vertices();

    EXPECT_EQ(v.size(), 3);

    auto lines = t.Lines();

    EXPECT_EQ(lines.x.size(), 4);
}

TEST(GeometryTest, RectangleTest) {
    geometry::Rectangle r{{0, 0}, 4, 3};
    auto tr = r.TopRight();

    EXPECT_DOUBLE_EQ(tr.x, 4.0);
    EXPECT_DOUBLE_EQ(tr.y, 3.0);

    auto bb = r.BoundBox();

    EXPECT_DOUBLE_EQ(bb.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bb.max_y, 3.0);

    auto v = r.Vertices();

    EXPECT_EQ(v.size(), 4);

    EXPECT_DOUBLE_EQ(r.Height(), 3.0);

    auto c = r.Center();

    EXPECT_DOUBLE_EQ(c.x, 2.0);
    EXPECT_DOUBLE_EQ(c.y, 1.5);

    auto lines = r.Lines();

    EXPECT_EQ(lines.x.size(), 5);
}

TEST(GeometryTest, RegularPolygonTest) {
    geometry::RegularPolygon p{{0, 0}, 1.0, 4};
    auto v = p.Vertices();

    EXPECT_EQ(v.size(), 4);

    auto bb = p.BoundBox();

    EXPECT_NEAR(bb.min_x, -1.0, 1e-9);
    EXPECT_NEAR(bb.max_x, 1.0, 1e-9);

    EXPECT_NEAR(p.Height(), 1.0, 1e-9);

    auto c = p.Center();

    EXPECT_DOUBLE_EQ(c.x, 0.0);
    EXPECT_DOUBLE_EQ(c.y, 0.0);

    auto lines = p.Lines();

    EXPECT_EQ(lines.x.size(), 5);
}

TEST(GeometryTest, CircleTest) {
    geometry::Circle c{{1, 2}, 3.0};
    auto bb = c.BoundBox();

    EXPECT_DOUBLE_EQ(bb.min_x, -2.0);
    EXPECT_DOUBLE_EQ(bb.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bb.min_y, -1.0);
    EXPECT_DOUBLE_EQ(bb.max_y, 5.0);

    EXPECT_DOUBLE_EQ(c.Height(), 5.0);

    auto ctr = c.Center();

    EXPECT_DOUBLE_EQ(ctr.x, 1.0);
    EXPECT_DOUBLE_EQ(ctr.y, 2.0);

    auto v = c.Vertices(10);

    EXPECT_EQ(v.size(), 10);

    auto lines = c.Lines(10);

    EXPECT_EQ(lines.x.size(), 11);
}

TEST(GeometryTest, PolygonTest) {
    geometry::Polygon poly{{{0, 0}, {4, 0}, {4, 3}, {0, 3}}};
    auto bb = poly.BoundBox();

    EXPECT_DOUBLE_EQ(bb.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bb.max_y, 3.0);

    EXPECT_DOUBLE_EQ(poly.Height(), 3.0);

    auto c = poly.Center();

    EXPECT_DOUBLE_EQ(c.x, 2.0);
    EXPECT_DOUBLE_EQ(c.y, 1.5);

    auto v = poly.Vertices();

    EXPECT_EQ(v.size(), 4);

    auto lines = poly.Lines();

    EXPECT_EQ(lines.x.size(), 5);
}

TEST(GeometryTest, FormatterTest) {
    geometry::Point2D p{1.0, 2.0};

    EXPECT_EQ(std::format("{}", p), "(1.00, 2.00)");

    std::vector<geometry::Point2D> v{{1, 2}, {3, 4}};

    EXPECT_EQ(std::format("{}", v), "[(1.00, 2.00), (3.00, 4.00)]");

    auto nl = std::format("{:new_line}", v);

    EXPECT_NE(nl.find('\n'), std::string::npos);
    EXPECT_NE(nl.find('\t'), std::string::npos);
}
