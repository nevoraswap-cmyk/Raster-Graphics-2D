#include "dda.h"
#include <cmath>

std::vector<Point> drawDDA(Point start, Point finish) {
    int deltaX = finish.x - start.x, deltaY = finish.y - start.y;
    int steps = std::max(std::abs(deltaX), std::abs(deltaY));
    if (steps == 0) return {start};
    std::vector<Point> pixels;
    for (int step = 0; step <= steps; ++step) {
        // Вычисляем смещение от начала, чтобы не накапливать ошибку суммирования.
        double x = start.x + double(step * deltaX) / steps;
        double y = start.y + double(step * deltaY) / steps;
        pixels.push_back({int(std::round(x)), int(std::round(y))});
    }
    return pixels;
}
