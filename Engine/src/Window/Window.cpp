#include <GLFW/glfw3.h>

#include "Aether/Window/Window.h"
#include "Aether/Renderer/OpenGLContext.h"
#define GetCurrerntTime GetTickCount

namespace Aether
{
    Window::Window()
        : m_Window(nullptr)
    {
    }

    Window::~Window()
    {
        m_Context.reset();

        if (m_Window)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
        }

        glfwTerminate();
    }

    bool Window::Create(unsigned int width, unsigned int height, const char* title)
    {
        if (!glfwInit())
            return false;

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);

        if (!m_Window)
        {
            glfwTerminate();
            return false;
        }

        m_Context = std::make_unique<OpenGLContext>(m_Window);

        if (!m_Context->Init())
        {
            return false;
        }

        return true;
    }

    void Window::Update()
    {
        m_Context->SwapBuffers();

        glfwPollEvents();
    }

    bool Window::ShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    GLFWwindow* Window::GetNativeWindow() const
    {
        return m_Window;
    }
}