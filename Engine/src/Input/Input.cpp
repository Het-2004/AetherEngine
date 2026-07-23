#include <GLFW/glfw3.h>

#include "Aether/Input/Input.h"

namespace Aether
{
    GLFWwindow* Input::s_Window = nullptr;

    void Input::SetWindow(GLFWwindow* window)
    {
        s_Window = window;
    }

    bool Input::IsKeyPressed(Key key)
    {
        if (!s_Window)
            return false;

        return glfwGetKey(
            s_Window,
            static_cast<int>(key)
        ) == GLFW_PRESS;
    }
}