#include "shape_utils.hpp"
#include <gtest/gtest.h>

TEST(ShapeUtilsTest, ParseShapesBasic) {
    auto shapes = geometry::utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; new_shape; circle 0 0 -1");

    EXPECT_EQ(shapes.size(), 2);
}

TEST(ShapeUtilsTest, ParseShapesAllTypes) {
    auto shapes = geometry::utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; triangle 0 0 1 0 0.5 1; "
                                               "rectangle 0 0 2 3; polygon 0 0 2 5");

    EXPECT_EQ(shapes.size(), 5);
}

TEST(ShapeUtilsTest, ParseShapesInvalidParams) {
    auto shapes = geometry::utils::ParseShapes(
        "circle 0 0; circle 0 0 -1; rectangle 0 0 -1 2; polygon 0 0 1 2; polygon 0 0 1 2.5");

    EXPECT_TRUE(shapes.empty());
}

TEST(ShapeUtilsTest, ParseShapesEmpty) {
    EXPECT_TRUE(geometry::utils::ParseShapes("").empty());
    EXPECT_TRUE(geometry::utils::ParseShapes(";;;").empty());
    EXPECT_TRUE(geometry::utils::ParseShapes("   ").empty());
}

TEST(ShapeUtilsTest, FindAllCollisions) {
    std::vector<geometry::Shape> shapes;
    shapes.emplace_back(geometry::Circle{{0, 0}, 2.0});
    shapes.emplace_back(geometry::Circle{{3, 0}, 2.0});
    shapes.emplace_back(geometry::Circle{{10, 0}, 1.0});

    auto collisions = geometry::utils::FindAllCollisions(shapes);

    EXPECT_EQ(collisions.size(), 1);
}

TEST(ShapeUtilsTest, FindAllCollisionsEmpty) {
    std::vector<geometry::Shape> shapes;

    EXPECT_TRUE(geometry::utils::FindAllCollisions(shapes).empty());

    shapes.emplace_back(geometry::Circle{{0, 0}, 1.0});

    EXPECT_TRUE(geometry::utils::FindAllCollisions(shapes).empty());
}

TEST(ShapeUtilsTest, FindAllCollisionsMultiple) {
    std::vector<geometry::Shape> shapes;
    shapes.emplace_back(geometry::Circle{{0, 0}, 2.0});
    shapes.emplace_back(geometry::Circle{{3, 0}, 2.0});
    shapes.emplace_back(geometry::Circle{{5, 0}, 2.0});
    shapes.emplace_back(geometry::Circle{{20, 0}, 1.0});
    auto collisions = geometry::utils::FindAllCollisions(shapes);

    EXPECT_EQ(collisions.size(), 2);
}

TEST(ShapeUtilsTest, FindHighestShape) {
    std::vector<geometry::Shape> shapes;
    shapes.emplace_back(geometry::Line{{0, 0}, {0, 2}});
    shapes.emplace_back(geometry::Circle{{0, 0}, 10.0});
    shapes.emplace_back(geometry::Triangle{{0, 0}, {1, 0}, {0, 5}});

    auto idx = geometry::utils::FindHighestShape(shapes);

    ASSERT_TRUE(idx.has_value());
    EXPECT_EQ(*idx, 1);
}

TEST(ShapeUtilsTest, FindHighestShapeEmpty) {
    std::vector<geometry::Shape> shapes;
    auto idx = geometry::utils::FindHighestShape(shapes);

    EXPECT_FALSE(idx.has_value());
}
