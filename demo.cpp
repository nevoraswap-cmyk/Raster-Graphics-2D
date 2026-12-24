#include "demo.h"
#include "polygon.h"
#include "grid.h"
#include "input.h"
#include "fill.h"
#include <iostream>

const Polygon exampleTriangle{{5,3}, {25,3}, {15,13}};
const Polygon exampleRhombus{{20,3}, {28,10}, {20,17}, {12,10}};
constexpr Point center{20,10};

Grid drawTriangle() {
    Grid grid = drawContour(exampleTriangle);
    int count = scanlineFill(grid, exampleTriangle);
    std::cout << "Triangle | Scanline fill: " << count << " pixels\n";
    return grid;
}

Grid drawRhombus() {
    Grid grid = drawContour(exampleRhombus);
    auto stats = floodFill(grid, center, fourNeighbors);
    std::cout << "Rhombus | 4-connected fill: " << stats.count << " pixels\n";
    return grid;
}

Grid drawRectangle(int neighbors) {
    Point seed = readPoint("Seed point");
    while (true) {
        Point first = readPoint("First rectangle corner");
        Point last = readPoint("Opposite corner");
        if (std::abs(first.x - last.x) < 2 || std::abs(first.y - last.y) < 2) {
            std::cout << "Leave at least one pixel between opposite sides.\n";
            continue;
        }
        Polygon corners{first, {last.x, first.y}, last, {first.x, last.y}};
        Grid grid = drawContour(corners);
        while (seed.x <= std::min(first.x, last.x) || seed.x >= std::max(first.x, last.x) ||
               seed.y <= std::min(first.y, last.y) || seed.y >= std::max(first.y, last.y))
            seed = readPoint("Choose a seed strictly inside the rectangle");
        auto stats = floodFill(grid, seed, neighbors);
        std::cout << neighbors << "-connected fill: " << stats.count
                  << " pixels, peak stack size: " << stats.peak << '\n';
        return grid;
    }
}
