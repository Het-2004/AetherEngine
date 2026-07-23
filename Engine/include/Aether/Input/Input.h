#pragma once

#include "Aether/Input/KeyCodes.h"

struct GLFWwindow;

namespace Aether
{
    class Input
    {
    public:
        static void SetWindow(GLFWwindow* window);

        static bool IsKeyPressed(Key key);

    private:
        static GLFWwindow* s_Window;
    };
}