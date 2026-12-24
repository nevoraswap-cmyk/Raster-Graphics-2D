#include "input.h"
#include "grid.h"
#include "polygon.h"
#include "fill.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("End of input.");
    return line;
}

Point readPoint(const std::string& name) {
    while (true) {
        std::cout << name << " (x y) > ";
        std::istringstream input(readLine());
        Point point;
        char extra;
        if (input >> point.x >> point.y && !(input >> extra) && inBounds(point)) return point;
        std::cout << "Enter two integers within the grid bounds, separated by a space.\n";
    }
}

int readChoice() {
    while (true) {
        std::cout << "Choose an option > ";
        std::string line;
        if (!std::getline(std::cin, line)) return 0;
        std::istringstream input(line);
        int choice;
        char extra;
        if (input >> choice && !(input >> extra)) return choice;
        std::cout << "Enter a single menu number.\n";
    }
}

Polygon readPolygon() {
    while (true) {
        std::cout << "Number of vertices from " << minVertices << " to " << maxVertices << " > ";
        std::istringstream input(readLine());
        int count;
        char extra;
        if (!(input >> count) || input >> extra || count < minVertices || count > maxVertices) {
            std::cout << "Invalid vertex count. Try again.\n";
            continue;
        }
        Polygon vertices;
        for (int index = 1; index <= count; ++index)
            vertices.push_back(readPoint("Vertex " + std::to_string(index)));
        if (!isConvex(vertices)) {
            std::cout << "Enter the vertices of a strictly convex polygon in clockwise or counterclockwise order.\n";
            continue;
        }
        Grid test = drawContour(vertices);
        if (scanlineFill(test, vertices) > 0) return vertices;
        std::cout << "No free pixels inside the polygon. Try a larger shape.\n";
    }
}
