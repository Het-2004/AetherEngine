#include "Aether/Renderer/OpenGLContext.h"

#include "Aether/Core/Log.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdexcept>

namespace Aether
{

    OpenGLContext::OpenGLContext(GLFWwindow* window)
        : m_Window(window)
    {
        if (!m_Window)
            throw std::runtime_error("OpenGLContext received nullptr window.");
    }

    void OpenGLContext::MakeCurrent()
    {
        glfwMakeContextCurrent(m_Window);
    }

    void OpenGLContext::Init()
    {
        MakeCurrent();

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            AE_CORE_CRITICAL("Failed to initialize GLAD.");
            throw std::runtime_error("GLAD initialization failed.");
        }

        GLint major = 0;
        GLint minor = 0;

        glGetIntegerv(GL_MAJOR_VERSION, &major);
        glGetIntegerv(GL_MINOR_VERSION, &minor);

        if (major < 4 || (major == 4 && minor < 6))
        {
            AE_CORE_CRITICAL(
                "OpenGL 4.6 required. Current version: {}.{}",
                major,
                minor);

            throw std::runtime_error(
                "Unsupported OpenGL version.");
        }

        AE_CORE_INFO("-------------------------------------");
        AE_CORE_INFO("Graphics API : OpenGL");
        AE_CORE_INFO("Vendor       : {}", (const char*)glGetString(GL_VENDOR));
        AE_CORE_INFO("Renderer     : {}", (const char*)glGetString(GL_RENDERER));
        AE_CORE_INFO("Version      : {}", (const char*)glGetString(GL_VERSION));
        AE_CORE_INFO("GLSL         : {}", (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION));
        AE_CORE_INFO("-------------------------------------");

        //--------------------------------------------------------
        // Default OpenGL State
        //--------------------------------------------------------

        glEnable(GL_DEPTH_TEST);

        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        glEnable(GL_BLEND);
        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA);

        glEnable(GL_MULTISAMPLE);

        glViewport(0, 0, 1280, 720);
    }

    void OpenGLContext::SwapBuffers()
    {
        glfwSwapBuffers(m_Window);
    }

    GLFWwindow* OpenGLContext::GetNativeWindow() const
    {
        return m_Window;
    }

}