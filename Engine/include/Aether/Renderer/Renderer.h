#pragma once

namespace Aether
{
    class Renderer
    {
    public:
        static bool Init();

        static void BeginFrame();

        static void EndFrame();

        static void Shutdown();
    };
}