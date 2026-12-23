#include "framebuffer.hpp"

int main() {
    Framebuffer fb(640, 480);

    for (int y = 0; y < 480; y++) {
        for (int x = 0; x < 640; x++) {
            fb.setPixel(x, y, {
                static_cast<uint8_t>(x * 255 / 639),
                static_cast<uint8_t>(y * 255 / 479),
                128
            });
        }
    }

    fb.savePPM("output.ppm");

    return 0;
}