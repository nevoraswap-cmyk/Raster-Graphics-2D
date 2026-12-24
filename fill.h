#pragma once
#include "constants.h"
#include <cstddef>

struct FillStats {
    int count = 0;
    std::size_t peak = 0;
};

FillStats floodFill(Grid& grid, Point seed, int neighbors, char newColor = paint);
int scanlineFill(Grid& grid, const Polygon& vertices);
