#pragma once

#include <memory>

namespace Aether
{
    class Shader;

    class Renderer
    {
    public:
        static bool Init();

        static void BeginFrame();

        static void EndFrame();

        static void Shutdown();

    private:
        static void CreateTriangle();

    private:
        static unsigned int s_VAO;
        static unsigned int s_VBO;

        static std::unique_ptr<Shader> s_Shader;
    };
}