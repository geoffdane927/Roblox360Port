#ifndef XBOX360_RENDER_BACKEND_H
#define XBOX360_RENDER_BACKEND_H

#include <stdint.h>

namespace Xbox360
{
    struct RenderFrame
    {
        uint32_t width;
        uint32_t height;
        float deltaSeconds;
    };

    // Renderer seam for replacing the desktop G3D/OpenGL Adorn backend.
    // A Xenon implementation must own GPU resources, scene submission,
    // camera transforms, materials, and device-loss/reinitialization handling.
    class RenderBackend
    {
    public:
        virtual ~RenderBackend() {}
        virtual bool initialize(uint32_t width, uint32_t height) = 0;
        virtual bool beginFrame(const RenderFrame& frame) = 0;
        virtual void renderScene(unsigned int localPlayerIndex) = 0;
        virtual void endFrame() = 0;
        virtual void shutdown() = 0;
    };
}

#endif
