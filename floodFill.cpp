#include "fill.h"
#include "grid.h"

FillStats floodFill(Grid& grid, Point seed, int neighbors, char newColor) {
    if (!inBounds(seed) || newColor == emptyCell || grid[seed.y][seed.x] != emptyCell)
        return {};
    std::vector<Point> stack{seed};
    grid[seed.y][seed.x] = newColor;
    FillStats stats{1, 1};
    while (!stack.empty()) {
        Point current = stack.back();
        stack.pop_back();
        for (int index = 0; index < neighbors; ++index) {
            Point next{current.x + offsets[index].x, current.y + offsets[index].y};
            if (!inBounds(next) || grid[next.y][next.x] != emptyCell) continue;
            // Метка при добавлении не даёт двум соседям положить точку дважды.
            grid[next.y][next.x] = newColor;
            stack.push_back(next);
            ++stats.count;
            stats.peak = std::max(stats.peak, stack.size());
        }
    }
    return stats;
}
