#pragma once

#include <string>

namespace Aether
{
    /**
     * ------------------------------------------------------------
     * Application
     * ------------------------------------------------------------
     * Base class for all applications built with Aether Engine.
     *
     * Derive from this class and override the virtual methods to
     * implement your game or editor.
     * ------------------------------------------------------------
     */
    class Application
    {
    public:
        Application(const std::string& name = "Aether Application");
        virtual ~Application() = default;

        // Called once before the main loop starts.
        virtual void OnInit();

        // Called every frame.
        virtual void OnUpdate();

        // Called every frame after Update().
        virtual void OnRender();

        // Called before the application exits.
        virtual void OnShutdown();

        // Close the application.
        void Close();

        // Returns true while the application is running.
        bool IsRunning() const;

        // Application name.
        const std::string& GetName() const;

    protected:
        bool m_Running = true;
        std::string m_Name;
    };
}