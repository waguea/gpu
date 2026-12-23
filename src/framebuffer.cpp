#include "framebuffer.hpp"
#include <fstream>
#include <algorithm>
#include <stdexcept>

Framebuffer::Framebuffer(int w, int h)
    : width(w), height(h) {
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Invalid dimensions");

    pixels.resize(static_cast<size_t>(w) * h);
}

void Framebuffer::setPixel(int x, int y, Pixel color) {
    if (x >= 0 && x < width && y >= 0 && y < height)
        pixels[static_cast<size_t>(y) * width + x] = color;
}

Pixel Framebuffer::getPixel(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw std::out_of_range("Invalid pixel coordinates");

    return pixels[static_cast<size_t>(y) * width + x];
}

void Framebuffer::clear(Pixel color) {
    std::fill(pixels.begin(), pixels.end(), color);
}

void Framebuffer::savePPM(const std::string& filename) const {
    std::ofstream file(filename, std::ios::binary);

    if (!file)
        throw std::runtime_error("Cannot open output file");

    file << "P6\n" << width << " " << height << "\n255\n";

    for (const auto& p : pixels) {
        file.put(static_cast<char>(p.r));
        file.put(static_cast<char>(p.g));
        file.put(static_cast<char>(p.b));
    }

    if (!file)
        throw std::runtime_error("Cannot write image");
}