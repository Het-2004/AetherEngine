#include "Aether/Core/Application.h"

#include "Aether/Core/Log.h"

namespace Aether
{
    Application::Application(const std::string& name)
        : m_Name(name)
    {
        AE_CORE_INFO("Application '{}' created.", m_Name);
    }

    void Application::OnInit()
    {
        AE_CORE_INFO("Application '{}' initialized.", m_Name);
    }

    void Application::OnUpdate()
    {
        // Default implementation.
        // Override this in your game/application.
    }

    void Application::OnRender()
    {
        // Default implementation.
        // Override this in your game/application.
    }

    void Application::OnShutdown()
    {
        AE_CORE_INFO("Application '{}' shutting down.", m_Name);
    }

    void Application::Close()
    {
        m_Running = false;
        AE_CORE_INFO("Application '{}' requested shutdown.", m_Name);
    }

    bool Application::IsRunning() const
    {
        return m_Running;
    }

    const std::string& Application::GetName() const
    {
        return m_Name;
    }
}