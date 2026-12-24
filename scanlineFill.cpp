#include "fill.h"
#include <algorithm>
#include <utility>
#include <cmath>

int scanlineFill(Grid& grid, const Polygon& vertices) {
    int count = 0;
    for (int row = 0; row < height; ++row) {
        std::vector<double> crossings;
        for (size_t index = 0; index < vertices.size(); ++index) {
            Point low = vertices[index], high = vertices[(index + 1) % vertices.size()];
            if (low.y > high.y) std::swap(low, high);
            // Полуинтервал исключает горизонтали и двойной учёт проходной вершины.
            if (row < low.y || row >= high.y) continue;
            crossings.push_back(low.x + double(row - low.y) * (high.x - low.x) / (high.y - low.y));
        }
        std::sort(crossings.begin(), crossings.end());
        for (size_t pair = 0; pair + 1 < crossings.size(); pair += 2)
            for (int column = int(std::ceil(crossings[pair])); column < crossings[pair + 1]; ++column)
                if (grid[row][column] == emptyCell) {
                    grid[row][column] = paint;
                    ++count;
                }
    }
    return count;
}
