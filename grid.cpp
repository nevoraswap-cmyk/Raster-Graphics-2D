#include "grid.h"

Grid makeGrid() {
    return Grid(height, std::string(width, emptyCell));
}

bool inBounds(Point point) {
    return point.x >= 0 && point.x < width && point.y >= 0 && point.y < height;
}
