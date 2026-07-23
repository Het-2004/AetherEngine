#include <glad/glad.h>

#include "Aether/Renderer/Renderer.h"

namespace Aether
{
    bool Renderer::Init()
    {
        return true;
    }

    void Renderer::BeginFrame()
    {
        glClearColor(0.15f, 0.15f, 0.35f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer::EndFrame()
    {
        // Nothing here yet.
        // Buffer swapping is still handled by Window.
    }

    void Renderer::Shutdown()
    {
    }
}