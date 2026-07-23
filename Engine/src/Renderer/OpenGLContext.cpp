#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Aether/Renderer/OpenGLContext.h"

namespace Aether
{
    OpenGLContext::OpenGLContext(GLFWwindow* window)
        : m_Window(window)
    {
    }

    bool OpenGLContext::Init()
    {
        glfwMakeContextCurrent(m_Window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            return false;

        glfwSwapInterval(1);

        return true;
    }

    void OpenGLContext::SwapBuffers()
    {
        glfwSwapBuffers(m_Window);
    }
}