#pragma once

#include "Aether/Window/Window.h"

namespace Aether
{
    class Application
    {
    public:
        Application();
        ~Application();

        void Run();

    private:
        Window m_Window;
    };
}