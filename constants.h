#pragma once
#include "line.h"
#include <string>

constexpr int width = 40, height = 20;
constexpr int minVertices = 3, maxVertices = 8;
constexpr char emptyCell = '.', border = '#', paint = '+';
constexpr int fourNeighbors = 4, eightNeighbors = 8;
constexpr Point offsets[] = {{1,0}, {-1,0}, {0,1}, {0,-1},
                             {1,1}, {1,-1}, {-1,1}, {-1,-1}};
constexpr int imageScale = 12, white = 255, gray = 145, black = 0;
using Grid = std::vector<std::string>;
using Polygon = std::vector<Point>;
