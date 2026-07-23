#pragma once

namespace Aether
{
    class GraphicsContext
    {
    public:
        virtual ~GraphicsContext() = default;

        virtual bool Init() = 0;
        virtual void SwapBuffers() = 0;
    };
}