#ifndef XBOX360_SPLIT_SCREEN_LAYOUT_H
#define XBOX360_SPLIT_SCREEN_LAYOUT_H

#include <stdint.h>

namespace Xbox360
{
    struct Viewport
    {
        uint32_t x;
        uint32_t y;
        uint32_t width;
        uint32_t height;
    };

    // Layout scaffold for one to four local players. Rendering/input ownership
    // and per-player cameras are intentionally separate engine integration work.
    unsigned int buildSplitScreenLayout(
        unsigned int playerCount,
        uint32_t screenWidth,
        uint32_t screenHeight,
        Viewport output[4]);
}

#endif
