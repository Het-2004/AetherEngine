#include "Aether/Window/Window.h"

#include "Aether/Core/Log.h"
#include "Aether/Renderer/GraphicsContext.h"
#include "Aether/Renderer/OpenGLContext.h"

#include <GLFW/glfw3.h>

namespace Aether
{
    namespace
    {
        bool s_GLFWInitialized = false;
        uint32_t s_WindowCount = 0;
    }

    Window::Window(const WindowProps& props)
    {
        Init(props);
    }

    Window::~Window()
    {
        Shutdown();
    }

    void Window::Init(const WindowProps& props)
    {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;
        m_Data.VSync = props.VSync;

        if (!s_GLFWInitialized)
        {
            if (!glfwInit())
            {
                AE_CORE_CRITICAL("Failed to initialize GLFW.");
                throw std::runtime_error("GLFW initialization failed.");
            }

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

            s_GLFWInitialized = true;

            AE_CORE_INFO("GLFW initialized.");
        }

        m_Window = glfwCreateWindow(
            static_cast<int>(m_Data.Width),
            static_cast<int>(m_Data.Height),
            m_Data.Title.c_str(),
            nullptr,
            nullptr);

        if (!m_Window)
        {
            AE_CORE_CRITICAL("Failed to create GLFW window.");
            throw std::runtime_error("Window creation failed.");
        }

        ++s_WindowCount;

        m_Context = new OpenGLContext(m_Window);
        m_Context->Init();

        glfwSetWindowUserPointer(m_Window, &m_Data);

        SetVSync(m_Data.VSync);

        AE_CORE_INFO(
            "Window created: {} ({}x{})",
            m_Data.Title,
            m_Data.Width,
            m_Data.Height);

        //-------------------------------------------------
        // Resize Callback
        //-------------------------------------------------

        glfwSetFramebufferSizeCallback(
            m_Window,
            [](GLFWwindow* window, int width, int height)
            {
                auto& data =
                    *static_cast<WindowData*>(
                        glfwGetWindowUserPointer(window));

                data.Width = static_cast<uint32_t>(width);
                data.Height = static_cast<uint32_t>(height);
            });

        //-------------------------------------------------
        // Close Callback
        //-------------------------------------------------

        glfwSetWindowCloseCallback(
            m_Window,
            [](GLFWwindow*)
            {
                AE_CORE_INFO("Window close requested.");
            });
    }

    void Window::Shutdown()
    {
        if (m_Context)
        {
            delete m_Context;
            m_Context = nullptr;
        }

        if (m_Window)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;

            --s_WindowCount;

            AE_CORE_INFO("Window destroyed.");
        }

        if (s_WindowCount == 0 && s_GLFWInitialized)
        {
            glfwTerminate();
            s_GLFWInitialized = false;

            AE_CORE_INFO("GLFW terminated.");
        }
    }

    void Window::OnUpdate()
    {
        glfwPollEvents();

        if (m_Context)
            m_Context->SwapBuffers();
    }

    uint32_t Window::GetWidth() const
    {
        return m_Data.Width;
    }

    uint32_t Window::GetHeight() const
    {
        return m_Data.Height;
    }

    void Window::SetTitle(const std::string& title)
    {
        m_Data.Title = title;

        if (m_Window)
            glfwSetWindowTitle(m_Window, title.c_str());
    }

    void Window::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);

        m_Data.VSync = enabled;
    }

    bool Window::IsVSync() const
    {
        return m_Data.VSync;
    }

    bool Window::ShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    void Window::Close()
    {
        glfwSetWindowShouldClose(m_Window, GLFW_TRUE);
    }

    GLFWwindow* Window::GetNativeWindow() const
    {
        return m_Window;
    }

    GraphicsContext* Window::GetGraphicsContext() const
    {
        return m_Context;
    }
}