#pragma once
#include "constants.h"

Grid drawTriangle();
Grid drawRhombus();
Grid drawRectangle(int neighbors);
Grid showLine(bool useDDA, bool compare);
Grid compareFills(const Polygon& vertices);
