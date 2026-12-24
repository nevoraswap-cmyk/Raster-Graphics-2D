#include "grid.h"
#include <fstream>
#include <stdexcept>

void saveGrid(const Grid& grid, const std::string& path) {
    std::ofstream file(path);
    file << "P2\n" << width * imageScale << ' ' << height * imageScale << '\n' << white << '\n';
    for (int row = height - 1; row >= 0; --row)
        for (int repeat = 0; repeat < imageScale; ++repeat)
            for (char cell : grid[row]) {
                int tone = cell == border ? black : (cell == paint ? gray : white);
                for (int copy = 0; copy < imageScale; ++copy) file << tone << ' ';
                file << '\n';
            }
    file.close();
    if (!file) throw std::runtime_error("Could not write " + path);
}

#include <iostream>
#include <filesystem>

void savePreview(const Grid& grid) {
    static int number = 0;
    std::filesystem::create_directories("images");
    std::string path;
    do {
        path = "images/image_" + std::to_string(++number) + ".bmp";
    } while (std::filesystem::exists(path));
    std::ofstream out(path, std::ios::binary);
    constexpr int w = width * imageScale, h = height * imageScale;
    constexpr int padding = (4 - w * 3 % 4) % 4;
    constexpr int bytes = (w * 3 + padding) * h;
    auto write = [&](unsigned value, int size) {
        for (int i = 0; i < size; ++i) out.put(char((value >> (8 * i)) & 255));
    };
    // BMP file header and 24-bit BITMAPINFOHEADER.
    out << "BM";
    write(54 + bytes, 4); write(0, 4); write(54, 4);
    write(40, 4); write(w, 4); write(h, 4); write(1, 2); write(24, 2);
    write(0, 4); write(bytes, 4);
    for (int i = 0; i < 4; ++i) write(0, 4);
    // Positive BMP height puts the bottom row first, just like our grid.
    for (const auto& row : grid)
        for (int y = 0; y < imageScale; ++y) {
            for (char cell : row) {
                unsigned rgb = cell == border ? 0x124966 : cell == paint ? 0x47D5BC : 0xF5F9FC;
                for (int x = 0; x < imageScale; ++x) write(rgb, 3);
            }
            write(0, padding);
        }
    out.close();
    if (!out) throw std::runtime_error("Could not write " + path);
    std::cout << "Saved " << path << '\n';
}
