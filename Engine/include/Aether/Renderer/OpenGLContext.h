#pragma once

#include "Aether/Renderer/GraphicsContext.h"

struct GLFWwindow;

namespace Aether
{
    class OpenGLContext : public GraphicsContext
    {
    public:
        explicit OpenGLContext(GLFWwindow* window);

        bool Init() override;
        void SwapBuffers() override;

    private:
        GLFWwindow* m_Window;
    };
}