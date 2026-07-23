#include "Aether/Core/Application.h"

#include "Aether/Input/Input.h"
#include "Aether/Renderer/Renderer.h"

namespace Aether
{
    Application::Application()
    {
    }

    Application::~Application()
    {
    }

    void Application::Run()
    {
        // Create the application window
        if (!m_Window.Create(1280, 720, "AetherEngine"))
        {
            return;
        }

        // Give the Input system access to the GLFW window
        Input::SetWindow(m_Window.GetNativeWindow());

        // Initialize the renderer
        if (!Renderer::Init())
        {
            return;
        }

        // Main game loop
        while (!m_Window.ShouldClose())
        {
            // Close when Escape is pressed
            if (Input::IsKeyPressed(Key::Escape))
            {
                break;
            }

            Renderer::BeginFrame();

            // Future:
            // Scene.Update();
            // Physics.Update();
            // Renderer.DrawScene();

            Renderer::EndFrame();

            m_Window.Update();
        }

        Renderer::Shutdown();
    }
}