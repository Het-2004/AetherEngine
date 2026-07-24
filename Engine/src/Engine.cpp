#include "Aether/Core/Engine.h"

#include "Aether/Core/Application.h"
#include "Aether/Core/Log.h"

namespace Aether
{
    Engine* Engine::s_Instance = nullptr;

    Engine::Engine()
    {
    }

    Engine::~Engine()
    {
    }

    Engine& Engine::Get()
    {
        if (!s_Instance)
            s_Instance = new Engine();

        return *s_Instance;
    }

    bool Engine::Initialize()
    {
        if (m_Running)
            return true;

        Log::Init();

        AE_CORE_INFO("========================================");
        AE_CORE_INFO("Initializing Aether Engine...");
        AE_CORE_INFO("========================================");

        m_Running = true;

        return true;
    }

    void Engine::Run()
    {
        if (!m_Application)
        {
            AE_CORE_ERROR("No Application assigned to Engine.");
            return;
        }

        AE_CORE_INFO("Starting Main Loop...");

        m_Application->OnInit();

        while (m_Running)
        {
            m_Application->OnUpdate();
            m_Application->OnRender();
        }

        m_Application->OnShutdown();

        AE_CORE_INFO("Main Loop terminated.");
    }

    void Engine::Shutdown()
    {
        if (!m_Running)
            return;

        AE_CORE_INFO("Shutting down Aether Engine...");

        m_Running = false;

        delete s_Instance;
        s_Instance = nullptr;
    }

    bool Engine::IsRunning() const
    {
        return m_Running;
    }

    void Engine::SetApplication(std::unique_ptr<Application> application)
    {
        m_Application = std::move(application);
    }

    Application* Engine::GetApplication()
    {
        return m_Application.get();
    }
}