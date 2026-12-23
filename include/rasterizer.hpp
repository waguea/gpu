#pragma once

#include "framebuffer.hpp"

struct Vertex {
    float x;
    float y;
};

class Rasterizer {
private:
    Framebuffer& framebuffer;

    static float edge(Vertex a, Vertex b, Vertex p);

public:
    Rasterizer(Framebuffer& fb);

    void drawTriangle(Vertex a, Vertex b,
                      Vertex c, Pixel color);
};