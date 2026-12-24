#include "demo.h"
#include "grid.h"
#include "input.h"
#include "polygon.h"
#include "fill.h"
#include <iostream>
#include <stdexcept>

void showMenu() {
    std::cout << "\n========== RASTER GRAPHICS ==========\n"
              << " 1. Triangle - Scanline Fill\n"
              << " 2. Rhombus - Flood Fill\n"
              << " 3. Draw line - Bresenham\n"
              << " 4. Draw line - DDA\n"
              << " 5. Rectangle - Flood Fill (4 neighbors)\n"
              << " 6. Rectangle - Flood Fill (8 neighbors)\n"
              << " 7. Save current image as BMP\n"
              << " 8. Save current grid to result.pgm\n"
              << " 9. Compare Bresenham and DDA\n"
              << "10. Compare fills on a custom polygon\n"
              << "11. Draw a polygon outline\n"
              << "12. Custom polygon - Scanline Fill\n"
              << " 0. Exit\n";
}

int main() {
    Grid current = makeGrid();
    std::cout << "Grid: " << width << " x " << height << ". X: 0.." << width - 1
              << ", Y: 0.." << height - 1 << " (up). Images are saved automatically as BMP\n";
    try {
        while (true) {
            showMenu();
            switch (readChoice()) {
                case 1: current = drawTriangle(); break;
                case 2: current = drawRhombus(); break;
                case 3: current = showLine(false, false); break;
                case 4: current = showLine(true, false); break;
                case 5: current = drawRectangle(fourNeighbors); break;
                case 6: current = drawRectangle(eightNeighbors); break;
                case 7: break;
                case 8:
                    saveGrid(current, "result.pgm");
                    std::cout << "Saved result.pgm\n";
                    continue;
                case 9: current = showLine(false, true); break;
                case 10: current = compareFills(readPolygon()); break;
                case 11: current = drawContour(readPolygon()); break;
                case 12: {
                    Polygon vertices = readPolygon();
                    current = drawContour(vertices);
                    int count = scanlineFill(current, vertices);
                    std::cout << "Scanline fill: " << count << " pixels\n";
                    break;
                }
                case 0: return 0;
                default:
                    std::cout << "Unknown option. Choose 0 to 12.\n";
                    continue;
            }
            savePreview(current);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
