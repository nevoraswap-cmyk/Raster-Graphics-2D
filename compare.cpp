#include "demo.h"
#include "grid.h"
#include "input.h"
#include "polygon.h"
#include "fill.h"
#include "dda.h"
#include <cmath>
#include <iostream>

Grid showLine(bool useDDA, bool compare) {
    Point start = readPoint("Line start");
    Point finish = readPoint("Line end");
    auto pixels = useDDA ? drawDDA(start, finish) : drawLine(start, finish);
    Grid grid = makeGrid();
    for (Point pixel : pixels) grid[pixel.y][pixel.x] = border;
    std::cout << (useDDA ? "DDA" : "Bresenham") << " | Pixels: " << pixels.size()
              << ", steps: " << pixels.size() - 1
              << ", length: " << std::hypot(finish.x - start.x, finish.y - start.y) << '\n';
    if (!compare) return grid;
    auto dda = drawDDA(start, finish);
    int differences = 0;
    for (size_t index = 0; index < pixels.size(); ++index) {
        Point pixel = pixels[index];
        if (pixel.x != dda[index].x || pixel.y != dda[index].y) {
            ++differences;
            std::cout << "Step " << index << "  Bresenham (" << pixel.x << ',' << pixel.y
                      << ")  DDA (" << dda[index].x << ',' << dda[index].y << ")\n";
        }
    }
    std::cout << "Differences from DDA: " << differences << "\nCurrent grid: Bresenham\n";
    saveGrid(grid, "line.pgm");
    return grid;
}

Grid compareFills(const Polygon& vertices) {
    Grid contour = drawContour(vertices);
    Grid scan = contour;
    int scanCount = scanlineFill(scan, vertices);
    savePreview(contour);
    Point seed = readPoint("Seed point inside the polygon");
    while (scan[seed.y][seed.x] != paint) {
        std::cout << "The point is outside the polygon or on its boundary.\n";
        seed = readPoint("Enter another seed point");
    }
    Grid four = contour, eight = contour;
    auto mainStats = floodFill(four, seed, fourNeighbors);
    auto demoStats = floodFill(eight, seed, eightNeighbors);
    std::cout << "4-connected flood fill | Filled pixels: " << mainStats.count
              << ", peak stack size: " << mainStats.peak
              << "\nScanline fill: " << scanCount << (scan == four ? " (same result)" : " (different result)")
              << "\n8-connected flood fill: " << demoStats.count << '\n';
    if (scan != four) savePreview(scan);
    if (eight != four) {
        std::cout << "Diagonal steps changed the result. Check for leaks across the boundary.\n";
        savePreview(eight);
    }
    saveGrid(four, "fill4.pgm");
    saveGrid(eight, "fill8.pgm");
    saveGrid(scan, "scan.pgm");
    std::cout << "Saved fill4.pgm, fill8.pgm and scan.pgm. Current grid: 4-connected fill\n";
    return four;
}
