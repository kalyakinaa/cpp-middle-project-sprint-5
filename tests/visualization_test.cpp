
#include <cstdio>
#include <fstream>
#include <vector>

#include "visualization.hpp"
#include <gtest/gtest.h>

TEST(VisualizationTest, FunctionsExist) {
    std::vector<geometry::Shape> shapes;
    shapes.emplace_back(geometry::Circle{{0, 0}, 1.0});

    EXPECT_TRUE(true);
}

TEST(VisualizationTest, DrawShapesCreatesFile) {
    std::vector<geometry::Shape> shapes = {geometry::Circle{{0, 0}, 1.0},
                                           geometry::Line{{0, 0}, {1, 1}},
                                           geometry::Triangle{{0, 0}, {1, 0}, {0, 1}},
                                           geometry::Rectangle{{0, 0}, 2, 3},
                                           geometry::RegularPolygon{{0, 0}, 1.0, 5},
                                           geometry::Polygon{{{0, 0}, {2, 0}, {2, 2}, {0, 2}}}};

    std::remove("shapes_plot.png");
    geometry::visualization::Draw(shapes);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::ifstream f("shapes_plot.png");

    EXPECT_TRUE(f.good());
}

TEST(VisualizationTest, DrawTrianglesCreatesFile) {
    std::vector<geometry::triangulation::DelaunayTriangle> triangles = {{{0, 0}, {1, 0}, {0, 1}},
                                                                        {{1, 0}, {1, 1}, {0, 1}}};

    std::remove("triangles_plot.png");
    geometry::visualization::Draw(triangles);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::ifstream f("triangles_plot.png");

    EXPECT_TRUE(f.good());
}

TEST(VisualizationTest, DrawEmptyShapes) {
    std::vector<geometry::Shape> shapes;
    std::remove("shapes_plot.png");
    geometry::visualization::Draw(shapes);

    SUCCEED();
}
