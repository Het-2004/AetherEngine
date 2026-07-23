#pragma once

#include <memory>

struct GLFWwindow;



namespace Aether
{
    class GraphicsContext;

    class Window
    {
    public:
        Window();
        ~Window();

        bool Create(unsigned int width,
            unsigned int height,
            const char* title);

        void Update();

        bool ShouldClose() const;

        GLFWwindow* GetNativeWindow() const;

    private:
        GLFWwindow* m_Window;
        std::unique_ptr<GraphicsContext> m_Context;
    };
}