#pragma once

#include <cstdint>
#include <vector>
#include <string>

struct Pixel {
    uint8_t r, g, b;
};

class Framebuffer {
private:
    int width;
    int height;
    std::vector<Pixel> pixels;

public:
    Framebuffer(int width, int height);

    void setPixel(int x, int y, Pixel color);
    Pixel getPixel(int x, int y) const;
    void clear(Pixel color);
    void savePPM(const std::string& filename) const;
};