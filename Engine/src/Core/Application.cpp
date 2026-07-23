#include "Aether/Core/Application.h"

#include <GLFW/glfw3.h>
#include "Aether/Core/FileSystem.h"
#include "Aether/Core/Log.h"
#include "Aether/Core/Time.h"
#include "Aether/Input/Input.h"
#include "Aether/Renderer/Renderer.h"
#include "Aether/Core/AssetManager.h"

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
        if (!m_Window.Create(1280, 720, "Aether Engine"))
        {
            AE_FATAL("Failed to create application window.");
            return;
        }

        AE_INFO(FileSystem::GetShaderPath("Basic.vert"));
        AE_INFO(AssetManager::GetVertexShader("Basic"));
        AE_INFO(AssetManager::GetFragmentShader("Basic"));

        AE_INFO("Application Started");

        Input::SetWindow(m_Window.GetNativeWindow());

        Renderer::Init();

        AE_INFO("Renderer Initialized");

        // Logger Test
        AE_TRACE("Trace Message");
        AE_DEBUG("Debug Message");
        AE_INFO("Info Message");
        AE_WARN("Warning Message");
        AE_ERROR("Error Message");
        AE_FATAL("Fatal Message");

        while (!m_Window.ShouldClose())
        {
            Time::Update();

            if (m_Window.ShouldClose())
            {
                break;
            }

            Renderer::BeginFrame();

            // -----------------------
            // Game Update
            // -----------------------

            Renderer::EndFrame();

            m_Window.Update();
        }

        Renderer::Shutdown();

        AE_INFO("Application Shutdown");
    }
}