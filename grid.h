#pragma once
#include "constants.h"

Grid makeGrid();
bool inBounds(Point point);
void savePreview(const Grid& grid);
void saveGrid(const Grid& grid, const std::string& path);
