#include "rasterizer.hpp"
#include <algorithm>
#include <cmath>

Rasterizer::Rasterizer(Framebuffer& fb)
    : framebuffer(fb) {}

float Rasterizer::edge(Vertex a, Vertex b, Vertex p) {
    return (b.x - a.x) * (p.y - a.y)
         - (b.y - a.y) * (p.x - a.x);
}

void Rasterizer::drawTriangle(
    Vertex a, Vertex b, Vertex c, Pixel color
) {
    // Reject degenerate triangles
    if (edge(a, b, c) == 0.0f)
        return;

    // Calculate bounding box
    int minX = std::floor(std::min({a.x, b.x, c.x}));
    int maxX = std::ceil(std::max({a.x, b.x, c.x}));

    int minY = std::floor(std::min({a.y, b.y, c.y}));
    int maxY = std::ceil(std::max({a.y, b.y, c.y}));

    // Examine candidate pixels
    for (int y = minY; y < maxY; y++) {
        for (int x = minX; x < maxX; x++) {

            Vertex p = {x + 0.5f, y + 0.5f};

            float w0 = edge(b, c, p);
            float w1 = edge(c, a, p);
            float w2 = edge(a, b, p);

            bool inside =
                (w0 >= 0 && w1 >= 0 && w2 >= 0) ||
                (w0 <= 0 && w1 <= 0 && w2 <= 0);

            if (inside)
                framebuffer.setPixel(x, y, color);
        }
    }
}