#pragma once

#include "Aether/Renderer/GraphicsContext.h"

struct GLFWwindow;

namespace Aether
{
    /**
     * ------------------------------------------------------------
     * OpenGLContext
     * ------------------------------------------------------------
     * OpenGL implementation of GraphicsContext.
     * ------------------------------------------------------------
     */

    class OpenGLContext : public GraphicsContext
    {
    public:

        explicit OpenGLContext(GLFWwindow* window);
        ~OpenGLContext() override = default;

        // GraphicsContext Interface
        void Init() override;
        void SwapBuffers() override;
        void MakeCurrent() override;

        GLFWwindow* GetNativeWindow() const override;

    private:

        GLFWwindow* m_Window = nullptr;
    };
}