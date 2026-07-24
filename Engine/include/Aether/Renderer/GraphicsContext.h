#pragma once

struct GLFWwindow;

namespace Aether
{
    /**
     * ------------------------------------------------------------
     * GraphicsContext
     * ------------------------------------------------------------
     * Abstract graphics API context.
     *
     * Supported backends (future):
     *  - OpenGL
     *  - Vulkan
     *  - DirectX 12
     *  - Metal
     * ------------------------------------------------------------
     */

    class GraphicsContext
    {
    public:

        virtual ~GraphicsContext() = default;

        // Initialize the graphics API.
        virtual void Init() = 0;

        // Present the rendered image.
        virtual void SwapBuffers() = 0;

        // Make this context current.
        virtual void MakeCurrent() = 0;

        // Native window handle.
        virtual GLFWwindow* GetNativeWindow() const = 0;
    };
}