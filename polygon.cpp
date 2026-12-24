#include "polygon.h"
#include "grid.h"

int side(Point start, Point finish, Point test) {
    return (finish.x - start.x) * (test.y - start.y)
         - (finish.y - start.y) * (test.x - start.x);
}

bool isConvex(const Polygon& vertices) {
    const int count = static_cast<int>(vertices.size());
    const int reference = side(vertices[0], vertices[1], vertices[2]);
    // Проверяем все вершины относительно каждого ребра, чтобы отсечь и звёзды.
    for (int index = 0; index < count; ++index) {
        int next = (index + 1) % count;
        for (int other = 0; other < count; ++other) {
            if (other == index || other == next) continue;
            if (side(vertices[index], vertices[next], vertices[other]) * reference <= 0)
                return false;
        }
    }
    return true;
}

Grid drawContour(const Polygon& vertices) {
    Grid grid = makeGrid();
    for (size_t index = 0; index < vertices.size(); ++index) {
        Point next = vertices[(index + 1) % vertices.size()];
        for (Point pixel : drawLine(vertices[index], next)) grid[pixel.y][pixel.x] = border;
    }
    return grid;
}
